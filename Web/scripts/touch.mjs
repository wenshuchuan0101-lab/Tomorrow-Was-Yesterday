// A real touch event stream in a coarse-pointer browser context. The game
// only sees the same joystick, simultaneous taps and drags as a touchscreen.
import assert from 'node:assert/strict';
export async function touchDriver(page,box){
 const cdp=await page.context().newCDPSession(page);
 const pos=(x,y)=>({x:box.x+box.width*x/1600,y:box.y+box.height*y/900});
 const tap=(x=800,y=480)=>{
  const p=pos(x,y);return page.touchscreen.tap(p.x,p.y);
 };
 const buttons={' ':'jump',E:'interact',Q:'hint',J:'press',R:'recall'};
 const active=new Map();
 async function finger(id,p){
  const held=active.get(id);
  if(!p&&!held)return;
  if(p)active.set(id,{...p,id});
  else active.delete(id);
  await cdp.send('Input.dispatchTouchEvent',{
   type:p?(held?'touchMove':'touchStart'):'touchEnd',
   touchPoints:p?[...active.values()]:active.size?[held]:[]
  });
  // The compositor coalesces motion before the next device refresh.
  if(p&&held)await page.evaluate(()=>new Promise(ok=>requestAnimationFrame(ok)));
 }
 let board='';
 async function keys(next){
  const dx=Number(next.includes('D'))-Number(next.includes('A'));
  const dy=Number(next.includes('S'))-Number(next.includes('W'));
  const requests=Object.keys(buttons).filter(k=>board.includes(k)!==next.includes(k));
  const interact=next.includes('E')&&!board.includes('E');
  if(dx||dy||requests.length){
   const pad=await page.evaluate(()=>{
    const p={};
    for(const el of document.querySelectorAll('#touch button,#joystick')){
     const b=el.getBoundingClientRect();
     if(b.width)p[el.id]={x:b.x+b.width/2,y:b.y+b.height/2,r:b.width*.31};
    }
    return p;
   });
   if(dx||dy){
    const j=pad.joystick;
    assert(j,'Joystick obscured for '+next);
    await finger(1,{x:j.x+dx*j.r,y:j.y+dy*j.r});
   }else await finger(1);
   for(const k of requests){
    const id=k.charCodeAt(0);
    const target=pad[buttons[k]];
    if(!next.includes(k))await finger(id);
    else if(interact&&!target)await tap(1360,760);
    else{
     assert(target,'Missing touch target '+buttons[k]);
     await finger(id,{x:target.x,y:target.y});
    }
   }
  }else await finger(1);
  board=next;
 }
 async function point(x,y,kind){
  if(kind===2&&!active.has(8))return;
  const target=pos(x,y);
  if(kind===1){
   const hit=await page.evaluate(({x,y})=>document.elementFromPoint(x,y)?.id,target);
   assert.equal(hit,'screen','Canvas point '+x+','+y+' intercepted by '+hit);
  }
  await finger(8,kind?target:null);
 }
 return {keys,point,tap};
}
