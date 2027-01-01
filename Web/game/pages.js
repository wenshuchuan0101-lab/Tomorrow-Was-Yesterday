import * as T from 'three';
import {texture} from './library.js';
import {wet,operators,rendererUniforms as uniforms} from './light.js';

const colour=c=>'#'+(c&0xffffff).toString(16).padStart(6,'0');
const solid=0xfff3d4;
const quadVS=`varying vec2 UV;
 void main(){UV=vec2(uv.x,1.-uv.y);gl_Position=vec4(position.xyz,1.);}`;
const sheetVS=`attribute vec4 shade;varying vec4 tint;varying vec2 coord;
 void main(){tint=shade;coord=uv;gl_Position=vec4(position.x/800.-1.,1.-position.y/450.,0.,1.);}`;
const unlit={side:T.DoubleSide,transparent:true,depthWrite:false,depthTest:false,forceSinglePass:true};
const makeCanvas=(canvas,w,h)=>{
 canvas.width=w;canvas.height=h;
 const c=canvas.getContext('2d');
 c.scale(w/1600,h/900);c.textBaseline='middle';c.lineJoin='round';c.lineCap='round';return c;
};
export class Pages{
 constructor(hud){
  this.ctx=makeCanvas(hud,1920,1080);
  this.ortho=new T.OrthographicCamera(-1,1,1,-1,0,2);
  this.geometry=new T.PlaneGeometry(2,2);
  this.wash=new T.Mesh(this.geometry,new T.ShaderMaterial({...unlit,
   uniforms:uniforms({Motion:new T.Vector3(),Blot:new T.Vector3(1,.181,.098),ViewShape:new T.Vector3(),Desk:null,alpha:1}),
   vertexShader:quadVS,fragmentShader:operators+`
   varying vec2 UV;uniform sampler2D Desk;
   uniform vec3 Motion,Blot,ViewShape;uniform float alpha;
   vec4 coverage(){`+wet+`}
   void main(){gl_FragColor=coverage();gl_FragColor.a*=alpha;}`}));
  this.wash.frustumCulled=false;
  this.ink=[];
  this.leaves=[];
 }
 begin(){
  this.ctx.clearRect(0,0,1600,900);
  this.mask=null;
  this.ink.length=0;
  this.sheetCount=0;
 }
 add(...cmd){this.ink.push(cmd);}
 sheet(memory,leaf,verts,uvs,colors,n,indices,ni){
  const num=this.sheetCount++;
  let sheet=this.leaves[num];
  if(!sheet){
   const mat=new T.ShaderMaterial({...unlit,uniforms:uniforms({leafTex:null,feed:0}),vertexShader:sheetVS,
    fragmentShader:`uniform sampler2D leafTex;uniform float feed;
    varying vec4 tint;varying vec2 coord;
    void main(){vec4 t=texture2D(leafTex,vec2(coord.x,mix(coord.y,1.-coord.y,feed)));
      if(feed<.5)t.rgb=mix(t.rgb*12.92,1.055*pow(max(t.rgb,vec3(0.)),vec3(1./2.4))-.055,step(vec3(.0031308),t.rgb));
      gl_FragColor=t*tint;}`});
   sheet=new T.Mesh(new T.BufferGeometry(),mat);
   sheet.frustumCulled=false;this.leaves.push(sheet);
  }
  let g=sheet.geometry;
  if(!g.index||g.index.count!==ni||g.attributes.position.count!==n){
   g.dispose();sheet.geometry=g=new T.BufferGeometry();
   // Screen space positions only have two components. The sort key must be finite.
   g.boundingSphere=new T.Sphere(new T.Vector3(),2400);
   g.setAttribute('position',new T.BufferAttribute(new Float32Array(n*2),2));
   g.setAttribute('uv',new T.BufferAttribute(new Float32Array(n*2),2));
   g.setAttribute('shade',new T.BufferAttribute(new Uint8Array(n*4),4,true));
   g.setIndex(new T.BufferAttribute(new Uint32Array(ni),1));
  }
  const update=(a,values)=>{a.array.set(values);a.needsUpdate=true};
  update(g.attributes.position,new Float64Array(memory,verts,n*2));
  update(g.attributes.uv,new Float64Array(memory,uvs,n*2));
  update(g.attributes.shade,new Uint8Array(memory,colors,n*4));
  update(g.index,new Uint32Array(memory,indices,ni));
  sheet.userData.leaf=leaf;
  this.add(9,sheet);
 }
 draw(renderer,feed,ch){
  if(this.mask&&feed){
   const [opacity,mask,phase,ripple]=this.mask;
   const u=this.wash.material.uniforms;
   u.ViewShape.value.set(16/9,ch===3?768/900:1.6,ch===3?1:0);
   u.alpha.value=opacity;u.Motion.value.set(mask,phase,ripple);u.Desk.value=feed;
   renderer.render(this.wash,this.ortho);
  }
  let painted=false;
  for(const cmd of this.ink){
   if(cmd[0]!==9){this.paint(...cmd);painted=true;continue;}
   if(painted){
    this.flatten(renderer);
    this.ctx.clearRect(0,0,1600,900);painted=false;
   }
   const sheet=cmd[1],leaf=sheet.userData.leaf,tex=leaf?texture('Leaf'+leaf):feed;
   if(!tex)continue;
   sheet.material.uniforms.leafTex.value=tex;
   sheet.material.uniforms.feed.value=leaf?0:1;
   renderer.render(sheet,this.ortho);
  }
 }
 flatten(renderer){
  if(!this.flat){
   const tex=new T.CanvasTexture(this.ctx.canvas);
   tex.flipY=false;tex.minFilter=T.LinearFilter;tex.generateMipmaps=false;
   this.flat=new T.Mesh(this.geometry,new T.ShaderMaterial({...unlit,uniforms:uniforms({layer:tex}),vertexShader:quadVS,fragmentShader:
     'varying vec2 UV; uniform sampler2D layer; void main(){gl_FragColor=texture2D(layer,UV);}'}));
   this.flat.frustumCulled=false;
  }
  this.flat.material.uniforms.layer.value.needsUpdate=true;
  renderer.render(this.flat,this.ortho);
 }
 paint(type,s,x,y,w,h,c,alpha,a,b){
  if(alpha<=.001)return;
  const ctx=this.ctx;
  ctx.save();
  ctx.globalAlpha=Math.min(1,alpha);ctx.strokeStyle=ctx.fillStyle=colour(c);
  function text(value,x0,y0,size,fill,bold,align=1,max=1600){
   ctx.font=(bold?'600 ':'400 ')+size+'px "Microsoft YaHei","PingFang SC","Noto Sans SC",sans-serif';
   ctx.fillStyle=colour(fill);ctx.textAlign=['left','center','right'][align]||'center';
   ctx.fillText(value,x0,y0,max);
  }
  switch(type){
  case 1:{
   const r=Math.min(36,Math.max(6,w)),fg=h?0x16293b:solid;
   ctx.shadowColor='#10142fbb';ctx.shadowBlur=9;ctx.shadowOffsetY=2;
   ctx.beginPath();ctx.arc(x,y,r,0,2*Math.PI);ctx.fillStyle=h?colour(solid):'#17243780';ctx.fill();
   ctx.strokeStyle=colour(solid);ctx.lineWidth=1.8;ctx.stroke();ctx.shadowColor='transparent';
   if(s==='_'){
    ctx.beginPath();ctx.moveTo(x-r*.5,y);ctx.lineTo(x-r*.5,y+r*.26);ctx.lineTo(x+r*.5,y+r*.26);ctx.lineTo(x+r*.5,y);ctx.strokeStyle=colour(fg);ctx.stroke();
   }else text(s==='>'?'›':s,x,y,r*(s==='>'?1.84:1.18),fg,true);
   break;
  }
  case 2:
   ctx.shadowColor='#111829';ctx.shadowBlur=6;ctx.shadowOffsetY=2;
   ctx.strokeStyle='#171e2d70';ctx.lineWidth=3;ctx.textAlign='center';
   ctx.font='500 '+w+'px "Microsoft YaHei","PingFang SC",sans-serif';
   ctx.strokeText(s,x,y+w*.55,h);text(s,x,y+w*.55,w,0xfff7df,false,1,h);break;
  case 3:ctx.beginPath();ctx.moveTo(x,y);ctx.lineTo(w,h);ctx.lineWidth=a;ctx.stroke();break;
  case 4:ctx.beginPath();ctx.ellipse(x,y,Math.abs(w),Math.abs(h),0,0,Math.PI*2);ctx.fill();break;
  case 5:{
   ctx.translate(x,y);ctx.scale(w,h);
   const g=ctx.createRadialGradient(0,0,0,0,0,1);
   const hex=colour(c);for(const [v,t] of [[0,'ff'],[.37,'dc'],[.63,'7a'],[.84,'1d'],[1,'00']])g.addColorStop(v,hex+t);
   ctx.fillStyle=g;ctx.fillRect(-1,-1,2,2);break;
  }
  case 6:text(s,x,y+w*.54,w,c,a,h);break;
  case 7:
   if(a>0&&ctx.roundRect){ctx.beginPath();ctx.roundRect(x,y,w,h,a);ctx.fill();}
   else ctx.fillRect(x,y,w,h);break;
  case 8:{
   ctx.translate(x,y);ctx.scale(w*(x<800?-1:1),w);const flap=Math.sin(h*5);
   const tri=(hue,...ps)=>{ctx.fillStyle=colour(hue);ctx.beginPath();for(let i=0;i<ps.length;i+=2)ctx.lineTo(ps[i],ps[i+1]);ctx.fill()};
   tri(a,-5,9,-50,-18+flap*14,4,-2);tri(c,-15,3,23,-4,16,-18,34,-16,18,7);
   tri(c,-12,6,-37,-32-flap*12,5,-1);tri(a,15,3,-6,12,-16,-1);break;
  }
  case 10:ctx.beginPath();for(let j=0;j<s.length;j+=2)ctx.lineTo(s[j],s[j+1]);ctx.closePath();ctx.fill();break;
  }
  ctx.restore();
 }
}
