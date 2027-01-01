#pragma once
#include "ShiftStudy.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "ProceduralMeshComponent.h"

// Authored in centimetres. One material for distant towers, paper edges,
// visible forms, mechanical parts, the night sky and the courier.
namespace OfficePress
{
using namespace OfficeSet;
using V2=FVector2D;
constexpr uint32 Cotton=0xfff8e9, Pure=0xffffff, Jade=0x189782, Fog=0x84a8c5, Enamel=0x204bb1, Ruby=0xe53248, Dusk=0x55395e, Gold=0xffbe20, Ink=0x1e263b;
inline uint32 Cover(int J)
{
    static const uint32 C[]={0x326fc7,0xff8e16,0xd7374d,0x05877e,0xe73973,0x214990,0xffae24,0xce384d,0x416b92,0x288ac0,0xed6531,0x674980};
    return C[(J%12+12)%12];
}
inline V Radial(double U){return {FMath::Cos(U),FMath::Sin(U),0};}
inline V AtZ(double Z0){return {0,0,Z0};}
inline V About(double U,double R,double Z0){return R*Radial(U)+AtZ(Z0);}
inline uint32 Mix(uint32 A,uint32 B,float T)
{
    auto C=FMath::Lerp(Linear(A),Linear(B),T).ToFColorSRGB();
    return (C.R<<16)+(C.G<<8)+C.B;
}
struct Batch
{
    TArray<V> Vert,Norm;
    TArray<int> Tri;
    TArray<V2> Print,Surface;
    TArray<FColor> Tones;
    FTransform Frame=FTransform::Identity;
    float Ambient=1;
    float Family=0;
    void Local(V Origin,Rot Angles=Rot::ZeroRotator,V Size=V::OneVector){Frame=FTransform(Angles,Origin,Size);}
    void Finish(AShiftScenery& S,FName Name=NAME_None,USceneComponent* Parent=nullptr,V Where=V::ZeroVector,Rot Facing=Rot::ZeroRotator);
    void Face(V A,V B,V C,V D,uint32 Color,int Tile=0,float Gain=1,float Mode=-1,V2 A0=V2(0,0),V2 D0=V2(1,1));
    void Triangle(V A,V B,V C,uint32 Color,float Gain=1,float Mode=-1);
    void Block(V Center,V Size,uint32 Color,int Top=0,int Side=0,float Gain=1);
    void Slate(V Center,double Width,double Height,int Tile,uint32 Tone=Pure,float Gain=1);
    void Tube(V A,V B,double Base,double Tip,uint32 Color,float Mode=-1,int N=12,bool Caps=true);
    void Ellipse(V Center,V Size,uint32 Color,float Mode=-1,int Side=14,int Rows=8);
    void Loop(V Center,double Major,double Small,uint32 Color,int Count=32,float Mode=-1);
    void Line(V A,V B,double R,uint32 Color,float Mode=-1){Tube(A,B,R,R,Color,Mode);}
    void Volume(V Base,V Size,int Jacket,int Detail=2,double Curve=.04,int Paper=0);
    void Pen(V A,V B,double R,uint32 Color,int Type=0);
    void Clip(V At,double Unit,uint32 Color);
    void Label(V Where,double Width,double Height,int Tile,uint32 Col);
    void Sheet(V Base,double Depth,double Width,int Tile,double Camber=12,uint32 Dye=Pure,int N=6);
    void Sky(double Radius=36000);
    void Dial(V Origin,double Radius,int Tile,uint32 Dye=Cotton,int Steps=56);
    void Watch(V Base,double Unit=1);
    void Stamp(V Base,double Scale,uint32 Tone=Ruby,int Seal=33);
    void WorkKey(V Base,double Width,double Height,int Id,uint32 Dye=Milk);
    void Dossier(V Base,double Depth,double Width,double Height,uint32 Dye,int Id);
};
void StartInk(AShiftScenery& S);
void Grade(AShiftScenery& S,V Person,float H,float Height,V Sun,float Density=1);
}
