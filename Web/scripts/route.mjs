// Plan an input trace with the actual WebAssembly module from the build.
// This isolated planner omits the WebGL world. Replaying in a browser checks
// the full scene, including the furniture in chapter 1 and all real hit tests.
import {readFileSync,writeFileSync,mkdirSync} from 'node:fs';
import {Run,paths} from './traverse.mjs';
import {fileURLToPath,pathToFileURL} from 'node:url';
import assert from 'node:assert/strict';
const root=fileURLToPath(new URL('..',import.meta.url));
export function itinerary(inputs=[1,2,3,4,5,6],retries=process.argv.includes('--retry')){
 const dir=root+(process.env.BUILD_DIR||'dist')+'/';
 const manifest=JSON.parse(readFileSync(dir+'version.json'));
 const module=Object.keys(manifest.files).find(p=>p.endsWith('.wasm'));
 const mod=new WebAssembly.Module(readFileSync(dir+module));
 const noop=new Proxy({},{get:()=>()=>0});
 const m=new WebAssembly.Instance(mod,{desk:noop,wasi_snapshot_preview1:noop}).exports;
 m._initialize();
 const events={};
 for(const n of inputs){
  assert(paths[n],'Unknown route '+n);
  const test=paths[n](new Run(m,n,{trace:!!process.env.TRACE,retries}));
  assert.equal(test.next,n+1);
  const expected=retries?({2:2,6:1}[n]||0):0;
  assert.equal(test.s[5],expected,'Unexpected reset in chapter '+n);
  console.log('ch',n,Math.round(test.time/60)+'s','result',test.next,'events',test.records.length);
  events[n]=test.records;
 }
 return events;
}
if(process.argv[1]&&pathToFileURL(process.argv[1]).href===import.meta.url){
 const which=process.argv.slice(2).filter(a=>!a.startsWith('--')).map(Number);
 const events=itinerary(which.length?which:undefined);
 mkdirSync(root+'test-output',{recursive:true});
 for(const [n,trace] of Object.entries(events))writeFileSync(root+'test-output/events-'+n+'.json',JSON.stringify(trace));
}
