import {readFileSync} from 'node:fs';
import {performance} from 'node:perf_hooks';
const bytes=readFileSync(new URL('../.cache/office.wasm',import.meta.url));
const module=new WebAssembly.Module(bytes);
let categories,actors,angles,delivered,groups,verts;
function ptr(a){const b=new Uint8Array(m.memory.buffer);return a?new TextDecoder().decode(b.subarray(a,b.indexOf(0,a))):''}
const d={
 node(id,p,name,k,stock,x,y,z,c,g){const key=ptr(k);categories[key]=(categories[key]||0)+1;if(key==='actor')actors.add(ptr(stock));groups[id]=ptr(name);},
 mesh(id,a,n,i,nI){verts+=n;delivered.push([n,groups[id]||'#'+id])},
 lens(i,...p){angles[i]=p.map(x=>Math.round(x))},
 sweep(){return 0}
};
const m=new WebAssembly.Instance(module,{desk:new Proxy(d,{get:(t,n)=>t[n]||(()=>0)}),wasi_snapshot_preview1:{fd_write:()=>0,fd_close:()=>0,fd_seek:()=>0}}).exports;
m._initialize();
for(let i=0;i<=6;i++){
 try{
 categories={};actors=new Set();angles={};delivered=[];groups={};verts=0;
 const now=performance.now();m.start(i,0,0);let frames=0;
 const built=performance.now();
 for(let j=0;j<90;j++){m.advance(1/60);const addr=m.draw(1/60);frames++}
 const elapsed=performance.now()-built;
 const v=new Float64Array(m.memory.buffer,m.state(),105);
 console.log('Chapter',i,categories,'actors',[...actors].join(','),'verts',verts,'top',delivered.sort((a,b)=>b[0]-a[0]).slice(0,3).flat().join(','));
 console.log('Load',Math.round(built-now),'ms, step',(elapsed/frames).toFixed(2),'ms, mem',Math.round(m.memory.buffer.byteLength/1048576),'MB','lenses',Object.keys(angles).map(x=>angles[x].join(',')).join(' | '),'at',Array.from(v.slice(6,9)).join(','),'state',m.save());
 }catch(e){console.log(i,e);process.exitCode=1;}
}
