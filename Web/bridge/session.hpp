#pragma once
// Only values cross the host boundary. Do not serialize pointers or vector metadata.
namespace Browser {
using namespace Notebook;
std::unique_ptr<AShiftScenery> set;
std::unique_ptr<AShiftDirector> game;
std::unique_ptr<Book> book;
double snapshot[384]{};
double debugState[2048]{};
int downTarget=-1;
bool turning=false;
int chapter=-1;
int count=0;
template<class T> void number(T& n,bool load){
 if(load)n=static_cast<T>(snapshot[count]);else snapshot[count]=double(n);
 ++count;
}
void number(V& p,bool load){number(p.X,load);number(p.Y,load);number(p.Z,load);}
void serialize(bool load){
 if(!book)return;
 auto& b=*book; auto& t=b.T;auto& n=b.N;
 count=0;
 #include "../.cache/state.hpp"
 for(auto& v:t.Job)number(v,load);
 for(auto& v:t.Travel)number(v,load);
 for(auto& v:n.Mark)number(v,load);
 for(auto& v:n.Slider)number(v,load);
 number(b.F.Seconds,load);
}
WASM(data) double* data(){return snapshot;}
WASM(save) int save(){serialize(false);return count;}
WASM(state) const double* state(){
 auto* p=debugState;auto num=[&](double a){*p++=a;};auto pt=[&](V a){num(a.X);num(a.Y);num(a.Z);};
 num(chapter);
 if(book){
  auto& b=*book;auto& t=b.T;auto& n=b.N;
  num(b.F.Seconds);num(t.Stage);num(t.Ground);num(t.CheckDeck);num(t.Tries);
  pt(t.Place);pt(t.Speed);pt(t.Pivot);num(t.Yaw);num(t.Fly);num(n.Afoot);
  num(n.Leaf);num(n.Turn);num(n.Join);num(n.Exit);num(n.ExitTime);num(n.Hint);
  num(t.Pause);num(n.Balance);num(n.Mask);num(n.Ink);num(n.Jobs);num(n.Found);
  num(n.Readiness);num(n.Warning);num(n.Threads);num(n.Held);num(n.Aligned);
  num(n.Parallax);num(n.Pieces);num(n.Incline);num(n.Risk);num(n.Beat);
  num(n.BeatTime);num(n.OnFloor);num(n.StopMotion);num(n.Still);
  num(game->DragNode);num(int(view.CurrentMouseCursor));num(game->MarkProgress);
  pt(t.Check);num(t.Gait);num(t.Rail);num(t.Carry);
  for(int k:n.Mark)num(k);
  for(float f:n.Slider)num(f);
  pt(chapter==1?Corridor::Finds[std::clamp(t.Stage,0,3)]:b.Target());
  pt(view.eye);pt(view.dir.Vector());num(view.fov);
  num(b.Decks.Num());
  for(const auto& h:b.Decks){num(h.Id);pt(h.At);pt(h.Span);num(h.Active);num(h.Face.Yaw);num(h.Surface(h.At));}
 }
 return debugState;
}
WASM(setup) void setup(int assist,int gentle,int large,int words,float sensitivity){
 options={bool(assist),bool(gentle),bool(large),bool(words),std::clamp(sensitivity,.3f,2.f)};
}
WASM(start) void start(int ch,int restore,int journal){
 book.reset();game.reset();set.reset(); world={};view={};hitRegion=0;downTarget=-1;turning=false;
 chapter=std::clamp(ch,0,8);std::fill_n(debugState,2048,0.);
 game=std::make_unique<AShiftDirector>();set=std::make_unique<AShiftScenery>();
 active=game.get();game->Set=set.get();set->Dir=game.get();game->R.Chapter=chapter;
 if(chapter==8){OfficeSet::Prelude(*game,.001f);}
 else if(chapter==7){set->PrepareEnding();}
 else if(chapter==0){game->Page=EPage::Main;OfficeSet::Jacket::TickCover(*game,.001f);}
 else{
  set->SceneKey=900+chapter;
  book=std::make_unique<Book>(*game);book->Setup();
  if(restore){
    serialize(true);
    if(chapter==2)Late::CheckLegacy(*book);
    if(chapter==1&&book->N.Exit){book->N=FSketchbook{};book->T=FOfficeTrip{};book->Setup();}
    if(chapter==3)for(int i=0;i<4;i++)book->N.Slider[i]=book->N.Mark[i];
  }
  else if(journal&&chapter>1)book->N.Join=.94f;
  world.time=book->F.Seconds;
  book->Stage(true);
 }
 set->flush();
}
WASM(advance) int advance(float dt){
 if(!game||game->request>=0)return game?game->request:-1;
 dt=std::clamp(dt,0.f,.12f);world.dt=dt;world.time+=dt;
 if(chapter==8){
   auto& run=game->R;
   run.Time+=dt;
   debugState[1]=run.Time;debugState[2]=run.Part;
   if(run.Part==3&&run.Time>=1.22f)game->request=9;
 }else if(chapter==7){
   set->flightTime+=dt;debugState[1]=set->flightTime;
   if(set->flightTime>=39.5)game->request=8;
 }else if(book)book->Time(dt);
 return game->request;
}
WASM(draw) const float* draw(float dt){
 if(chapter==8){
   OfficeSet::Prelude(*game,dt);
   OnBoard paper;paper.Phone(*game);
 }else if(chapter==7)set->Flight(dt);
 else if(!book)OfficeSet::Jacket::TickCover(*game,dt);
 else{
  world.dt=dt;book->Stage(false);hitRegion=0;
  FShiftDraw screen;book->Draw(screen);
  if(game->needSave){game->needSave=false;status(1,chapter,nullptr);}
 }
 set->flush();return set->buffer.data();
}
WASM(key) void key(int code,int on){
 if(!game||game->request>=0)return;
 if(chapter==8){
   auto& run=game->R;
   if(on&&(code==69||code==13||code==32)&&run.Time>.52f&&run.Part<3){
     ++run.Part;run.Time=0;game->Sound("Paper",.51f);
   }
   return;
 }
 if(!book)return;
 auto& g=*game;
 if(on){
  if(g.Held.Contains(code))return;
  g.Held.Add(code);book->Key(code);
 }else g.Held.Remove(code);
}
WASM(clearKeys) void clearKeys(){
 if(!game)return;
 auto& g=*game;g.MouseHeld=g.MenuPress=turning=false;g.MarkProgress=g.DragAmount=0;
 g.Held.Reset();g.DragNode=-1;downTarget=-1;
}
WASM(point) void point(double x,double y,int kind){
 if(!game)return;
 auto& g=*game;auto old=g.Pointer;g.Pointer={x,y};
 if(chapter==8&&kind==1){key(69,1);return;}
 if(!book||g.request>=0)return;
 auto p=g.Pointer;
 bool moving=kind==2,down=moving?g.MouseHeld:kind==1;
 if(!turning&&book->Pointer(p,down,moving))return;
 if(moving){
  if(turning&&g.MouseHeld&&chapter>1){
   auto m=p-old;g.DragAmount+=std::min(93.,m.Size());
   if(g.DragAmount>=5){
    g.MenuPress=false;auto& q=book->T.Pivot;
    q.X=FMath::UnwindDegrees(q.X+std::clamp(m.X,-83.,83.)*.176*options.Sensitivity);
    q.Y=std::clamp(q.Y-std::clamp(m.Y,-60.,60.)*.13*options.Sensitivity,-31.,42.);
   }
  }
 }else if(down){
  g.PointerDown=p;g.MouseHeld=g.MenuPress=turning=true;g.DragAmount=0;downTarget=hitRegion;
 }else{
  if(turning&&g.MenuPress&&downTarget>0&&downTarget==hitRegion)book->Act(hitRegion);
  g.MouseHeld=g.MenuPress=turning=false;g.DragAmount=0;downTarget=-1;
 }
}
}
