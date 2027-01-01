// Keep the source sequence in the UE project. Only pose samples cross the web boundary.
import {readFileSync,writeFileSync} from 'node:fs';
import {gzipSync} from 'node:zlib';
import {fileURLToPath} from 'node:url';
const seq=JSON.parse(readFileSync(process.argv[2],'utf8'));
if(seq.fps!==30)throw Error('Review arrival sequence timing');
const clip=JSON.parse(readFileSync(new URL('../../ArtSource/NightShift/Atelier/evaluated.json',import.meta.url),'utf8'));
const pick=name=>Object.values(seq.tracks[name])[0];
const poses=name=>clip[name].MovieScene3DTransformTrack[0][3];
const sample=(keys,frame)=>{
 const at=keys.findIndex(k=>k[0]>frame);
 if(at<0)return keys.at(-1)[1];
 if(!at)return keys[0][1];
 const [a,x]=keys[at-1],[b,y]=keys[at];
 let t=(frame-a)/(b-a);
 if(b-a>6)t=t*t*(3-2*t);
 return x+(y-x)*t;
};
const data=Buffer.alloc(823*37*4);
for(let i=0;i<=822;i++){
 const values=[];
 for(const keys of [pick('Opening Seated First Person Camera'),poses('Team Lead Seated Body'),poses('Staff ID Badge'),
   pick('Meeting Room Hinged Door'),pick('Team Lead Chair'),pick('office chair 3d model_Clone1_Clone4')]){
    const [x,y,z,r,p,h]=keys.slice(0,6).map(k=>sample(k,i));
    values.push(x,y,z,p,h,r);
 }
 values.push(sample(pick('Opening Camera Lens')[0],i));
 values.forEach((x,j)=>{if(!Number.isFinite(x))throw Error('Missing movement');data.writeFloatLE(x,4*(i*37+j))});
}
const result=gzipSync(data,{level:9});
writeFileSync(fileURLToPath(new URL('../baked/arrival.bin',import.meta.url)),result);
console.log(823,'arrival poses',result.length,'bytes');
