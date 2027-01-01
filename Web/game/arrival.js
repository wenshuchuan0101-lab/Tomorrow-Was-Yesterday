// Frame units match LS_MeetingStaffBadge (30 fps). Animation, badge, camera,
// chairs, hand and the door all sample the same clock, including while held.
import * as T from 'three';
import {arrival,cast,Performer} from './library.js';
import {setAt} from './office.js';
import {cameraPose} from './stage.js';
const vec=(...a)=>new T.Vector3(...a);
const mix=(a,b,t)=>a+(b-a)*t;
function ramp(f,a,b){const t=Math.min(1,Math.max(0,(f-a)/(b-a)));return t*t*(3-2*t)}
function pose(f){
 f=Math.min(822,Math.max(0,f));
 const i=Math.min(821,Math.floor(f)),p=[];
 for(let j=0;j<37;j++)p[j]=mix(arrival[37*i+j],arrival[37*i+37+j],f-i);
 return p;
}
const part=(pose,i)=>setAt(...pose.slice(i,i+6));
const apply=(o,m)=>{o.matrixAutoUpdate=false;o.matrix.copy(m);o.matrixWorldNeedsUpdate=true};
function actor(stage,key){
 const o=new T.Group();
 o.performer=new Performer();
 const body=new T.Mesh(cast(key),stage.light.material(o));
 o.add(body);stage.root.add(o);
 return o;
}
export class Arrival{
 constructor(stage,save){
  this.stage=stage;
  this.s=new Float64Array(104);this.s[0]=9;
  this.frame=Math.max(0,Math.min(save?.[0]||0,1000));
  this.pass=!!save?.[1];this.sit=!!save?.[2];this.take=!!save?.[3];
  this.elapsed=save?.[4]||0;
  this.robotTime=save?.[5]||0;
  this.tagged=false;
  const room=stage.office;
  room.robot.visible=true;room.sealed.visible=false;
  this.refs=[[room.badge,12],[room.door,18],[room.seat,24],[room.opposite,30]]
    .map(([prop,k])=>[prop,k,part(pose(0),k).invert()]);
  this.guide=actor(stage,'RinSurface');
  this.sleeve=actor(stage,'OfficeArms');
  apply(this.sleeve,setAt(613,-293,118,0,-90,0));
  this.weight=room.ellipse(room.world,613,-516,.27,73,59,.47);
  this.alive=true;
 }
 save(){return [this.frame,+this.pass,+this.sit,+this.take,this.elapsed,this.robotTime]}
 advance(dt){
  const a=this.frame;
  this.elapsed+=dt;
  this.frame=Math.min(30*dt+a,!this.pass?52.2:822);
  if(a<256&&this.frame>=256)this.stage.audio.sound('Latch',.44);
  if(a<153&&this.frame>=153)this.stage.audio.sound('Drawer',.29,.8);
  if(a<52.2&&this.frame>=52.2||a<822&&this.frame>=822)this.stage.dirty=true;
  if(this.sit)this.robotTime+=dt;
  if(this.take&&this.robotTime>3.73)return 1;
  return -1;
 }
 accept(x,y){
  if(!this.target)return;
  const [px,py,r,phase]=this.target;
  if(x!==undefined&&Math.hypot(x-px,y-py)>r&&Math.hypot(x-px,y-py-74)>r*.75)return;
  if(phase===0){
   this.stage.audio.sound('Paper');this.pass=true;
  }else if(phase===1){
   this.sit=true;this.stage.audio.sound('Drawer',.55,.74);
  }else{
   this.take=true;this.robotTime=2.15;this.stage.audio.sound('Chime',.53);
  }
  this.target=null;this.stage.dirty=true;
 }
 draw(dt){
  let f=this.frame,t=this.robotTime;
  const stage=this.stage,room=stage.office;
  const c=stage.cameras[0],p=pose(f);
  const mark=ramp(f,32,64)*(1-ramp(f,66,99))*(stage.options.gentle?.5:1);
  const a=part(p,0),lean=vec(mark*27,mark*5,mark*2).applyMatrix4(a);
  const lens=[lean.x,lean.y,lean.z,p[3]+mark*.8,p[4]+mark*1.65,p[5],p[36]];
  this.refs.forEach(([o,k,local])=>apply(o,part(p,k).multiply(local)));
  const guide=this.guide;
  apply(guide,part(p,6));
  guide.performer.perform(f<822?'RinArrival':'RinDeskSurface',f<822?f/30:this.elapsed-27.4,f>=822,stage.clock);
  this.sleeve.visible=f>30&&f<114;
  if(this.sleeve.visible)this.sleeve.performer.perform('Accept08',f/30,false,stage.clock);
  room.badge.visible=f<116;
  this.weight.position.set(p[6],p[7],.3);
  // The camera and the seat move on overlapping curves. The desktop robot
  // stays fixed until the actual pickup, then leaves the desk in an arc.
  const pull=ramp(t,0,.64),sit=ramp(t,.49,1.84),bend=ramp(t,1.35,2.1);
  const go=ramp(t,2.15,3.2),down=ramp(t,2.87,3.73);
  room.chair.position.x=30*pull-17*sit;
  room.robot.position.set(32*go+31*down,-39*go-49*down,13*Math.sin(Math.PI*go)-75.5*down);
  const front=[762,456,158,-40,178,0,79],seat=[704,462,118,-27,146,0,70];
  const focus=[682,477,111,-25,140,0,62],deploy=[723,421,99,-53,205,0,74];
  for(let i=0;i<7;i++)lens[i]=mix(mix(mix(mix(lens[i],front[i],pull),seat[i],sit),focus[i],bend),deploy[i],down);
  cameraPose(c,...lens);
  if(f>257&&f<305||t>0&&t<1.86||t>=2.15)stage.gpu.shadowMap.needsUpdate=true;
  this.s[1]=f/30;this.s[2]=!this.pass?0:!this.sit?1:!this.take?2:3;
  const call=(x,y,z,r,code)=>{
   const screen=vec(y,z,-x).project(c);
   const px=Math.max(74,Math.min(1526,800+800*screen.x)),py=Math.max(95,Math.min(820,450-450*screen.y));
   this.target=[px,py,r,code];
   stage.pages.add(1,'E',px,py-74,21+1.1*Math.sin(3*stage.clock),0,0,.98);
  };
  this.target=null;
  if(!this.pass&&f>=52.19)call(...p.slice(12,15),145,0);
  if(f>=822&&!this.sit)call(694.5,462,63,294,1);
  if(this.sit&&t>=1.97&&!this.take)call(634,518,80.5,120,2);
  if(stage.options.words&&f>=697&&(f<822||t>0&&t<.82))
   stage.pages.add(2,'周组长　八号位。桌上那台小车是上个设计师留下的。',800,795,stage.options.large?32:26,1390,0,1);
  const cover=Math.max(1-ramp(f,0,12),ramp(t,3.34,3.71));
  if(cover>.01)stage.pages.add(7,'',0,0,1600,900,0x142333,cover);
 }
}
