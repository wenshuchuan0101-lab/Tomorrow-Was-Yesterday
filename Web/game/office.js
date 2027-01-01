// The two cameras share the authored centimetre-space office. The desktop
// and work feed use the exact same tables, props and press coordinates.
import * as T from 'three';
import {plan,texture} from './library.js';
import {makeStudio} from './stage.js';
const vec=(x=0,y=0,z=0)=>new T.Vector3(x,y,z);
const ramp=(t,a,b)=>{const r=Math.min(1,Math.max(0,(t-a)/(b-a)));return r*r*(3-2*r)};
export const setAt=(x,y,z,pitch,yaw,roll,sx=1,sy=1,sz=1)=>{
 const p=pitch*Math.PI/180,q=yaw*Math.PI/180,r=roll*Math.PI/180;
 const a=Math.cos(p),b=Math.sin(p),c=Math.cos(q),d=Math.sin(q),e=Math.cos(r),f=Math.sin(r);
 return new T.Matrix4().set(c*a*sx,(b*c*f-d*e)*sy,(-c*b*e-d*f)*sz,x,
  d*a*sx,(b*d*f+c*e)*sy,(-d*b*e+c*f)*sz,y,b*sx,-a*f*sy,a*e*sz,z,0,0,0,1);
};
function decode(){
 const view=new DataView(plan);
 const start=4+view.getUint32(0,true);
 const {geos,bodies}=JSON.parse(new TextDecoder().decode(new Uint8Array(plan,4,start-4)));
 const library={
  Cube:[new T.BoxGeometry(100,100,100)],
  Cylinder:[new T.CylinderGeometry(50,50,100,28).rotateX(Math.PI/2)],
  Sphere:[new T.SphereGeometry(50,24,16)],
  Plane:[new T.PlaneGeometry(100,100)]
 };
 for(const [key,[from,len]] of Object.entries(geos)){
  const parts=[];
  for(let ptr=start+from;ptr<start+from+len;){
   const section=view.getUint32(ptr,true),nv=view.getUint32(ptr+4,true),ni=view.getUint32(ptr+8,true);
   ptr+=12;
   const geo=new T.BufferGeometry(),p=new Float32Array(nv*3),n=new Int8Array(nv*3);
   for(let i=0;i<nv;i++,ptr+=15)for(let k=0;k<3;k++){
    p[3*i+k]=view.getFloat32(ptr+4*k,true);n[3*i+k]=view.getInt8(ptr+12+k);
   }
   const idx=nv<65536?new Uint16Array(ni):new Uint32Array(ni);
   for(let i=0;i<ni;i++,ptr+=4)idx[i]=view.getUint32(ptr,true);
   geo.setAttribute('position',new T.BufferAttribute(p,3));
   geo.setAttribute('normal',new T.BufferAttribute(n,3,true));
   geo.setIndex(new T.BufferAttribute(idx,1));
   parts[section]=geo;
  }
  library[key]=parts;
 }
 return {library,bodies};
}
function canvasInk(w,h,paint){
 const canvas=document.createElement('canvas');canvas.width=w;canvas.height=h;
 paint(canvas.getContext('2d'));
 const t=new T.CanvasTexture(canvas);t.colorSpace=T.SRGBColorSpace;t.anisotropy=4;return t;
}
function shadow(){
 return canvasInk(128,128,c=>{
  const g=c.createRadialGradient(64,64,0,64,64,64);
  g.addColorStop(0,'#160f2cba');g.addColorStop(.52,'#2616327d');g.addColorStop(1,'#31183500');
  c.fillStyle=g;c.fillRect(0,0,128,128);
 });
}
function seal(){
 return canvasInk(256,256,c=>{
  c.translate(128,128);c.strokeStyle=c.fillStyle='#a1282c';c.lineWidth=7;
  for(const r of [119,102]){c.beginPath();c.arc(0,0,r,0,Math.PI*2);c.stroke();}
  c.font='bold 74px "Microsoft YaHei",sans-serif';c.textAlign='center';
  c.fillText('已阅',0,31);c.fillRect(-49,-57,98,7);c.fillRect(-49,51,98,7);
 });
}
function pcFace(){
 return canvasInk(768,424,c=>{
  c.fillStyle='#43737b';c.fillRect(0,0,768,424);c.fillStyle='#d8dbce';c.fillRect(34,26,685,366);
  c.fillStyle='#315567';c.fillRect(34,26,685,43);c.fillStyle='#8ba6a1';c.fillRect(34,69,111,323);
  for(let i=0;i<9;i++)for(let j=0;j<5;j++){
   c.fillStyle=j===0?'#8d9791':i===5?'#bb7b63':'#abbeb0';
   c.fillRect(173+j*104,95+i*31,64+11*Math.sin(i+11*j),7);
  }
 });
}
function inOffice(arr,x,y){for(const [a,b,c,d] of arr)if(x>a&&x<b&&y>c&&y<d)return true;return false}
export class Office{
 constructor(stage){
  this.stage=stage;
  const ch=stage.ch;
  this.ch=ch;
  this.desk=ch===6?new T.Scene():stage.scene;
  this.root=makeStudio(this.desk);
  this.desk.background=new T.Color(ch===7?0xf6ab83:0xffe7c7);
  this.desk.fog=new T.FogExp2(ch===7?0xde9476:0xd9c6b9,ch===7?.00074:.00086);
  this.materials=new Map();this.local=[];this.blockers=[];this.walk=[];
  const {library,bodies}=decode();
  this.library=library;
  this.paper=this.group();this.press=this.group();this.robot=this.group();
  this.opposite=this.group();this.visitor=this.group();this.seat=this.group();
  this.badge=this.group();this.door=this.group();this.chair=this.group();this.world=this.group();
  this.steel=this.stock('metal',0x514756);
  this.ready=this.stock('light',0xf6bf5d);
  this.red=this.stock('light',0xee3528);
  this.shadow=shadow();this.pc=pcFace();this.seal=seal();
  this.local.push(this.shadow,this.seal,this.pc);
  this.instanceSets=new Map();
  const members=new Set();
  for(const [mesh,xform,col,role] of bodies){
   const [x,y,z]=xform;
   if((ch===1||ch===6)&&x<-242)continue;
   if(ch===6&&(x<372&&Math.abs(x)>10||y<80&&Math.abs(y)>10))continue;
   if(ch===7){
    if(x>-219&&(x!==0||y!==0))continue;
    if(x>=-858&&x<=-842&&y>=117&&y<=314&&z>1&&z<252)continue;
   }
   if(role==='bot'&&ch!==1&&ch!==9)continue;
   if(mesh==='Cube'&&xform.slice(6).every(k=>k===1)&&role==='door')continue;
   const isChair=mesh.startsWith('SM_Reference')&&Math.abs(x-694.5)<43&&Math.abs(y-462)<45;
   let owner=isChair?this.chair:({visitor:this.visitor,opposite:this.opposite,press:this.press,paper:this.paper,badge:this.badge,door:this.door,bot:this.robot})[role]||this.world;
   let matrix=setAt(...xform);
   if(role==='bot')matrix.setPosition(x,y,z);
   if(ch===9&&role==='visitor'){
    // Instance the existing meeting chair under the lead at the animated seat anchor.
    const other=setAt(613,-535,0,0,90,0).multiply(setAt(613,-293,0,0,-90,0).invert()).multiply(matrix);
    library[mesh]?.forEach((g,j)=>this.instance(this.seat,g,this.stock('matte',0xffffff),other,col[j]??col[0]??0xd9c9bb,true));
   }
   // one compaction per geometry section and material, including the original desk objects
   library[mesh]?.forEach((g,j)=>{
    let colour=col[j]??col[0]??0xf0e1c7;
    const metallic=mesh.includes('Steel')||mesh.includes('Lever')||role==='press'&&j===1;
    const window=role==='pc'||role==='glow'||role==='glass';
    let mat=role==='red'?this.red:role==='ready'?this.ready:role==='pc'?this.stock('pc',0xe7faff):window?this.stock('light',colour):metallic?this.steel:this.stock('matte',0xffffff);
    const cast=!['floor','roof','glow','pc','joint','glass'].includes(role)&&z<303;
    const tint=mat.color.getHex()===0xffffff?colour:0xffffff;
    this.instance(owner,g,mat,matrix,tint,cast);
    if(this.ch!==1||role==='joint'||role==='floor'||role==='bot'||role==='badge'||role==='door'||isChair)return;
    g.computeBoundingBox();
    const box=g.boundingBox.clone().applyMatrix4(matrix);
    const {min:l,max:h}=box;
    if(l.z<7.45&&h.z>1.3&&h.x>-170&&l.x<812&&h.y>112&&l.y<582){
     this.blockers.push([l.x-3.2,h.x+3.2,l.y-3.2,h.y+3.2]);
    }
    if(l.z<158&&h.z>24&&l.z>=-4&&h.x>408&&l.x<863){
     if(h.y-l.y>2&&h.x-l.x>1.6)this.walk.push([l.x-12,h.x+12,l.y-12,h.y+12]);
    }
    if(l.z<3&&h.z>7&&Math.abs(h.y-l.y)<96&&Math.abs(h.x-l.x)<96&&!members.has(mesh+','+x+','+y)){
     members.add(mesh+','+x+','+y);
     this.ellipse(this.world,x,y,.28,(h.x-l.x)*1.34+8,(h.y-l.y)*1.28+8,.36);
    }
   });
  }
  this.addCity();
  this.realise();
  this.robot.visible=this.badge.visible=false;
  this.paperFace=this.plane(this.paper,627.4,394,77.89,18.3,25.8,texture('DeskForm00'),-.5*Math.PI,true);
  this.sealed=this.plane(this.paper,635,390.9,77.97,5.6,5.6,this.seal,-1.74,false);
  this.pressShadow=this.ellipse(this.world,626,377.4,78,8,8,.84);
  this.paws=this.ellipse(this.world,627,394,77.98,38,27,.21);
  this.paws.position.z=77.48;
  const hemi=new T.HemisphereLight(0xfff4e9,0xd1b7d6,1.53);
  const sun=this.sun=new T.DirectionalLight(ch===7?0xffb46c:0xffda9b,2.18);
  const tx=ch===7?-580:425,ty=ch===7?217:318;
  sun.position.set(ty+450,990,-tx+(ch===7?962:-767));
  sun.target.position.set(ty,42,-tx);
  sun.castShadow=true;
  const box=ch===7?710:805;
  Object.assign(sun.shadow.camera,{left:-box,right:box,bottom:-box,top:box,near:1,far:3300});
  const res=stage.quality>0?2048:1024;
  sun.shadow.mapSize.set(res,res);
  sun.shadow.bias=-.00012;sun.shadow.normalBias=.54;
  sun.shadow.camera.updateProjectionMatrix();
  const cool=new T.DirectionalLight(0xb4dfff,.72);
  cool.position.set(-725,420,540);
  this.desk.add(hemi,sun,sun.target,cool);
  Object.assign(stage.gpu.shadowMap,{enabled:true,autoUpdate:false,needsUpdate:true,type:T.PCFShadowMap});
  this.setShift();
 }
 group(){
  const o=new T.Group();this.root.add(o);return o;
 }
 stock(family,tint){
  const key=family+':'+tint;
  if(!this.materials.has(key)){
   const m=family==='matte'||family==='metal'?
    new T.MeshStandardMaterial({color:tint,metalness:family==='metal'?.44:.02,roughness:family==='metal'?.39:.81,side:T.DoubleSide}):
    new T.MeshBasicMaterial({color:tint,map:family==='pc'?this.pc:null,side:T.DoubleSide});
   this.materials.set(key,m);
  }
  return this.materials.get(key);
 }
 instance(parent,geometry,mat,matrix,tint,shadow){
  const id=parent.id+'/'+geometry.id+'/'+mat.id+'/'+Number(shadow);
  if(!this.instanceSets.has(id))this.instanceSets.set(id,{parent,geometry,mat,shadow,list:[]});
  this.instanceSets.get(id).list.push([matrix,tint]);
 }
 realise(){
  for(const {parent,geometry,mat,shadow,list} of this.instanceSets.values()){
   const batch=new T.InstancedMesh(geometry,mat,list.length);
   for(let i=0;i<list.length;i++){
    batch.setMatrixAt(i,list[i][0]);batch.setColorAt(i,new T.Color(list[i][1]));
   }
   batch.receiveShadow=mat.isMeshStandardMaterial===true;batch.castShadow=shadow;parent.add(batch);
  }
  this.instanceSets.clear();
 }
 addCity(){
  const mat=this.stock('matte',0xffffff);
  const box=this.library.Cube[0];
  const hues=[0x94809c,0xb69795,0x807496,0xa5a2b5,0xccacac];
  for(let i=0;i<32;i++){
   const x=i<16?1080+Math.sin(i*4.34)*117:-1290+(i-16)*160;
   const y=i<16?(i-7)*165:1180+Math.sin(i*.75)*115;
   const z=195+134*Math.sin(i*17.61)+86*Math.cos(i*7.55);
   const width=1.2+.46*Math.cos(i*8.1);
   this.instance(this.world,box,mat,setAt(x,y,z-325,0,0,0,width,width*.94,6.5),hues[i%5],false);
   this.instance(this.world,box,mat,setAt(x,y,z,0,0,0,width+.13,width+.08,.08),0xffe4c1,false);
   for(let j=1;j<=5;j++)this.instance(this.world,box,mat,setAt(x,y,z-38*j,0,0,0,width+.03,width+.02,.09),0xebdfd0,false);
  }
 }
 plane(parent,x,y,z,w,h,map,rot=0,opaque=false){
  const g=new T.PlaneGeometry(w,h);
  const m=new T.MeshBasicMaterial({map:map??null,transparent:!opaque,side:T.DoubleSide,depthWrite:opaque});
  const mesh=new T.Mesh(g,m);
  mesh.position.set(x,y,z);mesh.rotation.z=rot;
  parent.add(mesh);this.local.push(m);return mesh;
 }
 ellipse(parent,x,y,z,w,h,alpha){
  const o=this.plane(parent,x,y,z,w,h,this.shadow);
  o.material.opacity=alpha;return o;
 }
 prop(entry,key,x,y,z,tint,intensity){
  const lib=this.library;
  if(!lib.Rim)lib.Rim=[new T.TorusGeometry(41,6,6,32)];
  const g=key==='Pear'||key==='Leaf'?lib.Sphere[0]:key==='Roll'?lib.Cylinder[0]:key==='Rim'?lib.Rim[0]:lib.Cube[0];
  const m=this.stock(intensity>1.5?'light':'matte',tint);
  const mesh=new T.Mesh(g,m);mesh.scale.set(x*.01,y*.01,z*.01);
  mesh.castShadow=mesh.receiveShadow=true;entry.add(mesh);
 }
 blocks(x,y){
  return inOffice(this.blockers,x,y);
 }
 setShift(){
  this.door.visible=this.ch===9;this.badge.visible=false;this.robot.visible=false;this.chair.position.set(0,0,0);
 }
 pose(s,dt){
  if(this.ch===9)return;
  if(this.ch===7){
   this.root.visible=s[1]<4.628;
   if(!this.root.visible)this.desk.background=null;
   return;
  }
  const t=this.ch===6?-1:s[27];
  const up=ramp(t,0,.095),hit=ramp(t,.091,.175),back=ramp(t,.19,.4),home=ramp(t,.42,.52);
  const move=up*(1-back);
  this.press.position.set(9*move,13.5*move,up*15.7-hit*16.66+back*16.66-home*15.7);
  this.pressShadow.position.set(626+move*9,377.4+move*13.5,move>.34?77.99:78.51);
  this.pressShadow.material.opacity=.2+.49*hit*(1-back);
  this.sealed.visible=t>=.175&&t<.582;
  const slide=t<.58?0:(t<.582?-40:40*(1-ramp(t,.582,.747)));
  this.paper.position.y=slide-36*ramp(t,.419,.572)*(1-ramp(t,.58,.582));
  const index=(s[28]+Number(t>.58))%7;
  const paint=texture('DeskForm0'+index);
  if(paint)this.paperFace.material.map=paint;
  this.ready.color.set(t>=0?0xbb9171:0xfed26a);
  this.red.color.set(0xe74c3d).multiplyScalar(1.04+.12*Math.sin(s[1]*3.1));
  if(t>=0||this.wasPress)this.stage.gpu.shadowMap.needsUpdate=true;
  this.wasPress=t>=0;
 }
 dispose(){
  const all=new Set();
  this.desk.traverse(o=>{if(o.geometry&&!o.geometry.userData.stock)all.add(o.geometry);if(o.isInstancedMesh)o.dispose()});
  for(const g of Object.values(this.library).flat())if(g)all.add(g);
  for(const x of [...this.local,...this.materials.values(),...all])x.dispose();
  this.sun.shadow.dispose();
  this.stage.gpu.shadowMap.enabled=false;
 }
}
