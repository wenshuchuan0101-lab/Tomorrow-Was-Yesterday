// Discard portions of several downloads in an isolated browser. All responses
// supplied here are local to the test; the web server and saves are untouched.
import {run,base} from './browser.mjs';
import assert from 'node:assert/strict';
assert(['localhost','127.0.0.1','[::1]'].includes(new URL(base).hostname),'Use the local release server');
await run(async({page,open,snap,ready})=>{
 const limits={office:1,OfficeInk:1,building:1,steps:1,Folio:3};
 const seen={};
 await page.route('**/a/*',async handler=>{
  const url=new URL(handler.request().url());
  const asset=url.pathname.split('/').at(-1);
  const short=asset.split('.')[0];
  if(Object.hasOwn(limits,short)){
   const tries=seen[short]=(seen[short]||0)+1;
   if(tries<=limits[short]){
    // Return HTTP 200 with a truncated body so a status-only check cannot pass.
    const type=asset.endsWith('.wasm')?'application/wasm':asset.endsWith('.png')?'image/png':'application/octet-stream';
    await handler.fulfill({status:200,contentType:type,body:Buffer.from([31,139,8,0,0,0])});
    return;
   }
  }
  await handler.continue();
 });
 await open('?chapter=1');
 assert.deepEqual(seen,{office:2,OfficeInk:2,building:2,steps:2});
 await page.waitForTimeout(510);
 await page.keyboard.down('w');await page.waitForTimeout(880);await page.keyboard.up('w');
 await page.keyboard.press('Escape');
 const review=()=>page.evaluate(()=>JSON.parse(localStorage.getItem('intern007.web.v1.review')));
 const first=await review();
 assert.equal(first.ch,1);
 await page.locator('#dialog [data-do=select]').click();
 await page.locator('#dialog [data-do=chapter2]').click();
 await page.locator('body[data-err] #loading button').waitFor();
 assert.equal(seen.Folio,3);
 assert.deepEqual((await review()).data,first.data);
 await snap('reconnect-prompt');
 await page.locator('#loading button').click();await ready();
 assert.equal(await page.locator('body').getAttribute('data-err'),null);
 assert.equal(seen.Folio,4);
 assert.equal((await review()).ch,2);
 await page.waitForTimeout(390);await snap('reconnected');
 console.log('PASS streaming, texture, geometry, archive retries and retry button',seen);
});

// Simulate a cached entry referring to the previous JS fingerprint. Serve
// only the local production files (including HTTPS requests in this context).
await run(async({page,snap,ready})=>{
 const origin='https://127.0.0.1:8348';
 const site=new URL(base);
 const root=origin+site.pathname;
 let html=0,checks=0,latest;
 await page.route(origin+'/**',async route=>{
  const url=new URL(route.request().url());
  assert(url.pathname.startsWith(site.pathname));
  const src=new URL(url.pathname.replace('game.00000000000000.js',latest),base);
  const local=await fetch(src);
  assert.equal(local.status,200);
  let data=Buffer.from(await local.arrayBuffer());
  if(url.pathname===site.pathname){
   html++;
   latest=data.toString().match(/game\.[0-9a-f]+\.js/)[0];
   if(html===1)data=Buffer.from(data.toString().replaceAll(/game\.[0-9a-f]+\.js/g,'game.00000000000000.js'));
  }
  if(url.pathname.endsWith('version.json'))checks++;
  await route.fulfill({body:data,contentType:local.headers.get('content-type')});
 });
 await page.goto(root+'?chapter=3',{waitUntil:'commit'});
 await page.waitForFunction(()=>localStorage.getItem('intern007.web.v1.review')&&document.querySelector('#loading')?.hidden,null,{timeout:13000,polling:100});
 await ready();
 assert.equal(html,2);
 assert.equal(checks,1);
 assert.equal(page.url(),root+'?chapter=3');
 const item=await page.evaluate(()=>JSON.parse(localStorage.getItem('intern007.web.v1.review')));
 assert.equal(item.ch,3);
 await snap('refreshed');
 console.log('PASS cached page refreshed once, original chapter and URL intact');
});
