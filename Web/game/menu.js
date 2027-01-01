import {files} from './library.js';
export const names=['实习生007','注意力争夺','追逐迟到的金币','图纸内外','言外之意','最后的重量','飞鸟','飞鸟','东堤线','八号工位'];
const help=[
 '',
 '让机器人沿纸燕经过的方向寻找线索。工位快要消失时，点左上角的文件，或按 J 盖章。',
 '沿桌腿往上，跟着金币和小狗走。键帽可以踩，显示器上的文件可以直接点开。',
 '左边拖动图纸，右边走进搭好的空间。靠近机关按 E，按 J 也能移动下一块图纸。',
 '找到能让几段轮廓重合的位置，停下看看。按 Q 将镜头转回目标。',
 '把两边的重量当成道路的一部分。靠近物件按 E 拿起或放下。',
 '眼睛闭上时移动，用文件夹遮住自己。沿着丝线寻找另一端。',
 '牵着姐姐的手，走向明亮的窗。',
 '等手机、车票和信件出现。按 E 或点击画面继续。',
 '接过工牌，跟随周组长去八号位。看见 E 时可以点击对应的物品。'
];
const $=s=>document.querySelector(s);
const button=(event,name,css='')=>'<button class="'+css+'" data-do="'+event+'">'+name+'</button>';
const back='<button class="close" data-do="back" title="返回" aria-label="返回">×</button>';
const desc=n=>n>=1&&n<=6?'第 '+n+' 章　'+names[n]:names[n];
const savedLabel=record=>record?.complete?'已通关':desc(record.ch);
export class Menu{
 constructor(game){
  this.g=game;this.home=$('#home');this.layer=$('#dialog');
  this.buttons=Array.from(this.home.querySelectorAll('nav button'));
  for(const b of this.buttons){
   b.addEventListener('pointerenter',()=>{if(!b.disabled)this.select(b,false)});
   b.addEventListener('focus',()=>this.select(b,false));
  }
  $('#game').addEventListener('click',e=>{
   const target=e.target.closest('button[data-do]');
   if(!target||target.disabled)return;
   e.preventDefault();
   if(!['retry','pause','back'].includes(target.dataset.do))this.g.audio.sound('Click',.18);
   this.act(target.dataset.do);
  });
  this.layer.addEventListener('input',e=>{
   const el=e.target;
   if(!el.name)return;
   this.g.setting(el.name,el.type==='checkbox'?el.checked:+el.value);
  });
  this.layer.addEventListener('click',e=>{if(e.target===this.layer&&this.page!=='credits')this.back()});
 }
 select(b,focus=true){
  this.buttons.forEach(o=>o.classList.toggle('active',o===b));
  if(focus)b.focus({preventScroll:true});
 }
 setTitle(){
  this.home.hidden=this.g.ch!==0;
  $('#tools').hidden=this.g.ch===0;
  if(this.g.ch===0){
   const save=this.g.read('story');
   this.buttons[1].disabled=!save;
   this.buttons[1].title=save?savedLabel(save):'此浏览器中还没有主线存档';
   this.select(this.buttons[0],false);
  }
  this.close();
 }
 close(){
  this.page='';this.prev='';this.layer.hidden=true;this.layer.replaceChildren();
  this.layer.className='';this.home.inert=false;$('#tools').inert=false;
  this.g.audio.pause(false);this.g.last=performance.now();
  $('#game').focus({preventScroll:true});
  this.g.controls.render();
 }
 dialog(page,headline,body,goBack=''){
  this.g.controls.clear();this.g.store();
  this.g.audio.pause(this.g.ch!==0);
  this.page=page;this.prev=goBack;
  this.g.controls.render();
  this.home.inert=true;$('#tools').inert=true;
  this.layer.hidden=false;this.layer.className=page==='credits'?'credits':'';
  const done=page==='credits';
  this.layer.innerHTML='<div class="'+(done?'end':'card '+page)+'">'+
   (done?'':back)+'<h2 id="headline">'+headline+'</h2>'+body+'</div>';
  this.layer.querySelector('button:not(.close),input,select')?.focus({preventScroll:true,focusVisible:false});
 }
 pause(){
  const c=this.g.ch,t=this.g.controls.touch;
  const pre=c===8||c===9;
  const verbs=pre?[['E','确认 / 接过工牌']]:c===7?[]:c===1?
   [['W S','前进、后退'],['A D','左右转向'],['J','盖章'],['E','调查'],['Q','提示']]:
   [[t?'摇杆':'W A S D','移动'],[t?'↑':'空格','跳跃'],['E','交互、翻页'],[t?'拖动':'鼠标拖动','转动视角'],['Q','提示、回正视角'],['R','回到检查点']];
  const saved=this.g.lastSaved;
  const state=this.g.stage.state();
  let notes=state[18]?'向左拖动书页，或按 E 翻页。':help[c];
  if(c===2&&state[45])notes='在显示器里点击文件。看完后，按 E 或点击屏幕内的出口，回到桌面。';
  const type=this.g.replay?'章节回顾，主线进度单独保留':'主线故事';
  this.dialog('pause',desc(c),`<div class="split"><div class="actions">
    ${button('back','继续游玩')}
    ${button('options','设置')}
    ${c!==7?button('again','重新开始本章'):''}
    ${pre?button('skip','跳过序章'):''}
    ${button('select','章节回顾')}
    ${button('home','返回主菜单')}
    </div><div class="notes"><p>${notes}</p>
    ${verbs.map(([key,label])=>'<div><kbd>'+key+'</kbd><span>'+label+'</span></div>').join('')}
    </div></div><small>${type} · ${this.g.volatile?'当前浏览器未允许保存':c===7?'终幕':saved?'已保存在此浏览器':'自动保存'}</small>`);
 }
 options(){
  const o=this.g.options;
  const check=(name,l)=>'<label>'+l+'<input name="'+name+'" type="checkbox" '+(o[name]?'checked':'')+'></label>';
  const range=(n,l,min,max)=>'<label>'+l+'<input type="range" name="'+n+'" min="'+min+'" max="'+max+'" step=".05" value="'+o[n]+'"></label>';
  this.dialog('controls','设置',`
   <label>画质<select name="quality">${['流畅','均衡','高清'].map((v,i)=>'<option value="'+i+'" '+(o.quality===i?'selected':'')+'>'+v+'</option>').join('')}</select></label>
   ${range('volume','音量',0,1)}
   ${range('sensitivity','镜头灵敏度',.3,2)}
   ${check('words','对白字幕')}${check('assist','辅助提示')}${check('large','大号提示')}${check('gentle','减弱镜头晃动')}
   <div class="line">${button('screen',document.fullscreenElement?'退出全屏':'全屏','muted')}${button('back','完成')}</div>
   `,this.g.ch?'pause':'');
 }
 chapters(){
  const rec=this.g.read('review');
  this.dialog('chapters','章节回顾',`<div class="chapter-grid">${names.slice(1,7).map((n,j)=>
    '<button class="chapter" data-do="chapter'+(j+1)+'"><img src="'+files['chapter'+(j+1)+'.jpg']+'" alt=""><span><b>0'+(j+1)+'</b>'+n+'</span></button>').join('')}
    </div><div class="line"><small>任选一章从头体验，主线存档会单独保留。</small>
     ${rec&&!rec.complete?button('review','继续回顾 · '+names[rec.ch],'muted'):button('back','返回','muted')}
    </div>`,this.g.ch?'pause':'');
 }
 confirm(title,hint,action,label,prev=''){
  this.dialog('ask',title,'<p>'+hint+'</p><div class="line">'+button('back','取消','muted')+button(action,label)+'</div>',prev);
 }
 credits(){
  this.dialog('credits','实习生007','<p>明日如昨</p>'+button('home','返回主菜单')+button('select','章节回顾'));
 }
 back(){
  if(this.page==='credits')this.act('home');
  else if(this.prev==='pause')this.pause();
  else if(this.prev==='credits')this.credits();
  else this.close();
 }
 act(id){
  const g=this.g;
  if(id==='retry'){location.reload();return}
  if(g.loading)return;
  if(id.startsWith('chapter')){g.open(+id.at(-1),{replay:true});return}
  switch(id){
  case 'pause':this.pause();break;
  case 'options':this.options();break;
  case 'back':this.back();break;
  case 'home':g.open(0);break;
  case 'new':{
   const record=g.read('story');
   if(record)this.confirm('重新开始故事','当前主线存档为「'+savedLabel(record)+'」。<br>开始新故事后，会替换这份存档。','begin','开始游戏');
   else this.act('begin');
   break;
  }
  case 'begin':g.open(8);break;
  case 'continue':case 'review':{
   const record=g.read(id==='review'?'review':'story');
   if(record)g.open(record.ch,{replay:id==='review',data:record.data});
   else g.notice('在这个浏览器中没有找到存档');
   break;
  }
  case 'select':this.chapters();break;
  case 'again':this.confirm('重新开始本章','本章进度会回到起点。','restart','重新开始','pause');break;
  case 'restart':g.open(g.ch,{replay:g.replay});break;
  case 'skip':g.open(1);break;
  case 'screen':g.fullscreen();break;
  case 'quit':
   if(document.fullscreenElement)document.exitFullscreen().catch(()=>{});
   this.dialog('ask','退出游戏','进度保存在本机浏览器中，可以安全关闭这个标签页。<div class="line">'+button('back','留在游戏')+'</div>');break;
  }
 }
 key(e){
  const k=e.code;
  if(e.repeat&&['Escape','KeyP','KeyF','Space','Enter','KeyE'].includes(k))return true;
  if(k==='KeyF'&&!this.g.loading){this.g.fullscreen();return true}
  if(this.g.loading)return false;
  if(k==='Escape'||k==='KeyP'){
   if(this.page)this.back();
   else if(this.g.ch)this.pause();
   return true;
  }
  if(this.g.ch&&!this.page)return false;
  const open=this.page;
  const items=[...(open?this.layer:this.home).querySelectorAll('button:not(:disabled),input,select')];
  if(!items.length)return false;
  const focus=document.activeElement;
  if(k==='Tab'){
   const i=items.indexOf(focus),next=items[(i+(e.shiftKey?-1:1)+items.length)%items.length];
   next.focus();return true;
  }
  if(focus?.matches('input,select')&&k!=='Enter')return false;
  const step=k==='ArrowDown'||k==='KeyS'?1:k==='ArrowUp'||k==='KeyW'?-1:0;
  const side=k==='ArrowLeft'||k==='KeyA'?-1:k==='ArrowRight'||k==='KeyD'?1:0;
  const active=items.includes(focus)?focus:!open?this.home.querySelector('.active'):null;
  if(step||side){
   const grid=open==='chapters',els=grid?items.filter(b=>b.matches('.chapter')):items;
   const target=els[(Math.max(0,els.indexOf(active))+step*(grid?3:1)+side+els.length)%els.length];
   if(!open)this.select(target);
   else target.focus();
   return true;
  }
  if(['Enter','KeyE','Space'].includes(k)&&active?.matches('button')){active.click();return true}
  if(open==='chapters'&&/^Digit[1-6]$/.test(k)){this.act('chapter'+k.at(-1));return true}
  return false;
 }
}
