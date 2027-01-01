import {chromium} from 'playwright-core';
import {mkdirSync} from 'node:fs';
import {resolve} from 'node:path';
const url=process.env.GAME||'http://127.0.0.1:4173/Tomorrow-Was-Yesterday/';
const out=resolve('test-output');
mkdirSync(out,{recursive:true});
const w=Number(process.env.WIDE||1120);
const chromiumPath=process.env.CHROME||'C:/Program Files (x86)/Microsoft/Edge/Application/msedge.exe';
const browser=await chromium.launch({executablePath:chromiumPath,headless:true,args:['--no-first-run','--no-default-browser-check','--enable-unsafe-swiftshader','--disable-background-timer-throttling','--disable-renderer-backgrounding','--autoplay-policy=no-user-gesture-required']});
try{
 const page=await browser.newPage({viewport:{width:w,height:Math.round(w*9/16)},locale:'zh-CN',deviceScaleFactor:1});
 let problems=[];
 page.on('pageerror',e=>{problems.push(e.message);console.log('ERROR',String(e.stack).slice(0,900))});
 page.on('console',event=>{if(event.type()!=='debug'&&!event.text().includes('ReadPixels'))console.log(event.type(),event.text().slice(0,3000));});
 page.on('requestfailed',req=>console.log('failed',req.url(),req.failure().errorText));
 for(const c of process.argv.slice(2)){
  const t=Date.now();
  problems.length=0;
  const [chapter,frames='0']=c.split('.');
  await page.goto(url+'?chapter='+chapter+'&inspect=1',{waitUntil:'domcontentloaded',timeout:90000});
  await page.waitForFunction(()=>window.ready||window.stage?.shaderError||document.body.dataset.err,null,{timeout:35000}).catch(()=>console.log('not ready'));
  const state=await page.evaluate(frames=>{
   if(!window.ready||!window.stage)return 'Not ready';
   const stage=window.stage;
   for(let i=0;i<frames;i++){if(stage.arrival&&i%60===59)stage.key(69,1);stage.advance(1/60);stage.frame(1/60,false);}
   stage.frame(.001);
   return [stage.gpu.info.render.triangles,Array.from(stage.state(10).slice(0,10)).map(x=>+x.toFixed(1)).join(',')];
  },Number(frames)).catch(e=>console.log('frame',e.message));
  if(problems.length||!state||state==='Not ready'){process.exitCode=1;continue;}
  await page.screenshot({path:process.env.THUMBS?'baked/chapter'+chapter+'.jpg':out+'/start-'+c+'.jpg',quality:process.env.THUMBS?85:91,timeout:45000});
  console.log('rendered',c,Date.now()-t,state);
 }
}finally{await browser.close()}
