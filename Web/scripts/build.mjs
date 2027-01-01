import {build} from 'esbuild';
import {existsSync,statSync,readFileSync,writeFileSync,mkdirSync,readdirSync,renameSync,unlinkSync} from 'node:fs';
import {execFileSync} from 'node:child_process';
import {createHash} from 'node:crypto';
import {resolve,extname,basename} from 'node:path';
import {fileURLToPath} from 'node:url';
import {translate} from './shaders.mjs';
process.chdir(fileURLToPath(new URL('..',import.meta.url)));
const cached=process.argv.includes('--cached'),dev=process.argv.includes('--dev');
const src=resolve('../ArtSource/NightShift');
const out=resolve(dev?'out':'dist');
mkdirSync(out+'/a',{recursive:true});
mkdirSync('.cache',{recursive:true});
const run=(cmd,args)=>execFileSync(cmd,args,{stdio:'inherit'});
if(!cached) {
 run(process.execPath,['scripts/wasm.mjs']);
 run(process.execPath,['scripts/media.mjs']);
 run(process.env.BLENDER||'blender',['-b','-t','6','--factory-startup','--disable-autoexec','--python-exit-code','5','--python',resolve('scripts/cast.py'),'--',src,resolve('.cache/cast')]);
}
const hash=bytes=>createHash('sha256').update(bytes).digest('hex');
const files={};
const written={};
function put(name,data){
 const file='a/'+basename(name,extname(name))+'.'+hash(data).slice(0,14)+extname(name);
 written[file]=hash(data);
 if(!existsSync(out+'/'+file)||hash(readFileSync(out+'/'+file))!==written[file])writeFileSync(out+'/'+file,data);
 return './'+file;
}
function emit(path,as=basename(path)){
 if(!existsSync(path)&&dev)return;
 const bytes=readFileSync(path);
 if(bytes.length<145||bytes.toString('ascii',0,16)==='version https://')throw new Error('Run git lfs pull for '+path);
 files[as]=put(as,bytes);
}
emit('.cache/office.wasm');
emit('baked/office.bin','building.bin');
emit('baked/arrival.bin');
for(let ch=1;ch<=6;ch++)emit('baked/chapter'+ch+'.jpg');
for(const tex of ['Tandem','NoSignal','Departures'])emit(src+'/Press/T_'+tex+'.png',tex+'.png');
if(!dev)for(const name of ['Yao','Rin','Man','ManVeil','YuVeil','YanVeil','AprilRin','wings','Apricot','Lagoon','steps','coast','hands','grip','OfficeArms','RinSurface','welcome']){
 if(!existsSync('.cache/cast/'+name+'.bin'))throw Error('Missing cast '+name);
}
for(const dir of ['.cache/media','.cache/cast']){
 if(existsSync(dir))for(const p of readdirSync(dir).sort())if(/\.(mp3|webp|bin)$/.test(p))emit(dir+'/'+p);
}
for (const name of ['OfficeInk','Folio','Fetch'])emit(src+'/'+(name==='OfficeInk'?'Press':'LateCoin')+'/T_'+name+'.png',name+'.png');
const gl=translate(src);
writeFileSync('.cache/glsl.json',JSON.stringify(gl));
const result=await build({entryPoints:['game/index.js'],bundle:true,write:false,format:'esm',target:'es2022',charset:'utf8',minify:!dev,
  define:{__DEV__:String(dev),__GAME_FILES__:JSON.stringify(files),__PAINT__:JSON.stringify(gl)},legalComments:'external',outfile:'game.js'});
const js=put('game.js',result.outputFiles.find(f=>f.path.endsWith('game.js')).contents);
const css=put('game.css',readFileSync('game/game.css'));
const html=readFileSync('game/index.html','utf8').replaceAll('%MAIN%',js).replaceAll('%STYLE%',css).replaceAll('%WASM%',files['office.wasm']);
const version=hash(html).slice(0,12);
const licenses=readFileSync('node_modules/three/LICENSE','utf8')+'\n'+(result.outputFiles.find(f=>f.path.endsWith('.LEGAL.txt'))?.text||'');
writeFileSync(out+'/licenses.txt',licenses);
writeFileSync(out+'/.nojekyll','');
writeFileSync(out+'/index.new',html);
renameSync(out+'/index.new',out+'/index.html');
writeFileSync(out+'/version.json',JSON.stringify({version,files:{...written,'index.html':hash(html),'licenses.txt':hash(licenses)}})+'\n');
// Restrict cleanup to obsolete fingerprinted assets created by this builder.
for(const file of readdirSync(out+'/a')){
 if(/^[\w-]+\.[a-f0-9]{14}\.(?:js|css|bin|mp3|webp|png|jpg|wasm)$/.test(file)&&!written['a/'+file])unlinkSync(out+'/a/'+file);
}
console.log('Intern 007',version,dev?'development':'production',Object.keys(written).length,'files',
 (Object.keys(written).reduce((n,p)=>n+statSync(out+'/'+p).size,0)/1048576).toFixed(2),'MiB');
