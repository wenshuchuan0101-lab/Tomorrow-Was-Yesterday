#pragma once
#include "ShiftLateCoin.h"

namespace Notebook::Late
{
// Brass rails, bent pages and lathed ceramics share the same stock sizes.
// The pivot of a walkable component is always on its *upper* surface.
struct Craft final:Joinery
{
    void Ellipse(V O,V D,uint32 Hue,float Material=-1,int Pieces=14,int Rows=8);
    void Trim(V Origin,V Dimensions,double Corner,double Radius,uint32 Hue,float Material=BrassEdge);
    void Spin(V Origin,std::initializer_list<V2> Section,uint32 Hue,float Material,int Count=32);
    void Capsule(V A,V B,double R,uint32 Tone,float Material=Matte);
    void Daisy(V P,double R,uint32 Tone=Pearl);
    void Blade(V Start,V End,double Width,double Arch,uint32 Tone,double RollAngle=0.,int Steps=12,bool LeafVeins=true);
    void Vine(V A,V B,V C,V D,double Radius,int Count,uint32 Hue=ShadeLeaf,double Scale=1.);
    void Stack(V BookTop,V Size,uint32 Tone,int Seed=0);
    void AirFinish(AShiftScenery& S,FName Name,USceneComponent* Root=nullptr,V Origin=V::ZeroVector,Rot Angle=Rot::ZeroRotator);
    void Glass(V A,V B,V C,V D,double L=0.,double T=0.,double R=1.,double U0=1.);
    UMaterialInstanceDynamic* Glaze(AShiftScenery& S,FName Name,V At,Rot Angle,bool Monitor0,USceneComponent* Root=nullptr);
    UMaterialInstanceDynamic* Glow(AShiftScenery& S,FName Name,V At,V2 Size,uint32 Tint,float Power,float Alpha,USceneComponent* Root=nullptr);
    void File(V At,V Size,uint32 Hue,bool Fold=true);
};
inline UMaterialInstanceDynamic* DyeOf(AShiftScenery& S,FName Name)
{
    auto* Part=Cast<UPrimitiveComponent>(S.Parts.FindRef(Name).Get());
    return Part?Cast<UMaterialInstanceDynamic>(Part->GetMaterial(0)):nullptr;
}
inline void Param(UMaterialInstanceDynamic* Mat,FName Name,V Vec)
{
    if(Mat)Mat->SetVectorParameterValue(Name,FLinearColor(Vec.X,Vec.Y,Vec.Z));
}
inline V Curve(V A,V B,V C,V D,double t){return FMath::Lerp(Quad(A,B,C,t),Quad(B,C,D,t),t);}
inline double ReadTime(AShiftScenery& S,FName Name,double t,bool Build)
{
    double Dt=Build||!S.Times.Contains(Name)?0.:FMath::Clamp(t-double(S.Times.FindRef(Name)),0.,.15);
    S.Times.Add(Name,t);return Dt;
}
inline V Trace(AShiftScenery& S,const TCHAR* Prefix,V Target,bool Snap,double Ease0)
{
    V P;
    for(int i=0;i<3;++i)
    {
        FName Key=Id(Prefix,i);
        auto& X=S.Times.FindOrAdd(Key,Target[i]);
        P[i]=X=Snap?Target[i]:LerpD(X,Target[i],Ease0);
    }
    return P;
}
void Handholds(Craft& b,V Lip,double Rise,bool Vine);
void WriteKeys(Book& B);
void KeysTick(Book& B);
void SecondShore(Book& B);
void Pencils(Book& B);
void PressSet(Book& B);
void Bindings(Book& B,bool Build);
void Canal(Book& B);
void SailClock(Book& B);
void PaperSky(Book& B,bool Build);
void WakeCloud(Book& B,bool Build);
void MoonWindow(Book& B);
}
