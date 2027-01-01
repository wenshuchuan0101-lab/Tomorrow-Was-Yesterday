// Convert a temporary UE commandlet dump into just the visible geometry,
// paint swatches and named gameplay groups. Discard asset paths and editor metadata.
import {readFileSync,mkdirSync,writeFileSync,existsSync} from 'node:fs';
import {gzipSync,gunzipSync} from 'node:zlib';
import {resolve,dirname} from 'node:path';
import {fileURLToPath} from 'node:url';
const where=resolve(process.argv[2]),dest=fileURLToPath(new URL('../baked/',import.meta.url));
mkdirSync(dest,{recursive:true});
const {actors,dyes}=JSON.parse(readFileSync(where,'utf8'));
const palette={
 M_Chair_CarbonBlack:0x293144,M_Chair_BlackPoly:0x413d46,M_Chair_SatinNickel:0x827584,
 M_Chair_CorkGreyCloth:0x999397,M_Chair_DarkWelt:0x6a6875,M_Chair_WarmFrame:0xdacfc3,
 M_Chair_LinenBack:0xaba6a4,M_Chair_TireBlack:0x2b2838,M_Chair_HubGrey:0x685e6b,
 M_OfficeDoorSatinSteel:0x896953,M_DeskReadyGlass:0xd7ab68,M_DeskWatchGlass:0xee472c,
 M_PocketInk:0x2d304a,M_PocketIvory:0xe7e0cf,M_PocketGraphite:0x494452,M_PocketPearl:0xf9e8cb,
 M_PocketGlass:0x292137,M_PocketHub:0x857774,M_PocketRubber:0x313347,M_PocketIce:0xd0f5f8,M_PocketIris:0x558dff
};
function paint(m,key,mesh){
 if(palette[m])return palette[m];
 if(mesh.startsWith('computer_monitor'))return 0xe5d6b2;
 if(mesh.startsWith('computer_keyboard'))return 0xc7c3b8;
 if(mesh.startsWith('computer_mouse'))return 0xe3d6c7;
 if(mesh.includes('plant'))return 0x578369;
 if(mesh.includes('sofa'))return 0x955c4d;
 const col=dyes[m]?.Tint||dyes[m]?.Color||Object.values(dyes[m]||{})[0];
 if(!col)return 0xbba789;
 return col.slice(0,3).reduce((n,c)=>n*256+Math.round(255*Math.min(1,Math.pow(Math.max(c,0),1/2.2))),0);
}
function keyOf(label,name,mesh){
 if(label.startsWith('公章 · '))return 'press';
 if(label.startsWith('当前文件'))return 'paper';
 if(label.startsWith('实际印记'))return 'ink';
 if(label.startsWith('签收框'))return 'ready';
 if(name==='M_DeskWatchGlass')return 'red';
 if(label.startsWith('Staff ID Badge'))return 'badge';
 if(mesh.startsWith('SM_Pocket'))return 'bot';
 if(label.startsWith('Meeting Room Hinged Door'))return 'door';
 if(name.startsWith('MI_PC_'))return 'pc';
 if(name.includes('CeilingDiffuser'))return 'glow';
 if(name.includes('Glass'))return 'glass';
 if(label.startsWith('Floor '))return 'floor';
 if(label.includes('Ceiling'))return 'roof';
 if(label.startsWith('Tile joints'))return 'joint';
 if(label.includes('Window')||label.includes('Blind'))return 'sill';
 return '';
}
const bodies=[],raw=[],geos={};
let len=0;
for(const {key,tags,parts} of actors){
 if(key.startsWith('档案袋 ·')||key.includes('主管办公室门口 · 姐姐的文件')||key.includes('Team Lead ')||tags.includes('DualRobot'))continue;
 for(const [mesh,xform,mats,visible,hide] of parts){
  if(!visible||hide||mesh.startsWith('SM_Lead'))continue;
  if(Math.abs(xform[0])>870||Math.abs(xform[1])>730||xform[2]<-20||xform[2]>385)continue;
  let key2=keyOf(key,mats[0]||'',mesh);
  const [x,y,z]=xform;
  if((key==='Wood piece 01'&&Math.abs(x-612.9)<.2&&y===-138)||
    (mesh==='SM_OfficeDoorLever'&&Math.abs(x-570.6)<.2&&Math.abs(y+138)<4))key2='door';
  if(key==='office chair 3d model_Clone1_Clone4')key2='opposite';
  if(key==='Player Chair')key2='visitor';
  if(mesh==='Cube'&&[[649,-257,56.2],[633,-290.1,68],[628.9,-292.4,70.2]].some(a=>Math.hypot(a[0]-x,a[1]-y,a[2]-z)<.5))continue;
  if(mesh==='Plane'&&key2!=='pc'||key2==='ink'||mats[0]==='WorldGridMaterial')continue;
  if(!['Cube','Plane','Cylinder','Sphere'].includes(mesh)&&!geos[mesh]){
    const path=resolve(dirname(where),mesh+'.geo');
    if(!existsSync(path))throw new Error(mesh+' needs its UE export');
    const bytes=gunzipSync(readFileSync(path));geos[mesh]=[len,bytes.length];len+=bytes.length;raw.push(bytes);
  }
  bodies.push([mesh,xform,mats.map(m=>paint(m,key,mesh)),key2]);
 }
}
let json=Buffer.from(JSON.stringify({geos,bodies}),'utf8');
let header=Buffer.alloc(4);header.writeUInt32LE(json.length);
const bytes=gzipSync(Buffer.concat([header,json,...raw]),{level:9});
writeFileSync(resolve(dest,'office.bin'),bytes);
console.log('Office:',bodies.length,bytes.length);
for(const id of ['bot','paper','pc','door','badge','roof','sill','press','floor']){
 const a=bodies.filter(v=>v[3]===id);
 console.log(id,a.length,a.slice(0,1));
}
