// The material equations are the native project's artist-authored custom HLSL nodes.
// Translate just the numeric and sampling conventions needed by these nodes to ES 3.
import {readFileSync} from 'node:fs';
import {join} from 'node:path';
export function translate(root) {
 const out={};
 for (const key of ['DayShift','NoSignal','Theatre','SixCast','WetEdge','Daybreak','Daylight','Folio','Silk','April']){
   const file=join(root,['Daylight','Folio','Silk','April'].includes(key)?'LateCoin':'Atelier',key+'.hlsl');
   let src=readFileSync(file,'utf8').replace(/^\uFEFF/,'').replaceAll('\r','').replace(/\/\/[^\n]*/g,'')
     .replace(/\[unroll\]/g,'')
     .replace(/\bfloat([234])\b/g,'vec$1')
     .replace(/\bTexture2DSample(Level)?\((\w+),\w+Sampler,/g,(_,level,map)=>(level?'textureLod':'texture')+'('+map+',')
     .replace(/textureLod\(Negative,([^,]+),0\.?\)\.r/g,'(textureLod(Negative,$1,0.).r*shadowFar)')
     .replace(/\b(lerp|frac|fmod|atan2|saturate|pow)\b/g,n=>({lerp:'mix',frac:'fract',fmod:'mod',atan2:'atan',saturate:'sat',pow:'powSafe'})[n])
     .replace(/\b(active|sample|input|output|centroid|common|partition|filter|flat|noise|packed|resource|patch|smooth|layout|attribute|varying|half|interface|precision|fixed|discard|coherent|cast|external|subroutine|long|short|unsigned|union|template)\b/g,'v_$1')
     .replace(/\bmin\(1\.,depthOfLight/g,'min(vec3(1.),depthOfLight')
     .replace(/max\((\.0+1),\s*(vec3\(Pigment\)|dye)\)/g,'max($2,$1)')
     .replace(/for\s*\(\s*int\b[^)]+\)|(?<![\w.])\d+(?![\w.])/g,x=>x.startsWith('for')?x:x+'.0')
     .replace(/\bvec[234]\(([ijxy]\d?),([ijxy]\d?)\)/g,'vec2(float($1),float($2))');
   src=src.replace(/max\((\.0(?:001)?),(rgb|rimBox|rackBox)\)/g,'max($2,$1)').replace(/mix\(1\.,(?=vec3|spillTint)/g,'mix(vec3(1.),');
   if(key==='NoSignal')src=src.replace('max(.0001,','max(vec3(.0001),');
   if(key==='WetEdge')src=src.replace('texture(Desk,sat(samplePos))','texture(Desk,vec2(sat(samplePos.x),1.-sat(samplePos.y)))');
   if(key==='Daybreak'){
    const [func,paint]=src.split('Morning m;');
    out.ocean=func.replace(/struct Morning\s*\{/,'').replace(/\};\s*$/,'').replace(/\bedge\(/g,'seaEdge(');
    src=paint.replace(/m\.edge\(/g,'seaEdge(').replace(/\bm\./g,'').replace(/\bLookWS\b/g,'Sight').replace(/\bSunward\b/g,'Sol')
     .replace(/\bPointCM\b/g,'Location').replace(/\bStand\b/g,'StageSpace').replace(/\bEyeCM\b/g,'B')
     .replace(/\bFilament\b/g,'PA').replace(/\bTintInk\b/g,'Pigment');
   }
   out[key]=src.trim().replace(/\n[ \t]*/g,'\n');
 }
 return out;
}
