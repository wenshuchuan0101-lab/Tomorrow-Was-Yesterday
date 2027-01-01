import {readFileSync} from 'node:fs';
const wasm=new WebAssembly.Module(readFileSync('.cache/office.wasm'));
const s=a=>{const bytes=new Uint8Array(m.memory.buffer);return a?new TextDecoder().decode(bytes.subarray(a,bytes.indexOf(0,a))):''};
const seen={};const obs=[{}];
const desk={
 node(id,p,ptr,type,k,x,y,z,c,power){
  obs[id]={name:s(ptr),p,type:s(type),kind:s(k),v:[x,y,z],c:c.toString(16),power};
 },
 lighting(id,ptr,x,y,z,a,n){
  let key=s(ptr);if(!seen[key])seen[key]=[obs[id]?.name||id,...[x,y,z,a].map(v=>+v.toFixed(2))];
 },
 mesh(id,p,n){obs[id].verts=n;let a=new Float32Array(m.memory.buffer,p,n*11);obs[id].fam=Array.from(new Set(Array.from({length:Math.min(100,n)},(_,i)=>a[11*i+8]))).join('|')},
 overlay(t,p){if(p)seen[s(p)]=[t]},
 clip(i,p){seen[obs[i].name+' clip']=s(p)}
};
const m=new WebAssembly.Instance(wasm,{desk:new Proxy(desk,{get:(t,n)=>t[n]||(()=>0)}),wasi_snapshot_preview1:{fd_write:()=>0,fd_close:()=>0,fd_seek:()=>0}}).exports;
m._initialize();m.start(+process.argv[2]||0,0,0);m.advance(.016);const p=m.draw(.016);
for(let i=1;i<obs.length;i++){
 const o=obs[i];
 if(!o.name&&!o.kind||!o.name&&o.p)continue;
 const v=new Float32Array(m.memory.buffer,p+i*64,16);
 console.log(i,o.name||o.kind,Array.from(v.slice(12,15)).map(x=>+x.toFixed(1)).join(','),o.p?'parent '+o.p:'',o.type==='piece'?o.v.map(v=>+v.toFixed(2)).join(','):'',o.fam||'');
}
console.log(JSON.stringify(seen))
