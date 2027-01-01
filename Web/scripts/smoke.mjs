// Browser events only. This also runs against the public release without test hooks.
import {run} from './browser.mjs';
import assert from 'node:assert/strict';
await run(async({page,open,snap,ready})=>{
 const press=k=>page.keyboard.press(k);
 const saved=slot=>page.evaluate(key=>JSON.parse(localStorage.getItem('intern007.web.v1.'+key)),slot);
 const wait=ms=>page.waitForTimeout(ms);
 const click=async name=>{await page.locator('[data-do="'+name+'"]:visible').first().click()};
 const dialogue=name=>page.locator('#dialog .'+name).waitFor();
 const chapter=async c=>{
  await ready();
  assert.equal((await saved('review')).ch,c);
  assert.equal((await saved('story')).ch,8);
  await wait(430);
 };
 await open('?build='+Date.now());await wait(750);
 await snap('menu');
 console.log('menu',await page.title(),await page.locator('nav button').allTextContents());
 await click('options');await dialogue('controls');
 await page.locator('select[name="quality"]').selectOption('0');await snap('settings');
 await press('Escape');
 await click('new');await ready();
 await wait(3350);await snap('morning');
 await press('e');await wait(1550);await press('Escape');await dialogue('pause');await snap('break');
 const first=await saved('story');console.log('opening',first);
 assert.equal(first.ch,8);assert.deepEqual(first.data,[1]);
 await click('home');await ready();
 await click('continue');await ready();await wait(450);await press('Escape');await dialogue('pause');
 assert.deepEqual((await saved('story')).data,[1]);
 await click('select');await dialogue('chapters');
 await page.waitForFunction(()=>[...document.images].every(i=>i.complete&&i.naturalWidth>0));
 await wait(380);await snap('chapters');
 for(const n of [1,2,3,4,5,6]){
  await click('chapter'+n);await chapter(n);
  const before=await saved('review');
  if(n===1){await press('j');await wait(1350)}
  await page.keyboard.down('w');await wait(1070);await page.keyboard.up('w');
  await snap('play'+n);
  await press('Escape');await dialogue('pause');
  const after=await saved('review');
  console.log('chapter',n,'at',after.data.slice(0,3),'clock',after.data.at(-1));
  assert(after.data.at(-1)>before.data.at(-1));
  assert(after.data.every(Number.isFinite));
  if(n===1||n===2){
   assert.notDeepEqual(after.data.slice(0,3),before.data.slice(0,3));
   await click('select');await click('review');await ready();
   const reloaded=await saved('review');
   assert.equal(reloaded.ch,n);
   console.log('readback',n,reloaded.data.slice(0,3));
   await press('Escape');await dialogue('pause');
  }
  if(n<6){await click('select');await dialogue('chapters')}
 }
 await click('home');await ready();
 assert.equal((await saved('story')).ch,8);
 await open('?chapter=2');await chapter(2);await snap('shortcut');
 console.log('PASS public UI, chapter selection, play input, resume, separate slots, direct URL');
});
