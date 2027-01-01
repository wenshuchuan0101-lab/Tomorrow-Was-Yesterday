// Production artwork for the in-world screen. All coordinates in a 1600 x 900 page.
// Draw at 2 pages x 2 pages. Dog cycle and pointer are sampled separately.
const fs=require("fs"); const path=require("path");
let out="";
function push(x){out+=x}
function start(w,h,width,height,back){
 out=`<!doctype html><meta charset="utf-8"><style>html,body{margin:0;background:${back};overflow:hidden}text{font-family:"Microsoft YaHei","Microsoft YaHei UI",sans-serif}svg{display:block}</style><svg xmlns="http://www.w3.org/2000/svg" viewBox="0 0 ${w} ${h}" preserveAspectRatio="none" width="${width}" height="${height}">`;
}
function save(name){fs.writeFileSync(path.join(__dirname,name+'.html'),out+'</svg>')}
function p(d,c,stroke="",size=1,opacity=1){push(`<path d="${d}" fill="${c}" stroke="${stroke||"none"}" stroke-linejoin="round" stroke-linecap="round" stroke-width="${size}" opacity="${opacity}"/>`)}
function box(x,y,w,h,r,c,o=1){push(`<rect x="${x}" y="${y}" width="${w}" height="${h}" rx="${r}" fill="${c}" opacity="${o}"/>`)}
function e(x,y,r,b,c){push(`<ellipse cx="${x}" cy="${y}" rx="${r}" ry="${b}" fill="${c}"/>`)}
function group(x,y,s=1,angle=0){push(`<g transform="translate(${x} ${y}) scale(${s}) rotate(${angle})">`)}
function end(){push('</g>')}
function type(t,x,y,r,c,wt=500){push(`<text x="${x}" y="${y}" font-size="${r}" fill="${c}" font-weight="${wt}">${t}</text>`)}
function grad(id,a,b,c){push(`<linearGradient id="${id}" x1="0" x2=".16" y1="0" y2="1"><stop stop-color="${a}"/><stop offset=".57" stop-color="${b}"/><stop offset="1" stop-color="${c}"/></linearGradient>`)}
let seed=61; function rnd(){seed=(16807*seed)%2147483647;return (seed-1)/2147483646}
function stamps(){
 grad("sky","#288faa","#70cadd","#ffedd1");
 grad("flame","#ffb18a","#fb7559","#be4640");
 grad("paper","#fffaf0","#fff5cc","#fac792");
 grad("blue","#70b7ed","#397dc0","#304d85");
 grad("cloud","#fffbde","#ffe2b8","#cbaaca");
 grad("sea","#a9e1eb","#92cee7","#baaee3");
}
function desktop(){
 box(0,0,1600,900,0,"url(#sky)");
 for(let i=0;i<37;i++){
  let x=rnd()*1600,y=rnd()*660;
  p(`M${x} ${y}l${-80-220*rnd()} ${18+35*rnd()}l220 -24Z`,"#fff7d7","",1,.035+rnd()*.104);
 }
 for(let i=0;i<7;i++){
  group([45,0,680,610,1390,110,1610][i],[195,700,380,750,703,132,201][i],[1.08,1.9,.55,1.5,.85,.39,1.7][i],-14);
  push('<g opacity=".71">');
  p("M-220 35L-60 18Q-31 -8 7 0Q95 -101 155 -17Q209 -43 242 -3L360 0L149 26Z","url(#cloud)");
  p("M-102 24Q-40 15 27 23L167 22L54 40Z","#fffced");
  push("</g>");end();
 }
 for(let j=0;j<3;j++){
  for(let i=0;i<57;i++){
   let x=i*30,y=784+54*j-rnd()*57+43*Math.sin(i*.31)+12*Math.cos(i*.71);
   box(x,y,18+45*rnd(),900-y+24,0,["#d5bad2","#a89bc4","#7076a7"][j]);
   if(i%4===0)box(x+4,y-15,12,32,0,["#d5bad2","#a89bc4","#7076a7"][j]);
  }
 }
}
function seal(){
 group(1080,195,1,-9);
 box(-211,-104,427,251,14,"#407086",.47);
 box(-216,-118,430,240,9,"url(#flame)");
 p("M-214 115L-9 -45L213 115Q210 124 198 123L-207 123Z","#ff9879");
 p("M-214 -103L-5 55L207 -99L0 37Z","#a24540");
 p("M-215 -107Q-215 -118 -198 -118H198Q216 -118 214 -106L5 28Q0 32 -8 27Z","#ffb18a");
 e(2,25,48,48,"#933e37");e(0,16,46,48,"#de4a39");e(-4,8,39,39,"#ff7954");e(1,12,34,34,"#c84032");
 p("M-23 9L-10 10L-14 -3L2 5L23 -9L16 9L2 20Z","#ffae73");end();
}
function diary(){
 group(1323,458,.95,8);box(-211,-111,420,247,12,"#427494",.47);
 box(-215,-127,430,245,15,"#92423c");box(-207,-122,414,232,7,"#d28048");
 p("M-206 -121Q-140 -149 0 -104Q98 -148 206 -125V94Q105 75 0 114Q-127 77 -206 101Z","url(#paper)");
 p("M-13 -103L0 -103L11 -104L0 111Z","#dbab7b");
 for(let j=0;j<6;j++)for(let d of [-1,1])p(`M${32*d} ${-72+j*26}q${84*d} -20 ${146*d} -13`,"none","#c79c70",4,.62);
 p("M0 102l16 -7l-3 87l-14 -16l-13 12Z","#de4929");end();
}
function plan(){
 group(1024,642,.94,6);
 box(-129,-163,288,338,11,"#626592",.47);
 p("M-142 -177H62L143 -97V164H-142Z","url(#blue)");p("M62 -177L143 -97H62Z","#ddfafc");
 p("M-106 8L-36 32L85 -80L51 19L8 74L-26 64L-80 83L-68 38Z","#d2f3f6");
 p("M-64 38L51 19L-21 55Z","#72b3c4");
 for(let i=0;i<2;i++)box(-103,102+i*23,182-i*60,8,2,"#daf8f4");end();
}
function bird(x,y,s,c){
 group(x,y,s);p("M0 10L42 -9L69 4L58 -56L120 -4L211 -74L158 35L125 53L65 31L40 0Z",c);
 p("M120 -4L125 53L67 31Z","#c34a39");p("M125 53L157 34L211 -74Z","#e39354");
 p("M69 4L91 25L58 -56Z","#ffce73");end();
}
function back(x,y){
 group(x,y);e(0,0,57,57,"#20485a");p("M26 0H-24M-1 -23L-24 0L-1 23","none","#fffbdf",11);end();
}
function landing(){
 desktop();seal();diary();plan();
 // Little mouse and gold paw in the return button.
 group(1470,769);e(0,8,91,91,"#627390");e(0,0,91,91,"#fff2c8");e(0,0,80,80,"#185c69");
 p("M-24 1H38M8 -28L38 1L8 29","none","#ffda84",13);
 p("M-38 35Q-70 23 -62 -18Q-48 -40 -29 -33Q-6 -30 -8 -8","none","#fff4d3",7);
 end();
}
function document(i){
 const rows=[
 ["给妹妹的一封信","说好领了工资，就去坐小火车。","今天发薪的信封，还是空的。","如果你先捡到那枚金币，","替我把它放进口袋吧。"],
 ["四月十四日　日记","它今天学会替我按住一个键。","我在这头画，它在那头等。","把纸折成小船的时候，","妹妹说，小狗也要有一个座位。"],
 ["飞鸟　修改稿","收起翅膀时，让它是一张信纸。","风从折痕下面进来，","它就知道该往哪儿飞。","试飞地点　靠窗的桌子。"]
 ][i];
 let tint=["#b6473e","#1a6264","#294f78"][i];
 box(0,0,1600,900,0,["#f3cfb7","#9ecac3","#cbddeb"][i]);
 box(36,40,1528,830,25,"#223840",.29);box(36,28,1528,826,25,"#fff7dd");
 if(i==1)for(let k=0;k<7;k++)box(163,283+95*k,1260,2,0,"#89b1a5",.5);
 if(i==2){box(36,28,1528,96,16,tint);box(36,95,1528,31,0,tint);for(let k=0;k<3;k++)e(110+k*44,76,11,11,"#9dcbdc");}
 type(rows[0],179,i==2?238:212,74,tint,700);
 if(i!=1)box(181,273,1192,3,1,tint,.39);
 for(let j=1;j<5;j++)type(rows[j],180,365+(j-1)*95,59,"#223849",540);
 if(i==0){type("姐姐  林遥",1080,787,51,tint,600);bird(1198,181,.69,"#fb7856")}
 if(i==1)bird(1185,184,.86,"#ff725b");
 if(i==2)bird(1092,663,1.33,"#ff7953");
 back(1458,i==2?212:123);
}
start(3200,1800,4096,2048,'#244052');stamps();
for(let i=0;i<4;i++){let x=(i%2)*1600,y=Math.floor(i/2)*900;
 push(`<svg x="${x}" y="${y}" width="1600" height="900" overflow="hidden">`);if(!i)landing();else document(i-1);push('</svg>')
}
save("Folio");
// Four articulated drawing frames with a blue matte.
function pup(j){
 const step=[1,.23,-.84,-.33][j], bounce=[0,18,7,-12][j];
 group(248,232+bounce,1,-13+step*3);
 p(`M-68 6 Q-214 ${62-60*step} -192 ${-128+20*step} Q-169 ${-55-26*step} -135 ${-65+12*step} L-142 ${-77+10*step} Q-101 6 -49 -35Z`,"#fff1c6");
 p(`M-62 10Q-165 28 -186 ${-90+8*step}Q-151 -29 -114 -40L-118 -53Q-101 -17 -52 -19Z`,"#f1ae54");
 for(let f of [1,-1]){
   group(f==1?62:-60,17,1,(f==1?-63:48)*step);
   p("M-19 0L-11 86Q-7 118 20 105L27 91L17 67L28 0Z","#bc7033");
   end();
 }
 e(-19,3,118,73,"#f7b650");
 p("M-110 26Q-42 66 49 -5L106 -46L117 -11Q91 112 -77 58Z","#ffe5a9");
 for(let f of [-1,1]){
   group(f==1?52:-83,14,1,(f==1?-62:63)*step);
   p("M-16 -5Q-39 29 -12 97Q-4 127 19 108Q33 101 22 84L17 68L27 -9Z","#f8bf6b");e(4,98,22,19,"#fff0bd");end();
 }
 p("M40 -58L100 -30Q145 9 83 44L64 35L72 16L59 14Z","#fff5c7");
 p("M52 -63L104 -29","none","#d95437",17);
 e(111,-83,71,64,"#ffcc77");
 p("M141 -69L169 -76L206 -87Q225 -68 189 -47Q171 -19 124 -31Q106 -37 108 -51Z","#fff0c4");
 e(204,-80,13,11,"#3e2d2f");e(146,-88,8.7,12,"#312635");e(148,-93,3,3,"#fff9dd");
 p("M155 -52Q162 -23 179 -28L191 -48Z","#e86c5f");
 p("M147 -59Q175 -38 199 -68","none","#683d36",5);
 p("M132 -111Q141 -119 151 -111","none","#a96636",4);
 group(84,-112,1,-8+step*15);
 p("M19 1Q-8 -38 -46 8L-98 64L-79 61Q-34 109 6 51Z","#b36c32");
 p("M24 -1Q-6 -44 -46 6L-91 51L-72 49Q-35 87 7 39Z","#e9963c");
 p("M-77 42Q-21 -45 10 -14Q-16 -23 -32 21L-28 7Z","#ffc967");end();end();
}
start(1024,896,1024,1024,'#001eff');
for(let i=0;i<4;i++){group((i%2)*512,Math.floor(i/2)*448);pup(i);end()}
save('Fetch');
