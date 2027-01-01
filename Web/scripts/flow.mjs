// Run the release through the DOM. Use Playwright for all input; only the
// frame clock is controlled, so the same trace can run on a slow GPU.
// No debug APIs, save injection, chapter skips or state edits.
import {run,base} from './browser.mjs';
import {itinerary} from './route.mjs';
import {touchDriver} from './touch.mjs';
import assert from 'node:assert/strict';
const mobile=process.argv.includes('--touch')||!!process.env.TOUCH;
const start=+(process.argv.slice(2).find(v=>/^\d+$/.test(v))||0);
const retry=process.argv.includes('--retry');
const frames=itinerary();
const width=+(process.env.WIDTH||896);
const label=start?'review':'story';
const usual='train,walk,find-1,paste,read2,leaf,boat,lock1,lock3,alignment1,weigh2,letter,thread2,hands';
const restorePoints=new Set((process.env.RESTORE||(process.argv.includes('--resume')?usual:'')).split(',').filter(Boolean));
const shots=new Set(('fall retry caught office find-1 journal climb wake pair paste dash glass read1 read2 read3 outside cord pencil leaf vine lift boat gold pages draft stroke-2 spring jump paper-journal words alignment2 socket3 words-journal castle weigh2 bridge folio3 gate letter night corridor reveal thread2 hands').split(' '));
console.log('Story playback',base);
await run(async({page,open,snap,ready})=>{
 await page.addInitScript(()=>{
  const raf=requestAnimationFrame.bind(window);
  let game,now=performance.now();
  Object.defineProperty(performance,'now',{value:()=>now});
  window.requestAnimationFrame=fn=>{
   if(fn.name!=='bound tick')return raf(fn);
   game=fn;return 0;
  };
  window.pump=n=>{
   if(!game)throw Error('Game clock not ready');
   while(n>0){
    const ticks=Math.min(6,n);
    now+=ticks*1000/60;
    game(now);
    if(document.body.dataset.err)throw Error(document.querySelector('#loadnote').innerText);
    n-=ticks;
   }
  };
 });
 const pump=n=>page.evaluate(n=>window.pump(n),n);
 const key=k=>page.keyboard.press(k);
 const activate=selector=>page.locator(selector)[mobile?'tap':'click']();
 const back=()=>mobile?activate('#dialog button.close'):key('Escape');
 const waitFor=async ch=>{
  await page.waitForFunction(([slot,ch])=>{
   const item=localStorage.getItem('intern007.web.v1.'+slot);
   return document.body.dataset.err||item&&JSON.parse(item).ch===ch;
  },[label,ch],{timeout:base.startsWith('https:')?120000:6500,polling:160});
  await ready();

 };
 const record=()=>page.evaluate(slot=>JSON.parse(localStorage.getItem('intern007.web.v1.'+slot)),label);
 const photo=async name=>{await snap('story-'+name)};
 const reload=async(ch,name)=>{
  if(mobile)await activate('#tools [data-do=pause]');else await key('Escape');
  await page.locator('#dialog .pause').waitFor();
  const before=await record();
  assert.equal(before.ch,ch);
  await activate('#dialog [data-do=home]');
  await ready();
  await open('?resume='+Date.now());
  if(start)await activate('#home [data-do=select]');
  await activate('[data-do='+(start?'review':'continue')+']:visible');
  await ready();
  const after=await record();
  assert.equal(after.ch,ch);
  assert.deepEqual(after.data.slice(0,3),before.data.slice(0,3));
  console.log('Restored',ch,name,after.data.slice(0,3).map(n=>n.toFixed(1)).join(','));
  await photo('restore-'+name);
 };
 await open(start?'?chapter='+start:'?flow='+Date.now());
 const box=await page.locator('#screen').boundingBox();
 const touch=mobile?await touchDriver(page,box):null;
 const confirm=(x,y)=>touch?touch.tap(x,y):key('e');
 if(!start){
  await pump(90);await photo('cover');
  await activate('[data-do=new]');await waitFor(8);
  await pump(204);await photo('train');await confirm();await pump(90);
  if(restorePoints.has('train')){await reload(8,'train');await pump(90)}
  await confirm();await pump(180);await photo('letter-open');await confirm();await pump(74);
  await waitFor(9);
  await pump(126);await photo('badge');await confirm(1006,340);await pump(820);await photo('walk');
  if(restorePoints.has('walk'))await reload(9,'walk');
  await pump(770);await photo('sit');await confirm(762,749);await pump(144);await photo('robot');
  await confirm(790,395);await pump(95);
 }
 const button=k=>k==='^'?'Shift':k===' '?'Space':k.toLowerCase();
 const held=new Set();
 const keys=touch?.keys|| (async text=>{
  for(const k of held)if(!text.includes(k)){
   await page.keyboard.up(button(k));held.delete(k);
  }
  for(const k of text)if(!held.has(k)){
   await page.keyboard.down(button(k));held.add(k);
  }
 });
 for(let n=start||1;n<=6;n++){
  await waitFor(n);
  console.log('Entered',n);
  if(n===1&&retry){
   await keys('W');await pump(1090);await photo('work-edge');
   await pump(240);await photo('work-last');
   await pump(210);await keys('');await ready();
   const reset=await record();
   assert.equal(reset.ch,1);assert.equal(reset.data.at(-1),0);
   assert.deepEqual(reset.data.slice(0,2),[733,518]);
   await photo('work-reset');
   console.log('Restarted after neglecting the desk');
  }
  if(n>1&&n!==start)await pump(56); // page curl between chapters
  let t=0,last;
  try{
   for(const [at,kind,x,y,down] of frames[n]){
    if(at>t)await pump(at-t);
    t=at;
    if(kind==='keys')await keys(x);
    if(kind==='pointer'){
     if(touch){await touch.point(x,y,down);continue}
     await page.mouse.move(box.x+box.width*x/1600,box.y+box.height*y/900);
     if(down===1)await page.mouse.down();
     else if(!down)await page.mouse.up();
    }
    if(kind==='check'){
     last=x;
     if(restorePoints.has(x)){
      assert.equal(held.size,0);
      await reload(n,x);
     }
     if(shots.has(x)||process.env.SHOTS==='all'){
      await photo(n+'-'+x);
      const s=await record();
      console.log(n,t,x,s.ch,s.data.slice(0,3).map(v=>Math.round(v)).join(','));
     }
    }
   }
   await keys('');
   await waitFor(n+1);
  }catch(e){
   const s=await record();
   console.log('Failed at',n,t,last,'save',s.ch,s.data.slice(0,15));
   throw e;
  }
 }
 await pump(560);await photo('hands');await pump(1120);await photo('birds');
 await pump(738);await page.locator('#dialog.credits').waitFor();await page.waitForTimeout(550);await photo('end');
 const saved=await record();
 assert.equal(saved.ch,7);assert.equal(saved.complete,true);
 await activate('#dialog [data-do=select]');
 await page.locator('#dialog .chapters').waitFor();await back();
 await page.locator('#dialog.credits').waitFor();
 await activate('#dialog [data-do=home]');await ready();
 await page.locator('#home').waitFor();
 assert.equal((await record()).complete,true);
 console.log('PASS',mobile?'touch':'keyboard + mouse',label,'through final flight, credits, persisted completion and main menu');
},{isMobile:mobile,hasTouch:mobile,viewport:{width,height:Math.round(width*(mobile?.474:9/16))}});
