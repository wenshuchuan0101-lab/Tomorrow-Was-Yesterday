#include "ShiftForms.h"
#include "ProceduralMeshComponent.h"
#include "Kismet/GameplayStatics.h"
#define Z(x) FString(TEXT(x))

namespace OfficeForms
{
namespace
{
constexpr int Stock[]={2,1,3};
constexpr int LatchID=69;
constexpr float PullOut=1.71f;
const uint32 Tendon[]={0x8e69bf,0xd14c82,0xff7552};
const uint32 Enamel[]={0xe0cdf1,0xffbbe5,0xffce6a};
const Rot Bearing(0,-90,65);
V Point(int I){return {734.,462.+28*(1-I),73.};}
FName Disk(int I){return K(TEXT("HoursFace"),I);}
FName Clockwork(int I){return K(TEXT("HoursMechanism"),I);}
FName Item(int I){return K(TEXT("WorkCard"),I);}
float& Value(AShiftScenery& S,const TCHAR* Key0,int I){return S.Times.FindOrAdd(K(Key0,I));}
int Dial(const AShiftDirector& G,int I)
{
    if(G.Current>EShift::Bands)return 0;
    if(G.R.SceneAction==14)return int(FMath::RoundToInt(Stock[I]*(1.f-Blend(G.R.ActionT,.49f+.23f*I,.82f+.23f*I))));
    return Stock[I];
}
bool Released(const AShiftDirector& G)
{
    return (Dial(G,0)|Dial(G,1)|Dial(G,2))==0;
}
float& Held(AShiftScenery& S){return S.Times.FindOrAdd("DrawCards");}
auto* Surface(AShiftScenery& S,int I){return Cast<UProceduralMeshComponent>(S.Parts.FindRef(Disk(I)));}
void Teeth(AShiftScenery& S,USceneComponent* Node,int I)
{
    for(int i=0;i<12;i++)
    {
        const double A=i*UE_TWO_PI/12;
        S.Piece(NAME_None,"Tablet",{FMath::Cos(A)*10.9,FMath::Sin(A)*10.9,.44},{2.57,i%3?2.1:3.78,2.5},
            i%3?Tendon[I]:Butter,Rot(0,i*30,0),Node,.4f);
    }
}
}
void InstallSprings(AShiftScenery& S)
{
    for(int i=0;i<3;i++)
    {
        const V At=Point(i);
        auto* Part=S.Root(Clockwork(i),At,Bearing);
        auto* Wheel=S.Root(K(TEXT("Winder"),i),{},Rot::ZeroRotator,Part);
        S.Piece(NAME_None,"Bladder",{0,.3,-9.5},{24.5,25.4,18.1},Cherry,Rot(9,6,27),Part,.09f);
        S.Piece(NAME_None,"Disk",{0,0,-2.3},{24.,24.,5.3},Heel,Rot::ZeroRotator,Part,.14f);
        Teeth(S,Wheel,i);
        S.Piece(NAME_None,"Disk",{0,0,.13},{20.8,20.8,4.4},Iron,Rot::ZeroRotator,Part,.32f);
        S.Piece(K(TEXT("HourRim"),i),"Ring",{0,0,2.71},{21.88,21.88,1.55},Tendon[i],Rot::ZeroRotator,Part,.21f);
        auto* Face=Printed(S,Disk(i),Part,V(0,0,3.36));
        PrintDial(Face,WheelArt(Stock[i]),9.65);
        Value(S,TEXT("PrintCount"),i)=Stock[i];
        Value(S,TEXT("DialPressure"),i)=Stock[i]/3.f;
        for(int Side:{-1,1})
        {
            S.Piece(NAME_None,"Tablet",{Side*8.,-10,-3.9},{3.9,9,6},Tendon[i],Rot(0,5.*Side,0),Part,.18f);
            S.Piece(NAME_None,"Egg",{Side*8.,-13.8,-1.6},{3.8,4.4,3.7},Enamel[i],Rot::ZeroRotator,Part,.35f);
        }
        auto* Card0=S.Root(Item(i),At,Bearing);
        S.Piece(NAME_None,"Tablet",{0,0,-.69},{15.21,17.9,1.44},Enamel[i],Rot::ZeroRotator,Card0,.52f);
        PrintFlat(Printed(S,NAME_None,Card0,{0,0,.13}),PunchCard(i),14.4,16.87);
        S.Hide(Item(i),true);
    }
    for(int i=0;i<2;i++)
    {
        V A=Point(i),B=Point(i+1);
        S.Flex(K(TEXT("Linkage"),i),{A+V(-2,0,2),A+V(-3,-12,6),B+V(-4,13,6),B+V(-2,0,2)},1.89f,Heel,.13f);
    }
}
void Springs(AShiftScenery& S,float Dt,float Breath)
{
    AShiftDirector& G=*S.Dir;
    float T=G.Clock;
    const bool Active=G.R.SceneAction==14;
    const bool Done=Released(G);
    const bool Won=G.Current>EShift::Bands;
    float Age=Active?FMath::Max(0.f,G.R.ActionT-1.02f):0.f;
    float Opening=Active?Blend(G.R.ActionT,1.58f,2.51f):0.f;
    V Axes[3];
    int Lit=Active?FMath::Clamp(int((G.R.ActionT-.49f)/.23f),0,2):-1;
    for(int i=0;i<3;i++)
    {
        float& Load=Value(S,TEXT("DialPressure"),i);
        int L=Dial(G,i);
        Load=FMath::FInterpTo(Load,float(L)/3.f,Dt,6.57f);
        float& Spin=Value(S,TEXT("Travelled"),i);
        float& Goal=Value(S,TEXT("DialGoal"),i);
        Goal=(Stock[i]-L)*78.f;
        Spin=FMath::FInterpTo(Spin,Goal,Dt,12.f);
        float Bump=FMath::Clamp(FMath::Abs(Goal-Spin)/74.f,0.f,1.f);
        V At=Point(i);
        float Z=Load*15-8 + 1.34*Breath - (Won?13:0);
        float Shift=Wave(T*1.63f+i)*(G.Settings->Gentle?.48f:1.6f)-Bump*2.7f;
        V Where=At+V(Shift,0,Z);
        Axes[i]=Where;
        float& PrintCount=Value(S,TEXT("PrintCount"),i);
        if(int(PrintCount)!=L&&Bump<.38f)
        {
            PrintDial(Surface(S,i),WheelArt(L),9.65);
            PrintCount=L;
        }
        S.Pose(Clockwork(i),V(Shift,0,Z),Rot(0,3.1*Wave(T+i),0),Same(1+.034*Bump));
        S.Pose(K(TEXT("Winder"),i),{},Rot(0,Spin,0));
        S.Pose(Disk(i),V(0,0,Bump),Rot(0,(Spin-Goal)*.41,0),{1,1.-.28*Bump,1});
        S.Tint(K(TEXT("HourRim"),i),L==0?Mint:Lit==i?Butter:Tendon[i],
            Lit==i?1.2f:Lit>=0&&FMath::Abs(Lit-i)==1?.79f:L==0?.87f:.39f);
        double Span=18+17*(1-Load);
        S.Flex(K(TEXT("Band"),i),{{645,At.Y,71},{673,At.Y,77+Load*8},{703,At.Y,95.+Load*13},
            Where+V(-15,0,Span*.61),Where+V(-6,0,0),Where+V(-21,0,-Span*.84),{685,At.Y,28},{645,At.Y,42}},
            2.86f,Tendon[i],.17f,.31f+Bump*.62f,T*.68f+i*.25f);
        float Raise=Blend(Age,.14f+.16f*i,.78f+.16f*i);
        float Pick=Blend(Opening,.014f+.17f*i,.56f+.17f*i);
        S.Hide(Item(i),Raise<.017f||Pick>.994f);
        if(Raise>.015f)
        {
            double Up=-3+Raise*30+Wave(1.39*T+i)*.74-11*Pick*Pick;
            V P(Shift+5+Pick*48,0,Z+Up+2*i);
            P.Y+=Pick*(462-At.Y)*.93;
            S.Pose(Item(i),P,Rot(0,(i-1)*(3.2+Pick*8),Raise*16-12*Pick),{1.-.52*Pick,.05+.95*Raise-.56*Pick,1});
        }
    }
    for(int i=0;i<2;i++)
    {
        V A=Axes[i],B=Axes[i+1];
        float Energy=G.HitTime>0&&!Done&&FMath::Abs(G.LastPress-i-.5)<.7?G.HitTime*2:0;
        S.Flex(K(TEXT("Linkage"),i),{A+V(-3,0,2),A+V(-4,-11,8+2*Breath),B+V(-4,12,7),B+V(-2,0,2)},1.95f,
            Lit==i||Lit==i+1?Enamel[i]:Cherry,.23f,.37f+Energy,T*1.43f);
    }
}
}
#undef Z
