#pragma once
#include "ShiftStationery.h"

namespace Margins
{
using namespace OfficePress;
// T_Margins shares drawings between the office exhibits and their manipulable
// close-ups. 16 and 17 are half tiles; 18..21 are the four square transfers.
struct Print : Batch
{
    static V2 Page(int Id,double U,double Q)
    {
        int Slot=Id<16?Id:Id<18?11:12;
        double W=1024,H=1024,X=(Slot%4)*1024,Y=(Slot/4)*1024;
        if(Id>=16&&Id<18){H=512;Y+=512*(Id-16);}
        if(Id>=18){H=W=512;X+=512*((Id-18)%2);Y+=512*((Id-18)/2);}
        return V2(X+7+(W-14)*U,Y+7+(H-14)*Q)/4096.;
    }
    void Draw(V A,V B,V C,V D,int Id,V2 U=V2(0,0),V2 R=V2(1,1),float Style=1)
    {
        int J=PrintIndex();
        Face(A,B,C,D,Pure,0,1,Style);
        Batch::Print[J]=Page(Id,U.X,U.Y);Batch::Print[J+1]=Page(Id,R.X,U.Y);
        Batch::Print[J+2]=Page(Id,R.X,R.Y);Batch::Print[J+3]=Page(Id,U.X,R.Y);
    }
    int32 PrintIndex()const{return Batch::Print.Num();}
    void Panel(V Center,V Right,V Top,int Id,float Style=1)
    {
        Draw(Center-Right+Top,Center+Right+Top,Center+Right-Top,Center-Right-Top,Id,{0,0},{1,1},Style);
    }
    void Flat(V P,double W,double H,int Id,float Style=1)
    {Panel(P,V(0,W*.5,0),V(H*.5,0,0),Id,Style);}
    void Portrait(V P,V Right,V Top,int Id,double Radius=1.,int N=56)
    {
        for(int I=0;I<N;I++)
        {
            V A=Radial(I*(UE_DOUBLE_PI*2.)/N)*Radius;
            V B=Radial((I+1)*(UE_DOUBLE_PI*2.)/N)*Radius;
            int J=PrintIndex();
            Triangle(P,P+A.X*Right+A.Y*Top,P+B.X*Right+B.Y*Top,Pure,1,1);
            Batch::Print[J]=Page(Id,.5,.5);
            Batch::Print[J+1]=Page(Id,.5+.5*A.X,.5-.5*A.Y);
            Batch::Print[J+2]=Page(Id,.5+.5*B.X,.5-.5*B.Y);
        }
    }
    void Journal(AShiftScenery& S,float Bright=.45f);
    void Soft(V P,V Size,double Radius,uint32 Pigment,float Style=0);
    void Handle(V Start,V Across,V Up,double R,uint32 Tone);
    void Ribbed(V P,double R,double H,int Count,uint32 Tone);
};
constexpr uint32 Sky=0x59b9d8, Lagoon=0x168889, Honey=0xf5a947, Amber=0xf88735, Biscuit=0xffe6b4, JadeBlue=0x205975;
void BuildOffice(AShiftScenery& S);
void AnimateOffice(AShiftScenery& S);
}
