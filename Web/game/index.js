import {Stage} from './stage.js';
import {AudioDesk,warmChapter,program} from './library.js';
import {Controls} from './input.js';
import {Menu,names} from './menu.js';
const $=s=>document.querySelector(s);
const url=new URLSearchParams(location.search);
const inspect=__DEV__&&url.has('inspect');
const soft=matchMedia('(pointer:coarse)').matches;
const slot='intern007.web.v1.';
const memory=new Map();
const ambience=['Rail','Office','Feather','Office','Pulse','Sea','Glass','Sea','Rail','Office'];
const defaults={quality:soft?0:1,sensitivity:1,volume:.68,assist:false,
 gentle:matchMedia('(prefers-reduced-motion:reduce)').matches,words:true,large:soft};
const load=n=>{
 try{return memory.get(n)||JSON.parse(localStorage.getItem(slot+n))}
 catch{return null}
};
function settings(){
 const o={...defaults},saved=load('settings');
 if(saved)for(const k of Object.keys(o)){
  const val=saved[k];
  if(typeof val!==typeof o[k])continue;
  if(k==='quality'&&![0,1,2].includes(val))continue;
  if(k==='sensitivity'&&!(val>=.3&&val<=2))continue;
  if(k==='volume'&&!(val>=0&&val<=1))continue;
  o[k]=val;
 }
 return o;
}
function fail(error,retry){
 const outdated=error.status===404||error.status===410;
 const again=retry&&!outdated;
 if(again)console.warn(error);
 else console.error(error);
 document.body.dataset.err='true';
 $('#loading').hidden=false;
 $('#loadtitle').textContent='暂时无法打开游戏';
 const graphic=/WebGL|graphic|图形|context/i.test(error.message);
 $('#loadnote').textContent=graphic?'请在支持 WebGL 2 的新版浏览器中打开，启用硬件加速后重新载入。':
  !window.DecompressionStream?'请使用新版 Edge、Chrome、Safari 或 Firefox。':'请检查网络后重试。已写入的存档会保留。';
 if(outdated)$('#loadnote').textContent='网页资源已更新。重新载入后可以继续游玩。';
 const button=$('#loading button');
 button.hidden=false;
 button.textContent=again?'重新连接':'重新载入';
 button.onclick=e=>{
  e.stopPropagation();
  if(again){
   delete document.body.dataset.err;
   button.hidden=true;button.onclick=null;
   $('#loadnote').textContent='';
   retry();
  }else{
   const newer=new URL(location.href);
   newer.searchParams.set('_edition',Date.now());
   location.replace(newer);
  }
 };
}
class Game{
 constructor(){
  this.audio=new AudioDesk();
  this.options=settings();
  this.audio.volume(this.options.volume);
  this.ch=0;this.loading=true;this.last=0;this.elapsedSave=0;this.rest=0;
  this.stage=new Stage($('#screen'),$('#ink'),this.audio,this.options);
  this.menu=new Menu(this);
  this.controls=new Controls(this.stage,{
   blocked:()=>this.loading||!!this.menu.page||this.ch===0,
   menuKey:e=>this.menu.key(e)
  });
  this.tick=this.tick.bind(this);
 }
 async boot(){
  this.stage.init(await program());
  const param=Number(url.get('chapter')||0);
  const c=Number.isInteger(param)&&param>=1&&param<=(inspect?9:6)?param:0;
  if(__DEV__){
   window.stage=this.stage;
   window.game=this;
   window.start=c=>this.open(c,{replay:true});
  }
  addEventListener('blur',()=>this.interrupt());
  addEventListener('pagehide',()=>this.store());
  document.addEventListener('visibilitychange',()=>{
   if(document.hidden)this.interrupt();
   this.last=performance.now();
  });
  addEventListener('resize',()=>{
   this.stage.resize();
   if(!this.loading)this.stage.frame(0);
  });
  $('#screen').addEventListener('webglcontextlost',e=>{
   e.preventDefault();this.interrupt();this.loading=true;fail(Error('WebGL context lost'));
  });
  document.addEventListener('fullscreenchange',()=>{
   const b=$('#dialog [data-do=screen]');
   if(b)b.textContent=document.fullscreenElement?'退出全屏':'全屏';
  });
  await this.open(c,{replay:c!==0});
  if(!inspect)requestAnimationFrame(this.tick);
 }
 notice(text){
  clearTimeout(this.timer);
  const el=$('#toast');el.textContent=text;el.hidden=false;
  this.timer=setTimeout(()=>el.hidden=true,3400);
 }
 async fullscreen(){
  try{
   if(document.fullscreenElement)await document.exitFullscreen();
   else if(document.documentElement.requestFullscreen)await document.documentElement.requestFullscreen();
   else if(document.documentElement.webkitRequestFullscreen)document.documentElement.webkitRequestFullscreen();
   else this.notice('此浏览器可横屏游玩');
  }catch{this.notice('浏览器未允许全屏')}
 }
 write(key,value){
  memory.set(key,value);
  try{localStorage.setItem(slot+key,JSON.stringify(value));this.volatile=false}
  catch{
   if(!this.volatile)this.notice('浏览器未允许保存，本次进度只在当前页面保留');
   this.volatile=true;
  }
 }
 read(key){
  const saved=load(key);
  if(!saved)return;
  const {ch,data}=saved;
  if(!Number.isInteger(ch)||ch<1||ch>9||!Array.isArray(data))return;
  const expected=ch===7?0:ch===8?1:ch===9?6:157;
  if(data.length!==expected||!data.every(n=>Number.isFinite(n)&&Math.abs(n)<1e9))return;
  return saved;
 }
 store(done=false){
  if(inspect||this.loading||!this.ch||this.menu.page==='credits'||this.failed)return;
  const c=this.ch;
  const data=c===7?[]:c===8?[this.stage.state()[2]]:this.stage.save();
  if(!data.every(Number.isFinite))return;
  const key=this.replay?'review':'story';
  const complete=c===7&&(done||(this.read(key)?.complete&&this.read(key)?.ch===7));
  this.write(key,{ch:c,data,time:Date.now(),complete:!!complete});
  this.lastSaved=!this.volatile;this.elapsedSave=0;this.stage.dirty=false;
 }
 setting(key,value){
  if(!(key in defaults))return;
  this.options[key]=value;
  this.write('settings',this.options);
  this.audio.volume(this.options.volume);
  this.stage.settings();
  this.stage.frame(0);
 }
 interrupt(){
  if(this.loading||inspect)return;
  this.controls.clear();
  if(this.ch&&!this.menu.page)this.menu.pause();
  this.audio.pause(true);
 }
 async open(c,{data=null,replay=false,leaf=false,transition=false}={}){
  if(__DEV__)window.ready=false;
  if(this.ch!==c&&!transition)this.store();
  this.loading=true;this.lastSaved=false;
  this.controls.clear();
  this.menu.close();
  this.ch=c;this.replay=replay;
  let show,loadingAssets=false;
  try{
   $('#tools').hidden=true;$('#home').hidden=true;
   const loading=$('#loading');
   if(!transition)loading.hidden=false;
   else show=setTimeout(()=>loading.hidden=false,440);
   $('#loadtitle').textContent=names[c];
   const progress=p=>$('.track i').style.transform='scaleX('+(.03+.97*p)+')';
   progress(0);
   loadingAssets=true;
   const ticket=this.ticket={};
   await warmChapter(c,p=>{if(this.ticket===ticket)progress(p)});
   loadingAssets=false;
   this.stage.start(c,c===8?null:data,leaf);
   if(c===8&&data){
    for(let i=0;i<Math.min(3,data[0]);i++){
     for(let k=0;k<6;k++){this.stage.advance(.1);this.stage.frame(.1,false)}
     this.stage.key(69,1);
    }
    this.stage.advance(0);
    this.stage.frame(0);
   }
   this.audio.loop(ambience[c]);
   this.loading=false;this.rest=0;
   this.menu.setTitle();
   this.last=performance.now();
   loading.hidden=true;
   if(this.ch)this.store();
   if(__DEV__)window.ready=true;
  }catch(e){
   if(loadingAssets&&window.DecompressionStream){
    fail(e,()=>this.open(c,{data,replay,leaf}));
   }else{this.failed=true;fail(e)}
  }finally{clearTimeout(show)}
 }
 tick(time){
  if(this.failed)return;
  const elapsed=Math.max(0,Math.min(.1,(time-this.last)*.001));this.last=time;
  try{
   if(!this.loading&&!this.menu.page&&!document.hidden){
    const stage=this.stage;
    this.rest+=elapsed;
    let delta=0,next=-1;
    const step=1/60;
    while(this.rest>=step-1e-7){
     this.rest-=step;delta+=step;
     next=stage.advance(step);
     if(next!==-1)break;
    }
    if(next>=0){
     if(this.ch===7){this.store(true);this.menu.credits()}
     else this.open(next,{replay:this.replay,transition:true,leaf:this.ch<=5&&next===this.ch+1});
    }else if(delta){
     stage.frame(delta);
     this.controls.render();
     this.elapsedSave+=delta;
     if(this.ch&&((stage.dirty&&this.elapsedSave>.25)||this.elapsedSave>7.5))this.store();
    }
   }
   requestAnimationFrame(this.tick);
  }catch(err){this.failed=true;fail(err)}
 }
}
try{const game=new Game();await game.boot()}catch(err){fail(err)}
