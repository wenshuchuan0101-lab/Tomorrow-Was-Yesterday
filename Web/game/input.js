const keys={
 KeyW:87,KeyS:83,KeyA:65,KeyD:68,KeyE:69,KeyJ:74,KeyQ:81,KeyR:82,
 ShiftLeft:16,ShiftRight:16,Space:32,ArrowLeft:65,ArrowUp:87,ArrowRight:68,ArrowDown:83,
 Enter:13,NumpadEnter:13,Backspace:8
};
const clamp=(n,a,b)=>Math.min(b,Math.max(a,n));
// Each key can have multiple owners. A joystick release must not cancel
// a physical key held down on a tablet with an external keyboard.
export class Controls {
 constructor(stage,events){
  this.stage=stage;this.events=events;
  this.game=document.querySelector('#game');
  this.canvas=stage.gpu.domElement;
  this.pad=document.querySelector('#touch');
  this.stick=this.pad.querySelector('#joystick');
  this.thumb=this.stick.querySelector('i');
  this.touch=matchMedia('(pointer:coarse)').matches;
  this.owners=new Map();this.lastMode='';
  document.querySelector('#tilt').hidden=!this.touch;
  window.addEventListener('keydown',e=>this.keyboard(e,true));
  window.addEventListener('keyup',e=>this.keyboard(e,false));
  for(const event of ['pointerdown','pointermove','pointerup','pointercancel','lostpointercapture']){
   this.canvas.addEventListener(event,e=>this.pointer(e));
   this.stick.addEventListener(event,e=>this.move(e));
  }
  this.game.addEventListener('contextmenu',e=>e.preventDefault());
  this.game.addEventListener('pointerdown',e=>{
   stage.audio.unlock();
   if(e.pointerType==='touch'&&!this.touch){
    this.touch=true;document.querySelector('#tilt').hidden=false;this.lastMode='';this.render();
   }
  },true);
  for(const button of this.pad.querySelectorAll('button')){
   const k=Number(button.dataset.key);
   button.addEventListener('pointerdown',e=>{
    e.preventDefault();
    if(this.events.blocked())return;
    button.setPointerCapture(e.pointerId);
    this.hold(k,'button'+e.pointerId,true);
    button.classList.add('held');
   });
   button.addEventListener('lostpointercapture',e=>{
    this.hold(k,'button'+e.pointerId,false);
    button.classList.remove('held');
   });
  }
 }
 hold(k,owner,on){
  const previous=this.owners.get(k);
  if(on){
   if(!previous){
    this.owners.set(k,new Set([owner]));this.stage.key(k,1);
   }else previous.add(owner);
  }else if(previous?.delete(owner)&&!previous.size){
   this.owners.delete(k);this.stage.key(k,0);
  }
 }
 clear(){
  this.owners.clear();this.stage.m.clearKeys();
  this.finger=this.drag=undefined;this.thumb.style.transform='';
  for(const button of this.pad.querySelectorAll('.held'))button.classList.remove('held');
 }
 keyboard(e,down){
  const code=e.code,k=keys[code];
  if(!down){
   // A modifier pressed after movement started must not swallow its release.
   if(k)this.hold(k,code,false);
   return;
  }
  if(e.isComposing||e.metaKey||e.altKey||e.ctrlKey)return;
  if(!e.repeat)this.stage.audio.unlock();
  if(this.events.menuKey(e)){e.preventDefault();return}
  if(this.events.blocked())return;
  if(!k)return;
  e.preventDefault();
  if(!e.repeat)this.hold(k,code,true);
 }
 pointer(e){
  if(this.events.blocked())return;
  const down=e.type==='pointerdown',moving=e.type==='pointermove';
  if(this.drag!==undefined&&e.pointerId!==this.drag)return;
  if(down){
   if(e.button!==0)return;
   this.drag=e.pointerId;this.canvas.setPointerCapture(e.pointerId);
   this.game.focus({preventScroll:true});
  }
  if(!moving&&this.drag!==e.pointerId)return;
  if(e.type==='lostpointercapture'||e.type==='pointercancel'){
   this.clear();return;
  }
  if(moving&&e.pointerType==='touch'&&this.drag===undefined)return;
  const box=this.canvas.getBoundingClientRect();
  const x=clamp((e.clientX-box.left)*1600/box.width,0,1599.99);
  const y=clamp((e.clientY-box.top)*900/box.height,0,899.99);
  if(!moving){
   // Re-evaluate the moving page, button or paper mask at the down / up
   // location. Touch events have no preceding hover update.
   this.stage.point(x,y,2);
   if(![8,9].includes(this.stage.ch))this.stage.frame(0,false);
  }
  this.stage.point(x,y,moving?2:down?1:0);
  if(!moving&&!down)this.drag=undefined;
  if(e.cancelable)e.preventDefault();
 }
 move(e){
  if(this.events.blocked())return;
  if(e.type==='pointerdown'){
   if(this.finger!==undefined)return;
   this.stick.setPointerCapture(e.pointerId);
   this.finger=e.pointerId;
  }
  if(this.finger!==e.pointerId)return;
  const active=e.type==='pointerdown'||e.type==='pointermove';
  if(!active)this.finger=undefined;
  const box=this.stick.getBoundingClientRect(),r=box.width*.34;
  const x=active?(e.clientX-box.left-box.width/2)/r:0,y=active?(e.clientY-box.top-box.height/2)/r:0;
  const m=Math.max(1,Math.hypot(x,y));
  this.thumb.style.transform='translate('+(r*x/m)+'px,'+(r*y/m)+'px)';
  const edge=.32;
  for(const [key,strength] of [[87,-y],[83,y],[65,-x],[68,x]])this.hold(key,'stick',strength/m>edge);
  e.preventDefault();
 }
 render(){
  const stage=this.stage,c=stage.ch,s=stage.state();
  const visible=c>=1&&c<=6&&!this.events.blocked();
  const monitor=c===2&&s[45]!==0;
  const mode=(visible?'on':'off')+c+':'+(s[18]>0)+':'+monitor+':'+this.touch;
  if(mode===this.lastMode)return;
  this.lastMode=mode;
  this.canvas.style.cursor=visible&&monitor?'none':'default';
  this.pad.hidden=!visible||!this.touch||s[18]>0;
  this.pad.dataset.ch=c;
  this.stick.hidden=monitor;
  this.pad.querySelector('#press').hidden=![1,3].includes(c);
  this.pad.querySelector('#jump').hidden=c===1||monitor;
  this.pad.querySelector('#recall').hidden=c===1||monitor;
  this.pad.querySelector('#hint').hidden=monitor;
  if((this.pad.hidden||monitor)&&this.finger!==undefined)this.clear();
 }
}
