import {existsSync, readdirSync, mkdirSync, statSync} from 'node:fs';
import {execFileSync} from 'node:child_process';
import {resolve,basename} from 'node:path';
import {fileURLToPath} from 'node:url';
process.chdir(fileURLToPath(new URL('..',import.meta.url)));
const root=resolve('../ArtSource/NightShift'), out=resolve('.cache/media');
mkdirSync(out,{recursive:true});
function convert(sub,src,dst,opts) {
 const input=resolve(root,sub,src),output=resolve(out,dst);
 if(existsSync(output)&&statSync(input).mtimeMs<statSync(output).mtimeMs&&statSync(output).size>0)return;
 console.log(src);
 execFileSync(process.env.FFMPEG||'ffmpeg',['-nostdin','-v','error','-threads','4','-i',input,...opts,'-y',output],{stdio:'inherit'});
}
for(const dir of ['Sound','LateCoin']){
 for(const s of readdirSync(resolve(root,dir)).filter(s=>s.startsWith('SW_')&&s.endsWith('.wav'))){
  const key=basename(s,'.wav').slice(3);
  convert(dir,s,key+'.mp3',['-c:a','libmp3lame','-b:a',key==='Feather'?'160k':'112k','-write_xing','1','-map_metadata','-1']);
 }
}
for(const key of ['Vista','Leaf1','Leaf2','Leaf3','Leaf4','Leaf5','Leaf6','DeskForm00','DeskForm01','DeskForm02','DeskForm03','DeskForm04','DeskForm05','DeskForm06']){
 const dir=key==='Vista'?'LateCoin':key.startsWith('Leaf')?'Six':'Press';
 convert(dir,'T_'+key+'.png',key+'.webp',['-c:v','libwebp','-quality',key==='Vista'?'92':'94','-compression_level','5']);
}
