import * as T from 'three';

export const files=__GAME_FILES__;
const bitmaps=new Map(),models=new Map(),rigs=new Map(),sounds=new Map();
const inFlight=new Map();
// Retry the entire download, including a truncated response body. A failed
// image, archive or streamed module must not poison the shared promise map.
async function resource(name,consume){
 const path=files[name];
 if(!path)throw Error('未找到资源 '+name);
 const waits=name.endsWith('.mp3')?[14500,27000]:[23000,40000,65000];
 for(let i=0;i<waits.length;i++){
  const controller=new AbortController();
  const timer=setTimeout(()=>controller.abort(),waits[i]);
  try{
   const response=await fetch(path,{signal:controller.signal,cache:i?'reload':'default'});
   if(!response.ok){
    const error=new Error('资源暂时无法读取 '+name+' · '+response.status);
    error.status=response.status;
    throw error;
   }
   return await consume(response);
  }catch(error){
   controller.abort();
   if(i+1===waits.length||[401,403,404,410].includes(error.status))throw error;
  }finally{clearTimeout(timer)}
  await new Promise(resolve=>setTimeout(resolve,380*(i+1)**2));
 }
}
function once(key,load){
 if(!inFlight.has(key))inFlight.set(key,load().catch(error=>{inFlight.delete(key);throw error;}));
 return inFlight.get(key);
}
export const program=()=>once('office.wasm',()=>resource('office.wasm',async response=>{
 if(WebAssembly.compileStreaming&&/application\/wasm/.test(response.headers.get('Content-Type')))return WebAssembly.compileStreaming(response);
 return WebAssembly.compile(await response.arrayBuffer());
}));
export function texture(key){
 return bitmaps.get(key);
}
export function needTexture(key){
 return once('tex'+key,async()=>{
  const name=key+(['Folio','Fetch','OfficeInk','Tandem','NoSignal','Departures'].includes(key)?'.png':'.webp');
  if(!files[name]&&__DEV__)return;
  const img=await resource(name,async response=>{
   const image=new Image();
   const url=URL.createObjectURL(await response.blob());
   try{image.src=url;await image.decode();return image}
   finally{URL.revokeObjectURL(url)}
  });
  const tex=new T.Texture(img);
  tex.name=key;tex.colorSpace=T.SRGBColorSpace;tex.flipY=false;
  tex.anisotropy=['OfficeInk','Folio'].includes(key)?4:2;tex.needsUpdate=true;
  bitmaps.set(key,tex);
  return tex;
 });
}
export let plan,arrival;
async function archive(name){
 const data=await resource(name+'.bin',response=>
  new Response(response.body.pipeThrough(new DecompressionStream('gzip'))).arrayBuffer());
 if(name==='arrival'){arrival=new Float32Array(data);return}
 let cursor=4+new DataView(data).getUint32(0,true);
 if(name==='building'){plan=data;return}
 const info=JSON.parse(new TextDecoder().decode(new Uint8Array(data,4,cursor-4)));
 const take=(type,n)=>{
  const arr=cursor%type.BYTES_PER_ELEMENT===0?new type(data,cursor,n):new type(data.slice(cursor,cursor+n*type.BYTES_PER_ELEMENT));
  cursor+=n*type.BYTES_PER_ELEMENT;
  return arr;
 };
 if(info.clips){
  const bones=info.names.length;
  const heads=take(Float32Array,3*bones);
  const frames=Object.values(info.clips).reduce((acc,v)=>acc+v[1],0);
  const r=take(Uint16Array,frames*9*bones);
  const d=take(Float32Array,frames*3*bones);
  let start=0;
  for(const [action,[seconds,steps]] of Object.entries(info.clips)){
   const rows=new Float32Array(steps*bones*12);
   for(let i=0;i<steps*bones*3;i++,start++){
    for(let j=0;j<3;j++)rows[i*4+j]=T.DataUtils.fromHalfFloat(r[start*3+j]);
    rows[i*4+3]=d[start];
   }
   rigs.set(action,{heads,names:info.names.map(s=>s.replaceAll('.','_')),rows,seconds,steps});
  }
 }else{
  const {n,k}=info;
  const mesh=new T.BufferGeometry();
  const pos=Float32Array.from(take(Int16Array,n*3),v=>v/128);
  mesh.setAttribute('position',new T.BufferAttribute(pos,3));
  mesh.setAttribute('normal',new T.BufferAttribute(take(Int8Array,n*3),3,true));
  mesh.setAttribute('swatch',new T.BufferAttribute(take(Uint8Array,n*3),3,true));
  mesh.setAttribute('bones',new T.BufferAttribute(take(Uint8Array,n*4),4));
  mesh.setAttribute('weights',new T.BufferAttribute(take(Uint8Array,n*4),4,true));
  mesh.setIndex(new T.BufferAttribute(take(Uint16Array,k*3),1));
  mesh.userData.stock=true;
  mesh.computeBoundingSphere();
  mesh.boundingSphere.radius+=200;
  models.set(name,mesh);
 }
 if(cursor!==data.byteLength)throw Error('角色数据不完整 '+name);
}
export function warmChapter(ch,progress){
 const list=['OfficeInk'];
 if(ch&&ch<=6)list.push('Leaf'+ch);
 if(ch===7)list.push('Tandem');
 if(ch===8)list.push('NoSignal','Departures');
 if(ch>1&&ch<=6)list.push('Leaf'+(ch-1));if(ch===5)list.push('Leaf6');
 if(ch===1||ch===6||ch===9)list.push('DeskForm00','DeskForm01','DeskForm02','DeskForm03','DeskForm04','DeskForm05','DeskForm06');
 if(ch===2)list.push('Folio','Vista','Fetch');
 const bundle=[
 [],['building','steps','Yao','Rin','hands'],['Yao','AprilRin','steps'],['Rin','steps'],
 ['Yao','Man','steps','coast'],['Rin','Yao','steps','hands'],
 ['building','Yao','Rin','steps','coast','ManVeil','YuVeil','YanVeil'],
 ['building','Yao','Rin','steps','coast','wings','Apricot','Lagoon'],['grip','OfficeArms'],['grip','OfficeArms','RinSurface','welcome','arrival','building']
 ][ch];
 const entries=[...list.map(needTexture),...bundle.map(key=>once('cast'+key,()=>archive(key)))];
 let count=0;
 return Promise.all(entries.map(p=>p.then(()=>progress?.(++count/entries.length))));
}
export function cast(key){return models.get(key)}
const SIZE=65*12;
export class Performer {
 constructor(){
  this.rows=new Float32Array(SIZE);
  this.from=new Float32Array(SIZE);
  this.time=0;
  if(rigs.has('Breathe'))this.perform('Breathe',0,true,-100);
 }
 perform(action,time,loop,clock){
  const rig=rigs.get(action);
  if(!rig){if(__DEV__&&this.action!==action){console.warn('clip',action);this.action=action}return;}
  if(rig!==this.rig){
   this.change=this.rig&&clock>=this.time&&clock-this.time<.2?clock:-100;
   this.from.set(this.rows);this.action=action;this.rig=rig;
  }
  this.time=clock;
  const {rows,seconds,steps}=rig;
  const phase=Math.max(0,time)/seconds;
  const t=(loop?phase%1:Math.min(phase,1))*(steps-1);
  const span=rig.names.length*12;
  const i=Math.floor(t),a=i*span,b=Math.min(steps-1,i+1)*span,m=t-i;
  const u=Math.min(1,Math.max(0,(clock-this.change)/.115));
  const l=u*u*(3-2*u);
  for(let k=0;k<span;k++){
   const p=rows[a+k]+(rows[b+k]-rows[a+k])*m;
   this.rows[k]=p*l+this.from[k]*(1-l);
  }
 }
 joint(name,out){
  if(!this.rig)return 0;
  const {heads,names}=this.rig,i=names.indexOf(name);
  if(i<0)return 0;
  for(let k=0;k<3;k++){
   let j=i*12+4*k;
   out[k]=this.rows[j]*heads[3*i]+this.rows[j+1]*heads[3*i+1]+this.rows[j+2]*heads[3*i+2]+this.rows[j+3];
  }
  return 1;
 }
}
export class AudioDesk{
 unlock(){
  if(!window.AudioContext)return;
  if(!this.ctx){
   this.ctx=new AudioContext();
   this.master=this.ctx.createGain();this.master.connect(this.ctx.destination);
   this.volume(this.level??.68);
   if(this.song)this.loop(this.song);
  }
  if(this.ctx.state==='suspended'&&!this.paused)this.ctx.resume().catch(()=>{});
 }
 volume(n){this.level=n;if(this.master)this.master.gain.setTargetAtTime(n*n,this.ctx.currentTime,.034);}
 pause(flag){
  this.paused=flag;
  if(this.ctx)(flag?this.ctx.suspend():this.ctx.resume()).catch(()=>{});
 }
 async sound(key,vol=.6,pitch=1,loop=false){
  if(!this.ctx||this.paused&&!loop)return;
  key=key.replace(/^SW_/,'');
  if(!files[key+'.mp3']){if(__DEV__)console.warn('sound',key);return}
  const a=this.ctx;
  try{
   const start=performance.now();
   const sample=await once('audio'+key,()=>resource(key+'.mp3',async r=>a.decodeAudioData(await r.arrayBuffer())));
   if((loop&&this.song!==key)||(!loop&&performance.now()-start>2500))return;
   const src=a.createBufferSource(),gain=a.createGain();
   src.buffer=sample;src.loop=loop;src.playbackRate.value=Math.min(2,Math.max(.35,pitch));
   src.connect(gain);gain.connect(this.master);
   gain.gain.value=loop?0:vol;
   if(loop){
    if(this.background?.key===key)return;
    gain.gain.linearRampToValueAtTime(vol,a.currentTime+1.2);this.background={gain,src,key};
   }
   src.onended=()=>{gain.disconnect();src.disconnect()};src.start();
  }catch{ /* Sound is optional when a device denies audio playback. */ }
 }
 loop(key){
  this.song=key;
  if(this.background?.key===key)return;
  if(this.background){
   const {gain,src}=this.background;this.background=null;
   gain.gain.setTargetAtTime(0,this.ctx.currentTime,.27);
   src.stop(this.ctx.currentTime+1.25);
  }
  if(key)this.sound(key,.36,1,true);
 }
}
