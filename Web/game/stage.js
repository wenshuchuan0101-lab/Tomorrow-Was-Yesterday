import * as T from 'three';
import {Light} from './light.js';
import {Performer,cast} from './library.js';
import {Pages} from './pages.js';
import {Arrival} from './arrival.js';
import {Office} from './office.js';

export const transform=new T.Matrix4().set(0,1,0,0, 0,0,1,0, -1,0,0,0, 0,0,0,1);
export const makeStudio=scene=>{
 const root=new T.Group();root.matrixAutoUpdate=false;root.matrix.copy(transform);scene.add(root);return root;
};
const decoder=new TextDecoder();
const rad=Math.PI/180;
const fields=['position',0,3,'normal',3,3,'uv',6,2,'surface',8,2];
export function cameraPose(cam,x,y,z,pitch,yaw,roll,fov){
 const p=pitch*rad,q=yaw*rad,r=roll*rad;
 const a=Math.cos(p),b=Math.sin(p),c=Math.cos(q),d=Math.sin(q),e=Math.cos(r),f=Math.sin(r);
 cam.position.set(y,z,-x);
 cam.up.set(-d*b*e+c*f,a*e,c*b*e+d*f);
 cam.lookAt(y+a*d,z+b,-x-a*c);
 if(!cam.isOrthographicCamera){
  cam.fov=2*Math.atan(Math.tan(fov*rad*.5)/cam.aspect)/rad;
  cam.updateProjectionMatrix();
 }
 cam.updateMatrixWorld();
}
export class Stage{
 constructor(canvas,hud,sound,options){
  this.audio=sound;
  this.options=options;
  this.pages=new Pages(hud);
  this.quality=options.quality;
  this.gpu=new T.WebGLRenderer({canvas,antialias:true,alpha:false,preserveDrawingBuffer:false,powerPreference:'high-performance'});
  this.gpu.autoClear=false;
  this.gpu.setClearColor(0x9ac3d3);
  this.gpu.debug.onShaderError=(gl,program,vshader,fshader)=>{
   let description=gl.getProgramInfoLog(program)||'Shader error';
   for(const shader of [vshader,fshader]){
    const src=gl.getShaderSource(shader).split('\n');
    const errors=gl.getShaderInfoLog(shader)||'';
    if(errors)description+='\n'+errors.split('\n').map(s=>s+'  '+(src[+s.split(':')[2]-1]||'')).join('\n');
   }
   console.error(description.slice(0,3800));this.shaderError=description;
  };
  this.imports={desk:{
   node:this.node.bind(this),mesh:this.mesh.bind(this),
   lighting:(id,p,...v)=>this.light.parameter(this.objects[id],this.str(p),v),
   clip:(id,p,t,loop)=>this.objects[id].performer?.perform(this.str(p),t,loop,this.clock),
   joint:(id,p,out)=>this.objects[id].performer?.joint(this.str(p),new Float64Array(this.mem,out,3))||0,
   lens:(i,...pose)=>cameraPose(this.cameras[i],...pose),
   status:(code,v,p)=>{if(code===1)this.dirty=true;else if(__DEV__)console.log('signal',code,v,this.str(p))},
   mask:(...args)=>{this.pages.mask=args},
   overlay:(id,p,...args)=>this.pages.add(id,this.str(p),...args),
   canvasMesh:(...args)=>this.pages.sheet(this.mem,...args),
   polygon:(a,n,c,v)=>this.pages.add(10,new Float64Array(this.mem,a,2*n).slice(),0,0,0,0,c,v),
   sound:(ptr,...args)=>this.audio.sound(this.str(ptr),...args),
   sweep:(x,y,z)=>this.office?.blocks(x,y,z)?1:0
  },wasi_snapshot_preview1:{fd_write:()=>0,fd_seek:()=>0,fd_close:()=>0}};
 }
 get mem(){return this.m.memory.buffer}
 str(p){
  if(!p)return '';
  if(this.bytes?.buffer!==this.mem)this.bytes=new Uint8Array(this.mem);
  return decoder.decode(this.bytes.subarray(p,this.bytes.indexOf(0,p)));
 }
 init(module){
  this.m=new WebAssembly.Instance(module,this.imports).exports;this.m._initialize();
 }
 settings(){
  const o=this.options;
  this.quality=o.quality;
  this.m.setup(o.assist,o.gentle,o.large,o.words,o.sensitivity);
  if(this.light)this.light.quality=o.quality;
  this.resize();
 }
 resize(){
  const el=this.gpu.domElement;
  const factor=Math.min(devicePixelRatio||1,2);
  const cap=[960,1600,2560][this.quality];
  const w=Math.max(480,Math.round(Math.min(cap,el.clientWidth*factor)/16)*16);
  if(w!==el.width)this.gpu.setSize(w,w*9/16,false);
  if(this.feed){
   const height=Math.max(450,Math.min(1200,Math.round(w*.56)));
   this.feed.setSize(Math.round(height*this.cameras[1].aspect),height);
  }
 }
 clear(){
  if(!this.scene)return;
  this.office?.dispose();this.office=null;
  const disposed=new Set();
  this.scene.traverse(o=>{
   if(o.geometry&&!o.geometry.userData.stock&&!disposed.has(o.geometry)){
    o.geometry.dispose();disposed.add(o.geometry);
   }
  });
  this.feed?.dispose();this.feed=null;
  this.light.dispose();
  this.gpu.renderLists.dispose();
  this.depth=null;
 }
 start(ch,data,withLeaf=false){
  this.clear();
  this.arrival=null;this.ch=ch;this.skyID=0;this.clock=0;this.dirty=false;
  this.light=new Light(ch,this.quality);
  this.avatars=[];
  this.scene=new T.Scene();
  this.root=makeStudio(this.scene);
  this.objects=[this.root];
  this.cameras=[new T.PerspectiveCamera(60,16/9,ch===1?.26:2,95000)];
  if([1,3,6].includes(ch)){
   const aspect=ch===1?1.6:ch===3?768/900:16/9;
   const feed=ch===3?new T.OrthographicCamera(-384,384,450,-450,1,5000):new T.PerspectiveCamera(60,aspect,.5,12000);
   feed.aspect=aspect;
   this.cameras.push(feed);
   this.feed=new T.WebGLRenderTarget(512,512,{depthBuffer:true,samples:this.quality>=2?2:0});
  }
  if(ch===1||ch===6||ch===7||ch===9)this.office=new Office(this);
  this.settings();
  if(ch===9){this.arrival=new Arrival(this,data);this.frame(0);return}
  if(data)new Float64Array(this.mem,this.m.data(),data.length).set(data);
  this.m.start(ch,data?1:0,withLeaf?1:0);
  this.frame(0);
 }
 node(i,p,name,k,stock,x,y,z,tint,intensity){
  const entry=new T.Group();
  entry.name=this.str(name);if(this.ch===7&&entry.name==='AfterSky')this.skyID=i;entry.matrixAutoUpdate=false;
  this.objects[p].add(entry);this.objects[i]=entry;
  entry.typeName=this.str(k);
  switch(entry.typeName){
   case 'piece':this.office?.prop(entry,this.str(stock),x,y,z,tint,intensity);break;
   case 'actor':{
    const key=this.str(stock);
    const g=cast(key);
    if(!g)throw Error('缺少角色 '+key);
    entry.performer=new Performer();
    const body=entry.body=new T.Mesh(g,this.light.material(entry));
    body.layers.enable(2);
    entry.add(body);this.avatars.push(entry);
   }break;
  }
 }
 mesh(id,v,n,i,ni){
  const entry=this.objects[id];
  let g=entry.body?.geometry;
  const create=!g||!!ni;
  const floats=new Float32Array(this.mem,v,n*11),raw=new Uint8Array(this.mem,v,n*44);
  let colour;
  if(create){
   g?.dispose();
   g=new T.BufferGeometry();
   const interleaved=new T.InterleavedBuffer(floats.slice(),11);
   for(let k=0;k<fields.length;k+=3)g.setAttribute(fields[k],new T.InterleavedBufferAttribute(interleaved,fields[k+2],fields[k+1]));
   colour=new Uint8Array(3*n);
   g.setAttribute('swatch',new T.BufferAttribute(colour,3,true));
   const tris=new Uint32Array(this.mem,i,ni);
   g.setIndex(new T.BufferAttribute(n<65536?new Uint16Array(tris):tris.slice(),1));
   if(entry.body)entry.body.geometry=g;
   else{
    const body=entry.body=new T.Mesh(g,this.light.material(entry));
    if(!body.material.transparent&&body.material.name!=='Folio'&&floats[8]!==8&&floats[8]!==20&&floats[8]!==21)body.layers.enable(1);
    entry.add(body);
   }
  }else{
   const interleaved=g.attributes.position.data;
   interleaved.array.set(floats);interleaved.needsUpdate=true;
   colour=g.attributes.swatch.array;g.attributes.swatch.needsUpdate=true;
   g.boundingSphere=null;
  }
  for(let k=0,b=40;k<n*3;k+=3,b+=44){
   colour[k]=raw[b];colour[k+1]=raw[b+1];colour[k+2]=raw[b+2];
  }
 }
 advance(dt){return this.arrival?this.arrival.advance(dt):this.m.advance(dt)}
 key(k,down){
  if(!this.arrival)this.m.key(k,down);
  else if(down&&[69,13,32].includes(k))this.arrival.accept();
 }
 point(x,y,k){
  if(this.arrival){if(k===1)this.arrival.accept(x,y);return}
  this.m.point(x,y,k);
 }
 save(){
  if(this.arrival)return this.arrival.save();
  const n=this.m.save();return Array.from(new Float64Array(this.mem,this.m.data(),n));
 }
 state(size=104){
  if(this.arrival)return this.arrival.s;
  const addr=this.m.state();return new Float64Array(this.mem,addr,size);
 }
 frame(dt,render=true){
  this.pages.begin();
  this.clock+=dt;
  if(this.arrival){
   this.arrival.draw(dt);
   if(render){
    const gl=this.gpu;gl.setRenderTarget(null);gl.clear();
    gl.render(this.scene,this.cameras[0]);this.pages.draw(gl,null,this.ch);
   }
   return;
  }
  const a=this.m.draw(dt);
  const mats=new Float32Array(this.mem,a,this.objects.length*16);
  for(let i=1;i<this.objects.length;i++){
   const o=this.objects[i],j=i*16;
   o.visible=mats[j+15]!==0;
   if(this.ch===7&&this.skyID)o.visible=o.visible&&((i>=this.skyID)===(this.clock>=4.628));
   if(!o.visible)continue;
   o.matrix.fromArray(mats,j);o.matrixWorldNeedsUpdate=true;
  }
  const state=this.state();
  this.office?.pose(state,dt);
  if(!render)return;
  const gl=this.gpu;
  const needsFeed=this.pages.mask?.[0]>0||this.pages.ink.some(c=>c[0]===9&&c[1].userData.leaf===0);
  this.light.renderDepth(gl,this.scene,this.avatars);
  if(this.feed&&needsFeed){
   gl.setRenderTarget(this.feed);gl.clear();
   gl.render(this.office?.desk||this.scene,this.cameras[1]);
  }
  gl.setRenderTarget(null);gl.clear();
  gl.render(this.scene,this.cameras[0]);
  this.pages.draw(gl,this.feed?.texture,this.ch);
  if(this.shaderError)throw Error('图形驱动无法加载材质');
 }
}
