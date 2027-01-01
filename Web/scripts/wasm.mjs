// Compile the same authored geometry, game state, movement, puzzles, cameras
// and journals as the desktop game. Only the adapters live in this directory.
import {readFileSync, writeFileSync, mkdirSync, existsSync} from 'node:fs';
import {execFileSync} from 'node:child_process';
import {fileURLToPath} from 'node:url';
import {resolve} from 'node:path';
const base=fileURLToPath(new URL('..',import.meta.url)), src=resolve(base,'../TomorrowWasYesterday 5.9/Source/TomorrowWasYesterday');
process.chdir(base);mkdirSync('.cache',{recursive:true});
const raw=n=>readFileSync(resolve(src,'Shift'+(n.includes('.')?n:n+'.cpp')),'utf8').replace(/^\uFEFF/,'').replaceAll('\r','');
const clean=n=>raw(n).replace(/^#(?:include|pragma).*$/gm,'').trim();
const split=(t,key)=>{let i=t.indexOf(key); if(i<0)throw Error('Review the browser adapter, missing '+key);return i};
const cut=(t,a,b,insert='')=>t.slice(0,split(t,a))+insert+t.slice(split(t,b));
const head=(t,a)=>t.slice(0,split(t,a));
const from=(t,a)=>t.slice(split(t,a));
const source=[];
const emit=(n,code=clean(n))=>source.push('#line 1 "Shift'+n+'"\n'+code+'\n');
source.push('#include "../bridge/stage.hpp"\n');
let state=from(head(clean('State.h'),'struct FShiftRun'),'struct FOfficeTrip').replace(/UPROPERTY\(\)|GENERATED_BODY\(\)|USTRUCT\(\)/g,'');
const fields=[];
for(const [type,name] of [['FOfficeTrip','t'],['FSketchbook','n']]){
 const lines=head(from(state,'struct '+type),'\\n};'.replace('\\n','\n'));
 for(const m of lines.matchAll(/^\s*(?:FVector|float|bool|int32)\s+(\w+)\s*[=;]/gm))fields.push('number('+name+'.'+m[1]+',load);');
}
if(fields.length<70||fields.length>125)throw new Error('Unexpected layout');
writeFileSync('.cache/state.hpp',fields.join('\n'));
emit('State.h',state+'\n#include "../bridge/director.hpp"');
emit('Pieces.h',cut(clean('Pieces.h'),'inline AActor* MountActor','constexpr uint32 Coral'));
emit('Study.h',head(clean('Study.h'),'TUniquePtr<Instrument>')+'}');
emit('Stationery.h');
emit('Tower.h',head(clean('Tower.h'),'TConstArrayView<Barrier>')+'}');
for(const name of ['Joinery.h','Book.h','LateCoin.h','CoinCraft.h'])emit(name);
emit('Stationery',`namespace OfficePress{
 void StartInk(AShiftScenery&){}
 void Grade(AShiftScenery& s,V eye,float hour,float lift,V sundir,float density){
  s.pigment.SetVectorParameterValue("Hero",{eye.X,eye.Y,eye.Z});
  s.pigment.SetVectorParameterValue("Solar",{sundir.X,sundir.Y,sundir.Z,hour});
  s.pigment.SetVectorParameterValue("Air",{lift,density,0.});
 }
 void Batch::Finish(AShiftScenery& s,FName name,USceneComponent* parent,V p,Rot r){
   if(Vert.IsEmpty())return;
   auto* c=s.Add(name,p,r,parent,"batch");
   deliver(c->id,Vert,Norm,Print,Surface,Tones,Tri);
   Vert.Reset();Tri.Reset();Norm.Reset();Print.Reset();Surface.Reset();Tones.Reset();
   Local({});Family=0;Ambient=1;
 }
 namespace {\n`+from(clean('Stationery'),'V2 UV(int T'));
emit('Joinery');
let cover=cut(clean('Cover'),'S.FoldSet();','StartInk(S);','S.SceneKey=Number;\n    ');
cover=cut(cover,'S.ChangeRoot(&S);','void TickCover','}\n');
emit('Cover',head(cover,'G.PC->PlayerCameraManager->UpdateCamera')+'}\n}\n}');
// Keep the original three-stage train opening in the same WASM scene graph.
let handset=cut(clean('Handset'),'auto* Skin=LoadObject','// Four states');
handset=handset.replace(/^\s*if\(auto\* Face=Cast<.*$/m,'');
handset=cut(handset,'auto* Mesh=LoadObject','void HoldHandset',`S.ActorBody("PhoneArm","OfficeArms",{},{},Holder);\n}\n`);
handset=cut(handset,'if(auto* Palm=Cast','const int Page=',`S.Perform("PhoneArm","LastCall",FMath::Clamp(Clock-1.03f,0.f,2.30f),1.f,false);\n    `);
handset=handset.replace('(Lens.Quaternion()*Grip.Quaternion()).Rotator()','orient(Lens,Grip)');
emit('Handset',`inline FRotator orient(FRotator a,FRotator b){
 auto m=b.basis();auto r=a.RotateVector(m[0]).Rotation();
 r.Roll=FMath::RadiansToDegrees(atan2(-a.RotateVector(m[1]).Z,a.RotateVector(m[2]).Z));return r;
}
`+handset);
let train=cut(clean('Departure'),'S.FoldSet();','Edition Paper;','S.SceneKey=SetNumber;\n    ');
train=cut(train,'auto* Print=S.Paints','AnimateTrain(S,T');
train=head(train,'// The office (including').replace('S.ChangeRoot(&S);','')
 .replace('if(!S.InkPass||!S.Paints.Contains("StationImporter"))return;','')
 .replace('auto Prev=S.InkPass;S.InkPass=S.Paints.FindRef("StationImporter");','S.plate=true;')
 .replace('S.InkPass=Prev;','S.plate=false;')
 .replace('(Aim.Quaternion()*Rotate.Quaternion()).Rotator()','orient(Aim,Rotate)');
emit('Departure',train+'\n}\n}');
let phone=head(from(clean('Pages'),'void FShiftDraw::Phone()'),'const TCHAR* Prompt[]');
phone=phone.replace('void FShiftDraw::Phone()',`struct OnBoard: FShiftDraw{void Phone(AShiftDirector& Game)`).replaceAll('Z("','FString("');
emit('Pages',phone+'Cue("E",800,794,21);\n}\n}\n};');
emit('Notebook',cut(clean('Notebook'),'void Book::Stow','void Book::Count'));
emit('Manuscript',`namespace Notebook{
 void Pigment(FShiftDraw&,UTexture* page,const TArray<V2>& pos,const TArray<V2>& uv,const TArray<FColor>& col,const TArray<SlateIndex>& tris){
   if(page && pos.Num() && tris.Num())canvasMesh(page->leaf,pos.data(),uv.data(),col.data(),pos.Num(),tris.data(),tris.Num());
 }
 void Book::DiaryArt(){
   static UTexture pages[7]; for(int i=1;i<=6;i++){pages[i].leaf=i;S.Papers.Add(K("Leaf",i),&pages[i]);}
 }
`+from(clean('Manuscript'),'void PageCurl('));
let margin=from(head(clean('Margin'),'void Book::MaskedImage'),'double Book::Width()');
emit('Margin',`namespace Notebook{
 void Book::CreatePanel(V at,V goal,float f,int w,int h,bool ortho){
   static UTexture panel{0};
   S.DeskLayer=&panel;S.DeskEye=S.Root("WorkFeed",at,(goal-at).Rotation());S.DeskEye->FOVAngle=f;
 }
 ${margin}
 void Book::MaskedImage(FShiftDraw&,float a){mask(a,N.Mask,Phase(),Ripple());}
}`);
let att=cut(clean('Attention'),'AStaticMeshActor* Anchor','// A separate, flat envelope');
att=cut(att,'UProceduralMeshComponent* Motif','V K(5.58',`Batch motif; auto FoldFace=[&](V a,V b,V c,uint32 tone){motif.Triangle(a,b,c,tone);};\n    `);
att=att.replace('S.Track(Motif,"DiarySwallow",Parent);','motif.Finish(S,"DiarySwallow",Parent);');
att=cut(att,'FCollisionQueryParams Query','auto Try=');
att=cut(att,'V Up=Zed(.72);','T.Place=P;','if(sweep(P.X,P.Y,P.Z))return false;\n            ');
att=att.replace(/^\s*if\(G.Bot\)G.Bot->.*$/gm,'');
att=cut(att,'WriteFlag(G.Story','T.Track=T.Place+Zed(3.1);');
emit('Attention',att);
emit('Parkour');
emit('Surfaces');
const journey=cut(clean('Journey'),'if(Cross>.0001f&&G.PC','double Return0=');
emit('Journey',journey);

for(const part of ['Craft','Desk','Shore','Sky','Wind','Keys','Pup','Reward','Canal','Press','Prologue','Glass','Play','Camera']){
 let code=clean('Coin'+part);
 if(part==='Craft')code=code.replace('Face0->SetMaterial(0,MID);','Face0->SetMaterial(0,MID); MID=Face0->GetMaterial(0);');
 if(part==='Camera')code=cut(code,'const auto* Player=B.G.PC','const double Wake=','double Fit=1.;\n    ');
 emit('Coin'+part,code);
}
for(const name of ['LivingPlan','Parallax','Counterweight','NightWatch'])emit(name);
emit('HighShelf');
// Last shot in the office and continuous cut to the miniature harbour.
let harbor=cut(clean('Harbor'),'UMaterialInterface* Sun=','Harbor H;');
harbor=cut(harbor,'auto* Morning=','H.Sky(');
harbor=harbor.replace('auto* Previous=S.Scope.Get();','').replace(/S\.ChangeRoot\(.+?\);/g,'')
 .replace('OfficePress::SheetFinish(S,true);','').replace('0,0,{1,.090,.117});','0,0,{1,.090,.117},1.f);');
emit('Harbor',harbor);
let finale=clean('Ending').replace('Sheet->SetHiddenInGame(!Visible);','Sheet->hidden=!Visible;')
 .replace('.ToFColor(false)','.ToFColorSRGB()');
finale=cut(finale,'if(!Sheet->GetNumSections())','void AShiftScenery::PrepareEnding',`TArray<FVector2D> fam;
        for(int j=0;j<Points.Num();j++)fam.Emplace(0.,1.);
        deliver(Sheet->id,Points,Normals,UV,fam,Tones,Triangles);
    }
}\n`);
finale=cut(finale,'FoldSet();','for(int j=0;j<2;j++)','SceneKey=700;Finch=ActorBody("YaoDay","Yao",{},{});\n    ');
finale=cut(finale,'GlowAt("Threshold"','if(auto* Rin=ActorBody','Add("Fanfold",{}, {}, nullptr,"batch");\n    ');
finale=cut(finale,'if(Boss)Boss->','Times.Remove("AtMouth")');
finale=cut(finale,'GlowAt("Air"','Flight(0);');
finale=cut(finale,'float T=Dir->Current','constexpr float HalfGap','float T=5.612f+flightTime;\n    ');
finale=finale.replace(/Finch->SetHiddenInGame\((.*?)\);/g,'Finch->hidden=$1;')
 .replace('Finch->SetWorldLocationAndRotation','Finch->SetRelativeLocationAndRotation')
 .replace('Finch->SetWorldScale3D(Same(1.));','')
 .replace('Cast<UProceduralMeshComponent>(Parts.FindRef("Fanfold"))','Parts.FindRef("Fanfold").Get()');
emit('Ending',finale);
source.push('\n#include "../bridge/session.hpp"\n');
writeFileSync('.cache/office.cpp',source.join('\n'));
const args=['c++','-target','wasm32-wasi','-mexec-model=reactor','-fno-rtti','-fno-exceptions','-std=c++20','-DUE_BUILD_SHIPPING=1','-Wno-c++11-narrowing','-Wno-unused-value','-Wno-unused-variable','-ferror-limit=140','-Ibridge','.cache/office.cpp'];
if(process.argv.includes('--check'))args.push('-O0','-c','-o','.cache/check.o');
else args.push('-O3','-DNDEBUG','-fvisibility=hidden','-Wl,-z,stack-size=2097152','-Wl,--strip-all','-o','.cache/office.wasm');
try{execFileSync(process.env.ZIG||'zig',args,{stdio:'inherit'})}catch(e){process.exit(e.status||1)}
