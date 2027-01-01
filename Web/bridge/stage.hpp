#pragma once
#include "math.hpp"
#include <deque>
// The host reads each buffer immediately. No references to temporary native
// storage are kept through memory growth or through chapter changes.
JS(mesh) void mesh(int,const void*,int,const int*,int);
JS(node) void node(int,int,const char*,const char*,const char*,float,float,float,int,float);
JS(lighting) void lighting(int,const char*,float,float,float,float,int);
JS(clip) void clip(int,const char*,float,int);
JS(joint) int joint(int,const char*,double*);
JS(lens) void lens(int,double,double,double,double,double,double,double);
JS(sound) void sound(const char*,float,float);
JS(status) void status(int,float,const char*);
JS(overlay) void overlay(int,const char*,double,double,double,double,int,double,double,double);
JS(polygon) void polygon(const double*,int,int,float);
JS(canvasMesh) void canvasMesh(int,const void*,const void*,const void*,int,const void*,int);
JS(mask) void mask(float,float,float,float);
JS(sweep) int sweep(double,double,double);
struct UTexture {int leaf=0;};
using UTexture2D=UTexture;
struct UMaterialInstanceDynamic{
 int id=-1;
 void SetScalarParameterValue(FName n,float v){if(id>=0)lighting(id,*n,v,0,0,0,1);}
 void SetVectorParameterValue(FName n,FLinearColor c){if(id>=0)lighting(id,*n,c.R,c.G,c.B,c.A,4);}
 float K2_GetScalarParameterValue(FName k){return 0;}
 FLinearColor K2_GetVectorParameterValue(FName k){return {};}
 UTexture* K2_GetTextureParameterValue(FName){return nullptr;}
 void SetTextureParameterValue(FName,UTexture*){}
 static UMaterialInstanceDynamic* Create(void*,void*){static UMaterialInstanceDynamic temp;return &temp;}
};
using UMaterialInterface=UMaterialInstanceDynamic;
template<class T>T* LoadObject(void*,const char*){static T obj;return &obj;}
template<class T,class U>T* Cast(U*u){return static_cast<T*>(u);}
enum {RTS_Component};
enum class EVisibilityBasedAnimTickOption {OnlyTickPoseWhenRendered};
struct Vertex{
 float x,y,z,nx,ny,nz,u,v,f,g;
 FColor c;
};
static_assert(sizeof(Vertex)==44);
inline void deliver(int id,const TArray<FVector>& pos,const TArray<FVector>& normals,const TArray<FVector2D>& uv,const TArray<FVector2D>& data,const TArray<FColor>& colors,const TArray<int>& indices){
 auto n=pos.Num();if(!n)return;
 TArray<Vertex> out;out.Reserve(n);
 for(int i=0;i<n;i++){
  auto p=pos[i],q=normals[i];auto tex=uv[i],s=data[i];
  out.Add({float(p.X),float(p.Y),float(p.Z),float(q.X),float(q.Y),float(q.Z),float(tex.X),float(tex.Y),float(s.X),float(s.Y),colors[i]});
 }
 mesh(id,out.data(),n,indices.data(),indices.Num());
}
struct USceneComponent{
 int id=0; USceneComponent* parent=nullptr;
 FTransform rest,current;
 UMaterialInstanceDynamic mat;
 bool hidden=false,bCaptureEveryFrame=true,OnDeck=false,Travelling=false;
 double FOVAngle=70,RungWeight=0,Dismount=0,Tuck=0,LipAbove=0,RailDepth=0;
 FVector DeckUp{},Displacement{};
 EVisibilityBasedAnimTickOption VisibilityBasedAnimTickOption{};
 TArray<FName> ComponentTags;
 void SetBoundsScale(double){}
 void SetRelativeLocation(FVector p){current.pos=p;}
 void SetRelativeLocationAndRotation(FVector p,FRotator r){current=FTransform(r,p,current.scale);}
 void SetRelativeTransform(FTransform t){current=t;}
 FVector GetRelativeLocation()const{return current.pos;}
 FVector GetComponentLocation()const{auto p=current.pos;for(auto* a=parent;a;a=a->parent)p=a->current.TransformPosition(p);return p;}
 FTransform GetRelativeTransform()const{return current;}
 int GetNumMaterials()const{return 1;}
 int GetUniqueID()const{return id;}
 auto* GetMaterial(int){return &mat;}
 void SetMaterial(int,UMaterialInstanceDynamic*){}
 int GetBoneIndex(FName){return 1;}
 FTransform GetSocketTransform(const FName& name,int){
  FVector p{};
  if(!joint(id,*name,&p.X)){
   if(name=="hand_L"||name=="hand_R")p={43,name=="hand_L"?-11.:11.,101};
   else p={0,0,119};
  }
  return FTransform({},p);
 }
 void UpdateMeshSection(int,const TArray<FVector>& p,const TArray<FVector>& n,const TArray<FVector2D>& a,const TArray<FVector2D>& b,int,int,const TArray<FColor>& c,int){deliver(id,p,n,a,b,c,{});}
};
using UProceduralMeshComponent=USceneComponent;
using USkeletalMeshComponent=USceneComponent;
using UPrimitiveComponent=USceneComponent;
using UShiftTravelMesh=USceneComponent;
using UStaticMeshComponent=USceneComponent;
struct AShiftDirector;
struct WorldTime{float dt=0,time=0;float GetDeltaSeconds()const{return dt;}float GetTimeSeconds()const{return time;}} world;
struct AShiftScenery{
 AShiftDirector* Dir=nullptr;int SceneKey=-1;
 TMap<FName,Ptr<USceneComponent>> Parts,Performers;
 TMap<FName,Ptr<UTexture>> Papers;
 TMap<FName,float> Times;TMap<FName,FVector> Homes;
 std::deque<USceneComponent> Scene;
 USceneComponent* DeskEye=nullptr;
 UTexture* DeskLayer=nullptr;
 TArray<int> DeskOffscreen,DeskFill;
 UMaterialInstanceDynamic pigment{0};
 Ptr<UMaterialInstanceDynamic> InkPass=&pigment;
 FVector Studio=FVector::ZeroVector;
 void* EchoRoot=this;
 WorldTime* GetWorld(){return &world;}
 void DeskSpill(bool){}
 USceneComponent* Finch=nullptr;
 int HarborStrip=-1;
 FRandomStream HarborPattern{417};
 bool plate=false;
 double flightTime=0;
 void Flight(float);
 void PrepareEnding();
 void FocusCamera(FVector eye,FVector target,float f=58){
  auto a=(target-eye).Rotation();
  lens(0,eye.X,eye.Y,eye.Z,a.Pitch,a.Yaw,a.Roll,f);
 }
 USceneComponent* Add(const FName& name,FVector pos,FRotator rot,USceneComponent* parent,const char* kind,const char* shape="",FVector size={},int hue=0,float glow=0){
  auto& c=Scene.emplace_back();
  c.mat.id=c.id=Scene.size();c.parent=parent;c.rest=c.current=FTransform(rot,pos);
  if(!name.empty())Parts.Add(name,&c);
  node(c.id,parent?parent->id:0,*name,plate?"album":kind,shape,size.X,size.Y,size.Z,hue,glow);
  return &c;
 }
 USceneComponent* Root(FName n,FVector p,FRotator r={},USceneComponent* parent=nullptr){return Add(n,p,r,parent,"root");}
 USceneComponent* Piece(FName n,FName shape,FVector p,FVector size,uint32 h,FRotator r={},USceneComponent* parent=nullptr,float glow=0){return Add(n,p,r,parent,"piece",*shape,size,h,glow);}
 USceneComponent* ActorBody(FName n,const FString& file,FVector p,FRotator r,USceneComponent* parent=nullptr){
  auto* c=Add(n,p,r,parent,"actor",*file);Performers.Add(n,c);return c;
 }
 void Perform(FName name,FName action,float time,float rate=1,bool loop=true){
  if(auto* c=Performers.FindRef(name).Get())clip(c->id,*action,time*rate,loop);
 }
 void Pose(FName name,FVector d,FRotator r={},FVector size=FVector::OneVector){
  if(auto* c=Parts.FindRef(name).Get()){
   auto& m=c->current;const auto& orig=c->rest;
   m.pos=orig.pos+d;m.scale=orig.scale*size;m.angles=orig.angles+r;
   m.m=r.basis();for(auto& a:m.m)a=orig.TransformVectorNoScale(a);
  }
 }
 void Hide(FName n,bool b){if(auto* c=Parts.FindRef(n).Get())c->hidden=b;}
 // This stream uses column vectors. Position is always relative to the parent.
 TArray<float> buffer;
 void flush(){
  if(DeskEye){
    auto& l=DeskEye->current;auto a=l.angles;
    lens(1,l.pos.X,l.pos.Y,l.pos.Z,a.Pitch,a.Yaw,a.Roll,DeskEye->FOVAngle);
  }
  buffer.SetNum((int(Scene.size())+1)*16);
  for(auto& c:Scene){
   auto& a=c.current;auto* dst=&buffer[c.id*16];
   for(int j=0;j<3;j++){auto b=a.m[j]*a.scale[j];dst[4*j]=b.X;dst[4*j+1]=b.Y;dst[4*j+2]=b.Z;dst[4*j+3]=0;}
   dst[12]=a.pos.X;dst[13]=a.pos.Y;dst[14]=a.pos.Z;dst[15]=(c.hidden||a.scale.SizeSquared()<1.e-9)?0:1;
  }
 }
};
enum class EPage{Main,Play};
enum class ESoundBus{FX,Ambience};
enum class EMouseCursor{Default,None};
struct Viewpoint{
 FVector eye;FRotator dir;double fov=70;
 EMouseCursor CurrentMouseCursor=EMouseCursor::Default;
 bool PlayerCameraManager=true;
 void GetViewportSize(int& x,int& y){x=1600;y=900;}
 bool DeprojectScreenPositionToWorld(double x,double y,FVector& p,FVector& d){
  double t=tan(fov*UE_PI/360.)/800.;
  p=eye;d=dir.RotateVector({1,(x-800)*t,(450-y)*t});return true;
 }
 FVector2D project(FVector p)const{
  auto a=dir.UnrotateVector(p-eye);if(a.X<=0)return {-8000,-8000};
  double k=800./(tan(fov*UE_PI/360.)*a.X);return {800.+k*a.Y,450.-k*a.Z};
 }
} view;
struct FShiftDraw{
 FVector2D Project(FVector p)const{return view.project(p);}
 FLinearColor Ink(uint32 c,float a)const{return FLinearColor::FromSRGBColor({uint8(c>>16),uint8(c>>8),uint8(c),uint8(a*255)});}
 bool Region(int code,double x,double y,double w,double h);
 void Cue(FString s,double x,double y,double r,bool focus=false,float a=1.){overlay(1,*s,x,y,r,focus,0,a,0,0);}
 void Line(FString s,double x,double y,double f,float a=1,double w=800){overlay(2,*s,x,y,f,w,0,a,0,0);}
 void Rule(double x,double y,double xx,double yy,int c,double line=1,double a=1){overlay(3,nullptr,x,y,xx,yy,c,a,line,0);}
 void Oval(double x,double y,double w,double h,int c,double a=1){overlay(4,nullptr,x,y,w,h,c,a,0,0);}
 void Haze(double x,double y,double w,double h,double a,int c){overlay(5,nullptr,x,y,w,h,c,a,0,0);}
 void Word(FString s,double x,double y,double sz,uint32 col,int center=0,bool strong=false,double a=1.){overlay(6,*s,x,y,sz,center,col,a,strong,0);}
 void Box(double x,double y,double w,double h,int c,double a=1){overlay(7,nullptr,x,y,w,h,c,a,0,0);}
 void Rect(double x,double y,double w,double h,double r,int c,double a=1){overlay(7,nullptr,x,y,w,h,c,a,r,0);}
 void Poly(const TArray<FVector2D>& points,int c,float alpha=1.f){polygon(&points[0].X,points.Num(),c,alpha);}
 void Bird(double x,double y,double size,double t,int c,int h){overlay(8,nullptr,x,y,size,t,c,1,h,0);}
 void Dot(double x,double y,double r,int c,double a=1){Oval(x,y,r,r,c,a);}
};
struct UShiftFlow {float WorkArea=1,EdgeSoftness=.181,EdgeWarp=.098,RecoveryRate=4.95,RetreatRate=7.8,ExplorationSeconds=11.2;};
template<class T> T*GetDefault(){static T obj;return &obj;}
namespace OfficeBP{
 inline double Smooth(double t){return FMath::SmoothStep(0.,1.,t);}
}
struct Options{bool Assist=false,Gentle=false,Large=false,Subtitles=true;float Sensitivity=1;} options;
