// A hosting failure can return a 200 HTML error page or an LFS pointer.
 // Check exact bytes before publishing and again against the live origin.
import {createHash} from 'node:crypto';
import {readFileSync,readdirSync,statSync} from 'node:fs';
import {fileURLToPath} from 'node:url';
import {resolve} from 'node:path';
import assert from 'node:assert/strict';
const root=fileURLToPath(new URL('../dist/',import.meta.url));
const publicSite=process.argv.includes('--live');
const site=new URL(process.env.GAME||'https://wenshuchuan0101-lab.github.io/Tomorrow-Was-Yesterday/');
const read=path=>readFileSync(resolve(root,path));
const manifest=JSON.parse(read('version.json'));
const files=Object.keys(manifest.files);
assert(files.includes('index.html')&&files.includes('licenses.txt'));
assert(files.length>50);
assert(statSync(resolve(root,'.nojekyll')).size===0);
assert.deepEqual(readdirSync(root).sort(),['.nojekyll','a','index.html','licenses.txt','version.json']);
assert.deepEqual(readdirSync(resolve(root,'a')).sort(),files.filter(p=>p.startsWith('a/')).map(p=>p.slice(2)).sort());
const hash=bytes=>createHash('sha256').update(bytes).digest('hex');
let total=0;
const index=read('index.html').toString();
assert.equal(hash(index).slice(0,12),manifest.version);
const jsPath=files.filter(f=>f.endsWith('.js'));
assert.equal(jsPath.length,1);
const js=read(jsPath[0]).toString();
assert(!js.includes('window.stage=')&&!js.includes('window.game=')&&!js.includes('127.0.0.1:'));
assert(index.includes('实习生007'));
for(const name of ['game','office','arrival','building','RinSurface','steps','OfficeInk','Tandem','Folio','NoSignal','grip','wings','Leaf6']){
 assert(files.some(p=>p.startsWith('a/'+name+'.')),'Missing resource '+name);
}
let wasm;
for(const file of files){
 const data=read(file);
 assert.equal(hash(data),manifest.files[file],'Mismatch '+file);
 total+=data.length;
 if(file.startsWith('a/')){
  assert(file.includes('.'+hash(data).slice(0,14)+'.'));
  assert(index.includes(file)||js.includes(file),'No reference to '+file);
  assert(!data.toString('latin1',0,16).startsWith('version https://'));
 }
 if(file.endsWith('.wasm'))wasm=new WebAssembly.Module(data);
}
const stub=new Proxy({}, {get:()=>()=>0});
const m=new WebAssembly.Instance(wasm,{desk:stub,wasi_snapshot_preview1:stub}).exports;
m._initialize();
for(const c of [0,8,1,2,3,4,5,6,7,0]){
 m.start(c,0,0);
 for(let f=0;f<72;f++){m.advance(1/60);m.draw(1/60)}
 if(c>0&&c<7){
  const n=m.save(),state=Array.from(new Float64Array(m.memory.buffer,m.data(),n));
  assert.equal(n,157,'If the save layout changes, update the reader and migration test.');
  assert(state.every(Number.isFinite),'Invalid state '+c);
  m.start(c,1,0);m.draw(0);
  assert.equal(m.save(),n);
 }
}
console.log('Verified',manifest.version,files.length,'checksums',total,'bytes, opening, six chapters, save layout, ending');
if(publicSite){
 const list=['version.json',...files];
 const pass=Date.now();
 async function worker(){
  while(list.length){
   const file=list.shift();
   const url=new URL(file,site);
   if(!file.startsWith('a/'))url.searchParams.set('audit',pass);
   let message;
   for(let n=1;n<=4;n++){
    try{
     const r=await fetch(url,{signal:AbortSignal.timeout(47000)});
     if(!r.ok)throw Error('HTTP '+r.status);
     if(file.endsWith('.wasm'))assert.match(r.headers.get('content-type'),/application\/wasm/);
     const bytes=Buffer.from(await r.arrayBuffer());
     assert.equal(hash(bytes),hash(read(file)),'Hosted bytes do not match '+file);
     message='';break;
    }catch(err){message=err.message;console.warn('retry',file,message)}
   }
   if(message)throw Error('Failed '+file+' '+message);
  }
 }
 await Promise.all(Array.from({length:4},worker));
 console.log('Verified hosted release',site.toString(),manifest.version);
}
