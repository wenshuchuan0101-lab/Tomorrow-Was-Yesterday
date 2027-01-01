import {chromium} from 'playwright-core';
import {mkdirSync,existsSync} from 'node:fs';
import {resolve} from 'node:path';
export const base=process.env.GAME||'http://127.0.0.1:4173/Tomorrow-Was-Yesterday/';
const dir=resolve('test-output');
mkdirSync(dir,{recursive:true});
const binary=process.env.CHROME||['C:/Program Files (x86)/Microsoft/Edge/Application/msedge.exe','C:/Program Files/Google/Chrome/Application/chrome.exe','/usr/bin/chromium','/usr/bin/google-chrome'].find(i=>existsSync(i));
export async function run(test,settings={}){
 const chromiumOptions={headless:true,executablePath:binary,args:['--no-first-run','--no-default-browser-check','--enable-unsafe-swiftshader','--disable-background-timer-throttling','--disable-renderer-backgrounding','--autoplay-policy=no-user-gesture-required']};
 const browser=await chromium.launch(chromiumOptions);
 try{
  let warnings=new Set(),errors=[];
  const page=await browser.newPage({viewport:{width:1120,height:630},locale:'zh-CN',...settings});
  const error=s=>{errors.push(s);console.log('ERROR',s.slice(0,620))};
  page.on('pageerror',e=>error(e.stack||e.message));
  page.on('console',m=>{
   const s=m.text();
   if(m.type()==='error')error(s);
   if(m.type()==='warning'&&!s.includes('ReadPixels')&&!warnings.has(s)){warnings.add(s);console.log('WARN',s.slice(0,200))}
  });
  page.on('requestfailed',req=>{if(!req.failure()?.errorText.includes('ABORTED'))error('failed '+req.url()+' '+req.failure()?.errorText)});
  const snap=async name=>page.screenshot({path:dir+'/'+(process.env.LABEL||'')+name+'.jpg',quality:91,timeout:40000});
  page.setDefaultTimeout(40000);
  const ready=async()=>{
   await page.waitForFunction(()=>document.body?.dataset.err||document.querySelector('#loading')?.hidden,null,{timeout:100000});
   if(await page.locator('body').getAttribute('data-err'))throw Error('The game stopped while loading');
  };
  const open=async (suffix='')=>{
   const resp=await page.goto(base+suffix,{waitUntil:'domcontentloaded',timeout:105000});
   if(!resp.ok())throw Error('HTTP '+resp.status());
   await ready();
  };
  try{
   await test({page,open,snap,ready});
   if(errors.length)throw Error(errors.length+' browser errors');
  }catch(e){await snap('failure').catch(()=>{});throw e;}
 }finally{await browser.close()}
}
