// Deterministic input driver for the browser and the release WASM.
// Only key, pointer and clock events. Never write the player position or flags.
const keyCode=k=>k==='^'?16:k.charCodeAt(0);
const brief=a=>Array.from(a,v=>+v.toFixed(2)).join(',');
export class Run {
 constructor(m,ch,{trace=false,retries=false}={}){
  this.m=m;this.ch=ch;
  this.input='';this.time=0;this.next=-1;
  this.records=[];this.trace=trace;this.retries=retries;
  m.start(ch,0,0);m.draw(0);
  this.action=(type,...parameters)=>this.records.push([this.time,type,...parameters]);
 }
 get s(){return new Float64Array(this.m.memory.buffer,this.m.state(),2048)}
 summary(){
  const s=this.s,ch=this.ch;
  const extras=ch===1?'jobs '+s[28]+' ink '+brief(s.slice(25,28))+' found '+s[29]:
    ch===2?'route '+brief(s.slice(53,65))+(s[16]?' rail '+s[51].toFixed(2):''):
    'carry '+s[33]+' angle '+brief(s.slice(34,40))+' mark '+brief(s.slice(53,65))+' aim '+brief(s.slice(93,96));
  return this.time+'  @'+brief(s.slice(6,9))+' #'+s[3]+' step '+s[2]+', fails '+s[5]+', exit '+s[21]+', leaf '+s[18]+' '+extras;
 }
 tag(name){
  if(this.trace)console.log(name,this.summary());
  this.action('check',name);
  return this;
 }
 assert(ok,msg){if(!ok)throw Error(msg+' '+this.summary())}
 keys(keys=''){
  if(this.input===keys)return this;
  const held=this.input;
  for(const c of held)if(!keys.includes(c))this.m.key(keyCode(c),0);
  for(const c of keys)if(!held.includes(c))this.m.key(keyCode(c),1);
  this.action('keys',keys);this.input=keys;return this;
 }
 frames(n,keys=this.input){
  this.keys(keys);
  for(let f=0;f<n&&this.next<0;f++){
   this.next=this.m.advance(1/60);this.time++;
   if(this.next<0)this.m.draw(1/60);
  }
  return this;
 }
 until(test,limit,keys=this.input){
  this.keys(keys);
  let n=0;
  while(this.next<0&&!test(this.s)&&n++<limit)this.frames(1);
  this.assert(this.next>=0||test(this.s),'Timeout '+keys);
  return this;
 }
 go(keys,hold,rest=0,tag=''){
  this.frames(Math.round(hold*.06),keys).frames(Math.round(rest*.06),'');
  if(tag)this.tag(tag);
  return this;
 }
 idle(t,tag=''){return this.go('',t,0,tag)}
 tap(keys='E',rest=100,tag=''){return this.go(keys,70,rest,tag)}
 point(x,y,kind){
  this.action('pointer',x,y,kind);this.m.point(x,y,kind);this.m.draw(0);
  return this;
 }
 click(x,y,tag){
  this.point(x,y,2).frames(8).point(x,y,1).frames(8).point(x,y,0).frames(33);
  if(tag)this.tag(tag);return this;
 }
 walk(x,y,stop=16,limit=650,slow=false,jump=false){
  const start=this.time;
  let i=0;
  while(i++<limit){
   const s=this.s,dx=x-s[6],dy=y-s[7];
   if(Math.hypot(dx,dy)<stop)break;
   const sx=Math.abs(dx)>Math.min(stop*.63,Math.max(9,Math.abs(dy)*.40));
   const sy=Math.abs(dy)>Math.min(stop*.63,Math.max(9,Math.abs(dx)*.40));
   let k=(sx?(dx>0?'W':'S'):'')+(sy?(dy>0?'D':'A'):'');
   if(!k)k=Math.abs(dx)>Math.abs(dy)?(dx>0?'W':'S'):(dy>0?'D':'A');
   this.frames(1,k+(slow?'^':'')+(jump&&this.time-start<34?' ':''));
   if(this.next>=0)break;
  }
  this.keys('').frames(17);
  this.assert(i<limit,'Could not reach '+x+','+y);
  return this;
 }
 drag(x,y,endX,endY,tag){
  this.point(x,y,2).frames(10).point(x,y,1);
  for(let i=1;i<=16;i++)this.point(x+(endX-x)*i/16,y+(endY-y)*i/16,2).frames(2);
  this.point(endX,endY,0).frames(71);
  return this.tag(tag);
 }
 finish(){
  if(this.next<0)this.idle(1500);
  if(this.s[18])this.tap('E',2200);
  if(this.next<0&&this.s[18])this.tap('E',1800);
  this.assert(this.next===this.ch+1,'No request to advance');
  this.action('end',this.next);
  return this;
 }
}
export function robot(p){
 p.idle(2020,'office');
 function roll(x,y,stop=5){
  let n=0;
  while(n++<730){
   const s=p.s,dx=x-s[6],dy=y-s[7];
   if(Math.hypot(dx,dy)<=stop)break;
   const diff=((Math.atan2(dy,dx)*180/Math.PI-s[15]+540)%360)-180;
   const key=Math.abs(diff)<1.14?'W':diff>0?'D':'A';
   p.frames(1,key+(s[25]<.53&&s[27]<0?'J':''));
  }
  p.keys('');p.assert(n<730,'Blocked at '+x+','+y);
 }
 roll(731,285);p.tag('paper-tent');
 for(const [i,[x,y]] of [[569,223],[416,362],[194,171],[-97,234]].entries()){
  roll(x,284,7);
  roll(x,y,36);
  p.tap('E',1020,'find-'+i);
  if(i<3){
   p.assert(p.s[2]===i+1,'Missing memento');
   roll(x,284,8);
  }
 }
 p.idle(2100,'journal');
 return p.finish();
}
export function chase(p){
 p.until(s=>s[53]===1,790,'W').keys('').tag('climb').until(s=>s[53]===2,500,'').idle(960,'wake');
 if(p.retries){
  p.go('A',2980,1500,'fall');
  p.assert(p.s[5]===1&&p.s[3]===1&&p.s[53]===2,'Resume on desktop after fall');
  p.tap('R',880,'retry');
  p.assert(p.s[5]===2&&p.s[3]===1,'Manual checkpoint');
 }
 p.go('W',1552,330,'desk').go('D',2855,455,'stand').go('D ',1840,410,'keys')
 .go('D ',1220,340,'pair').go('D ',1350,370,'copy').go('D ',722,760,'paste')
 .go('D',2230,440,'base').go('W',1100,285,'toes').go('W ',647,830,'delete')
 .go('S',946,325,'ledge').frames(26,'D').frames(47,'D ').frames(77,'D').idle(250,'dash')
 .go(' ',136,2890,'glass');
 p.assert(p.s[58]===2,'Monitor entry');
 p.click(1082,252,'read1').click(1346,195,'closed').click(1245,422,'read2')
 .click(1346,195).click(1043,538,'read3').click(1345,256).click(1347,632,'outside');
 p.assert(p.s[60]===7,'Read three documents');
 p.tap('E',1900,'mouse').go('W',645,260).go('W ',1095,320,'cord').go('W ',700,550,'rest')
 .go('A',3135,650,'pencil').go(' ',442,1070,'saucer').go('A',1015,240,'steam').idle(1880,'leaf')
 .go('AW ',1030,355,'next').go('A ',936,325,'vine').tap('E',350)
 .go('W',4324,500,'paper').go('A',492,325,'gate').go('W',3100,550,'lift')
 .idle(1705).go('W',898,428,'top').go('D',1648,970,'boat').idle(3500,'canal')
 .idle(5050).go('D',2380,170,'gold').idle(4460,'pages');
 p.assert(p.s[64]>0&&p.s[18]===2,'Collect the coin');
 return p.finish();
}
export function paper(p){
 p.idle(1130,'draft').drag(149,733,295,544,'stroke-1')
  .walk(1018,7).tap('E',240,'lock1')
  .drag(363,429,565,253,'stroke-2').walk(1000,1040).tap('E',400,'lock2')
  .drag(295,544,149,733,'erase').idle(430,'spring')
  .walk(2040,1010).tap('E',300).tap('E',580,'lock3')
  .drag(267,414,84,230,'stroke-3')
  .walk(2422,630).walk(2680,372,18,110,false,true).tag('jump')
  .walk(2950,117).tap('E',350,'lock4')
  .drag(313,358,351,133,'stroke-4')
  .walk(3821,111).tap('E',4400,'paper-journal');
 return p.finish();
}
export function survey(p){
 const jump=(x,y)=>p.walk(x,y,16,180,false,true);
 p.idle(6500,'words').walk(270,0).walk(270,-740).idle(720,'alignment1').tap('E',220)
  .walk(270,0).walk(428,0).tap('E',1320,'socket1');
 jump(637,0);jump(881,0);
 p.walk(1450,0).walk(1500,289).tag('cliff2');
 jump(1491,600);
 p.walk(1505,989).idle(680,'alignment2').tap('E',170).walk(1491,513);
 jump(1490,159);
 p.walk(1806,0).tap('E',1450,'socket2').walk(2198,0);
 jump(2198,-268);p.walk(2198,-610).walk(2660,-610).walk(2660,-920);
 jump(2660,-1250);p.walk(2815,-1310);
 jump(3090,-1500);p.walk(3130,-1540).idle(780,'alignment3').tap('E',200).walk(2968,-1466);
 jump(2725,-1250);p.walk(2660,-1110);jump(2660,-791);
 p.walk(2982,-610).tap('E',1450,'socket3');
 jump(3183,-610);jump(3390,-610);jump(3593,-610);
 p.walk(4440,-610).tap('E',3200,'words-journal');
 return p.finish();
}
export function weights(p){
 const jump=(x,y)=>p.walk(x,y,12,140,false,true);
 p.idle(3480,'castle').walk(277,62).tap('E',210,'folio1')
  .walk(327,1102).tap('E',1950,'weigh1')
  .walk(643,-1048).walk(718,-1012);
 jump(1013,-1012);p.walk(1193,-1012).tap('E',910,'folio2')
  .walk(672,-1012).walk(327,1102).tap('E',2070,'weigh2')
  .walk(705,810).walk(1535,810).tag('bridge');jump(1840,810);p.walk(1955,810).tap('E',2600,'folio3');
 jump(680,1067);
 p.walk(327,1068).tap('E',1930,'weigh3').walk(394,1287);
 p.go('D ',491).until(s=>s[21]===1,120,'D');
 p.idle(7830,'gate').tap('E',1400,'letter');
 p.assert(p.s[18]===6,'Birthday page requires user action');
 return p.finish();
}
export function birds(p){
 const clear=(id)=>p.until(s=>s[83+id]>.7,650,'').until(s=>s[83+id]<.09,570,'');
 const hop=(x,y)=>p.walk(x,y,21,120,false,true);
 p.idle(4620,'night');
 if(p.retries){
  p.idle(1380).go('W',2050,860,'caught');
  p.assert(p.s[5]===1&&p.s[3]===0,'Failed detection recall');
 }
 clear(0);
 p.walk(1038,0).tag('first').walk(1045,-286);
 clear(1);
 hop(1325,-309);p.walk(1690,-305).tag('land1');clear(1);hop(2006,-309);
 p.tag('second');
 clear(1);
 p.walk(2817,-282).tag('corridor').walk(2932,0);
 clear(3);
 p.walk(3830,0).idle(690,'door').go('W',1380,5740,'reveal');
 clear(4);
 p.walk(4515,71).tap('E',250,'thread1').walk(4530,-564);
 clear(4);
 hop(4840,-580);p.tap('E',420,'thread2');
 p.walk(4510,-580);
 clear(4);
 p.walk(4510,27);clear(4);p.walk(4510,560);clear(4);p.walk(4956,556);
 clear(4);
 hop(5296,560);p.tap('E',1520,'thread3');
 p.walk(5100,0).tap('E',4900,'hands');
 p.assert(p.s[21]===3,'Release sister');
 p.go('W',10200,100,'window');
 return p.finish();
}
export const paths=[null,robot,chase,paper,survey,weights,birds];
