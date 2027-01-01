import * as T from 'three';
import {texture} from './library.js';

const source=__PAINT__;
const vector=(x=0,y=0,z=0)=>new T.Vector3(x,y,z);
const fix='vec3 native(vec3 v){return vec3(-v.z,v.x,v.y);}';
const stageVertex=fix+`
 attribute vec3 swatch;
 attribute vec2 surface;
 varying vec3 Location,Facing,Pigment;
 varying vec2 Place,PA;
 #ifdef HUMAN
 uniform vec4 rows[195];
 attribute vec4 bones, weights;
 void blend(int id,float w,inout vec4 a,inout vec4 b,inout vec4 c){
   a+=rows[id*3]*w; b+=rows[id*3+1]*w; c+=rows[id*3+2]*w;
 }
 #endif
 void main(){
   vec3 p=position;
   vec3 n=normal;
   #ifdef HUMAN
    vec4 a=vec4(0.),b=vec4(0.),c=vec4(0.);
    blend(int(bones.x),weights.x,a,b,c);blend(int(bones.y),weights.y,a,b,c);
    blend(int(bones.z),weights.z,a,b,c);blend(int(bones.w),weights.w,a,b,c);
    vec4 v=vec4(p,1.);
    p=vec3(dot(a,v),dot(b,v),dot(c,v));
    n=vec3(dot(a.xyz,n),dot(b.xyz,n),dot(c.xyz,n));
   #endif
   vec4 world=modelMatrix*vec4(p,1.);
   Location=native(world.xyz);
   Facing=native(transpose(mat3(viewMatrix))*(normalMatrix*n));
   Pigment=swatch; Place=uv; PA=surface;
   gl_Position=projectionMatrix*viewMatrix*world;
 }
`;
export const operators=`
 float sat(float n){return clamp(n,0.,1.);}
 vec2 sat(vec2 n){return clamp(n,0.,1.);}
 vec3 sat(vec3 n){return clamp(n,0.,1.);}
 vec4 sat(vec4 n){return clamp(n,0.,1.);}
 float powSafe(float x,float y){return pow(max(0.,x),y);}
 vec3 powSafe(vec3 x,vec3 y){return pow(max(vec3(0.),x),y);}
 vec3 powSafe(vec3 x,float y){return powSafe(x,vec3(y));}
 vec2 powSafe(vec2 x,float y){return pow(max(vec2(0.),x),vec2(y));}
`;
const fragment=fix+operators+`
 varying vec3 Location,Facing,Pigment;
 varying vec2 Place,PA;
 uniform float Tide,Room;
 uniform float PaintClock,PaintIndex,Fantasy,Hour,Density,Lift,WidthCM,Pixels,shadowFar,Style,Strength,TimeInk,Opacity,Moon;
 uniform float Page,PupTime,ClockInk,ActiveCursor,Ready,Hover,HasRead;
 uniform vec3 StageSpace,PaperDye,SkyDye,Fibre,Sol,Stamp,Puppy,Gold,Tone,Mouse,Colour,Easel,Horizontal,Vertical,Along,SearchRay,LapLight;
 uniform sampler2D Negative,OfficeInk,Folio,Fetch,Vista;
 vec3 Sight,Viewer,Printed;
 float B;
 // Keep a clean midtone instead of raising every shadow. Work in linear RGB
 // until the last step so the monitor, plated metal and paper share one exposure.
 vec3 film(vec3 x){
    x=max(x,vec3(0.));
    vec3 shoulder=x/(.905+x*.365);
    vec3 c=mix(shoulder,vec3(1.)-.235*exp(-max(vec3(0.),x-.96)*1.05),smoothstep(.75,1.25,x));
    return mix(12.92*c,1.055*powSafe(c,1./2.4)-.055,step(vec3(.0031308),c));
 }
`;
const finish=`
 void main(){
   Sight=native(cameraPosition)-Location;
   B=length(Sight);Viewer=Sight;
   Printed=texture2D(OfficeInk,Place).rgb;
   #if defined(CHARACTER)
    PigmentLin=powSafe(Pigment,2.2);
   #endif
   #ifdef LIGHT_SHEET
    vec4 colour=vec4(0.);
    paint(colour);
    gl_FragColor=vec4(film(colour.rgb),sat(colour.a));
   #else
    vec3 colour=vec3(0.);
    paint(colour);
    gl_FragColor=vec4(film(colour),1.);
   #endif
 }
`;
function uniforms(obj){
 return Object.fromEntries(Object.entries(obj).map(([key,value])=>[key,{value}]));
}
function worldToUE(a){return vector(-a.z,a.x,a.y)}
function ueToWorld(a){return vector(a.y,a.z,-a.x)}
export const rendererUniforms=uniforms;
export class Light {
 constructor(ch,quality){
  this.ch=ch; this.quality=quality;
  this.materials=new Set();
  this.maps=uniforms({
   OfficeInk:texture('OfficeInk'),Folio:texture('Folio'),Fetch:texture('Fetch'),Vista:texture('Vista'),
   Sol:vector(1,-.47,.29),StageSpace:vector(),PaperDye:vector(1.04,1.01,.97),SkyDye:vector(.95,.986,1.1),Fibre:vector(.094,.107,.86),
   PaintIndex:ch,PaintClock:0,Hour:.13,Density:1,Lift:0,Fantasy:0,Stamp:vector(),Puppy:vector(-10000,-10000,-10000),
   LapLight:vector(),SearchRay:vector(),Negative:null,WidthCM:0,Pixels:0,shadowFar:24000,
   Easel:vector(),Horizontal:vector(),Vertical:vector(),Along:vector()
  });
  this.maps.Tide={value:0};this.maps.Room={value:0};
  this.tone=ch===7?'Daybreak':ch===2?'Daylight':ch===0||ch===8?'DayShift':'Theatre';
  this.pass=this.make(this.tone);
  this.depth=this.make('Depth');
  this.frame=-1;
 }
 make(key,actor){
  const uniformMap={...this.maps,...uniforms({
   Gold:vector(-10000,-10000,-10000),Colour:vector(1,1,1),Moon:0,Style:0,Strength:1,TimeInk:0,Opacity:1,Tone:vector(1,1,1),
   Mouse:vector(),Page:0,ClockInk:0,Ready:0,Hover:0,ActiveCursor:0,PupTime:0,HasRead:0
  })};
  const defines={};
  const silk=key==='Silk';
  const shadow=key==='Depth';
  if(actor){defines.HUMAN=1;defines.CHARACTER=1;uniformMap.rows={value:actor.rows}}
  if(silk)defines.LIGHT_SHEET=1;
  const paint=key==='Depth'?'':key==='Tandem'?'return Printed*Pigment;':actor?source[key].replace(/\bPigment\b/g,'PigmentLin'):source[key];
  if(key==='Tandem')uniformMap.OfficeInk={value:texture('Tandem')};
  // ANGLE may leave an implicit HLSL return slot undefined on early sky
  // exits. Keep an initialized accumulator for every route through the node.
  const body=paint.replace(/\breturn\s+([^;]+);/g,'{shadeOut=($1);return;}');
  const entry='void paint(inout '+(silk?'vec4':'vec3')+' shadeOut){\n'+body+'\n}\n';
  const frag=shadow?'void main(){gl_FragColor=vec4(1.);}':fragment+(key==='Daybreak'?source.ocean:'')+'\nvec3 PigmentLin;\n'+entry+finish;
  const material=new T.ShaderMaterial({name:key,defines,uniforms:uniformMap,
   vertexShader:stageVertex,fragmentShader:frag,side:T.DoubleSide,transparent:silk,depthWrite:!silk,
   colorWrite:!shadow,forceSinglePass:true,defaultAttributeValues:{uv:[0,0],surface:[0,1],swatch:[1,1,1]}});
  this.materials.add(material);
  return material;
 }
 material(obj){
  if(obj.performer){
    obj.shade=this.make(this.ch===2?'April':'SixCast',obj.performer);
    if(this.ch===2)obj.shadow=this.make('Depth',obj.performer);
  }else if(obj.name==='DawnAtSill'&&this.ch===7){obj.shade=this.make('Daybreak');obj.shade.uniforms.Room={value:1.53}}
  else if(this.ch===8&&obj.typeName==='album'){
    if(!this.album){
     this.album=this.make('DayShift');
     this.album.uniforms.OfficeInk={value:texture('Departures')};
    }
    obj.shade=this.album;
  }
  else if(this.ch===8&&obj.name.startsWith('LastReceiver')){
    obj.shade=this.make('NoSignal');
    obj.shade.uniforms.OfficeInk={value:texture('NoSignal')};
  }
  else if(obj.name==='Fanfold'&&this.ch===7)obj.shade=this.make('Tandem');
  else if(this.ch===2&&obj.name==='DeskFolio')obj.shade=this.make('Folio');
  else if(this.ch===2&&/^(Vapor|WindowShaft|ThinRuler|LampPool|Aura|NorthWindow|BrightBank)/.test(obj.name))obj.shade=this.make('Silk');
  return obj.shade||this.pass;
 }
 parameter(object,key,[x,y,z,w,count]){
  const map=object?.shade?.uniforms||this.maps;
  if(key==='Solar'){map.Hour.value=w;map.Sol.value.set(x,y,z);return}
  if(key==='Air'){map.Lift.value=x;map.Density.value=y;return}
  const name=({Hero:'Stamp',Sunward:'Sol',Nocturne:'Moon',Tint:'Colour'})[key]||key;
  if(map[name]){
   if(count===1)map[name].value=x;
   else map[name].value.set(x,y,z);
  }
 }
 setupShadow(){
  const res=this.quality===2?2048:this.quality===1?1280:768;
  if(this.shadows?.width===res)return;
  this.shadows?.dispose();
  const depth=new T.DepthTexture(res,res,T.UnsignedIntType);
  depth.minFilter=T.NearestFilter;
  depth.magFilter=T.NearestFilter;
  this.shadows=new T.WebGLRenderTarget(res,res,{depthTexture:depth,minFilter:T.NearestFilter,magFilter:T.NearestFilter});
  this.maps.Negative.value=depth;this.maps.Pixels.value=res;
  this.sun=new T.OrthographicCamera(-1,1,1,-1,.01,this.maps.shadowFar.value);
  this.lastCenter=null;
 }
 renderDepth(renderer,scene,avatars){
  if(this.ch===1||this.ch===7||this.quality===0&&this.ch===0){this.maps.WidthCM.value=0;return;}
  const m=this.maps;
  this.setupShadow();
  const width=this.ch===2?2640:this.ch===0?2400:2050;
  const center=m.Stamp.value.clone();
  if(this.ch===0)center.set(30,180,110);
  const key=ueToWorld(m.Sol.value).normalize();
  if(key.lengthSq()<.5)return;
  const pivot=ueToWorld(center);
  const half=this.maps.shadowFar.value*.5;
  const sun=this.sun;
  sun.up.set(0,1,0);
  sun.position.copy(pivot).addScaledVector(key,half);
  sun.lookAt(pivot);sun.updateMatrixWorld();
  const right=vector().setFromMatrixColumn(sun.matrixWorld,0),up=vector().setFromMatrixColumn(sun.matrixWorld,1);
  // Snap the light's plane to the shadow texels, never the character.
  const pitch=width/m.Pixels.value;
  for(const axis of [right,up]){
   const f=pivot.dot(axis);
   sun.position.addScaledVector(axis,Math.round(f/pitch)*pitch-f);
  }
  if(this.lastCenter&&this.lastCenter.distanceTo(sun.position)<1&&this.frame++%([8,4,2][this.quality])!==0)return;
  this.lastCenter=sun.position.clone();
  sun.left=sun.bottom=-width/2;sun.right=sun.top=width/2;sun.layers.set(1);
  sun.updateMatrixWorld();sun.updateProjectionMatrix();
  m.Horizontal.value.copy(worldToUE(right));m.Vertical.value.copy(worldToUE(up));
  m.Easel.value.copy(worldToUE(sun.position));m.Along.value.copy(worldToUE(key)).negate();
  m.WidthCM.value=width;
  renderer.setRenderTarget(this.shadows);
  renderer.clear();
  scene.overrideMaterial=this.depth;
  renderer.render(scene,sun);
  scene.overrideMaterial=null;
  if(this.ch===2){
   for(const actor of avatars)actor.body.material=actor.shadow;
   sun.layers.set(2);renderer.render(scene,sun);
   for(const actor of avatars)actor.body.material=actor.shade;
  }
  renderer.setRenderTarget(null);
 }
 dispose(){
  this.shadows?.dispose();
  for(const mat of this.materials)mat.dispose();
 }
}
export const wet=source.WetEdge;
