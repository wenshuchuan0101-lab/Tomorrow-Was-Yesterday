#include "ShiftForms.h"
#include "ShiftPuzzle.h"
#include "ProceduralMeshComponent.h"
#define Z(x) FString(TEXT(x))
namespace OfficeForms
{
using ShiftPuzzle::Conduit;
namespace
{
constexpr uint32 Porcelain=0xcc7739,Cool=0x2e5166;
constexpr uint32 Body[]={0x9e3249,0xa73875,0x664787};
constexpr uint32 Mark[]={0xffc986,0xf9e5b4,0x61dada};
const Rot Vertical(0,-90,90);
FName Pod(int I,int J){return K(TEXT("TubeMessage"),I,J);}
V Throat(int I,int K0)
{
    const V Arc[]={
        {223.+I*8,540,114},{224.+I*8,519,183},{195.+I*15,530,255},{189.+I*19,417,297},
        {134.+I*18,179,293},{80.+I*20,-29,311},{32.+I*20,-180,300},
        {30.+I*19,-244,302},{-63.+I*14,-387,292},{-56.+I*23,-596,220}};
    return Arc[FMath::Clamp(K0,0,int(UE_ARRAY_COUNT(Arc))-1)];
}
V EnvelopePosition(int I,float L)
{
    int J=FMath::Min(int(L*9),8);
    double U=L*9-J;
    V A=Throat(I,J-1),B=Throat(I,J),C=Throat(I,J+1),D=Throat(I,J+2);
    return .5*(2*B+(C-A)*U+(2*A-5*B+4*C-D)*U*U+(3*B-3*C+D-A)*U*U*U);
}
void Carriage(AShiftScenery& S,int J)
{
    const V Center=J?V(-749,351,112):V(-9,-570,115);
    auto* Base=S.Root(K(TEXT("TelexLine"),J),Center,Rot(0,J?0:90,0));
    if(!J)
    {
        // A continuous-fed printer with a slotted collection tray. The original
        // office printer remains inside its living casing.
        S.Piece(NAME_None,"Tablet",{-16,0,0},{10,128,121},Wine,{},Base,.075f);
        for(int Side:{-1,1})
        {
            S.Piece(NAME_None,"Loaf",{-8,59.*Side,0},{14,10,116},Cherry,{},Base,.14f);
            S.Piece(NAME_None,"Roll",{-1,60.*Side,-5},{3.7,3.7,94},Porcelain,{},Base,.27f);
            for(int k=0;k<5;k++)
            {
                S.Piece(NAME_None,"Tablet",{.8,60.*Side,-39.+k*18},{2.8,11.5,4.45},Iron,{},Base,.25f);
                S.Piece(NAME_None,"Disk",{2.68,60.*Side,-39.+k*18},{3,3,.6},Butter,Rot(-90,0,0),Base,.41f);
            }
        }
        for(int k=0;k<14;k++)S.Piece(NAME_None,"Roll",{-10.,-52.+8*k,9.},{4.1,4.1,74.},k%2?0x3e2245:0x57224d,{},Base,.1f);
        for(int i=0;i<3;i++)
        {
            auto* Slip=S.Root(K(TEXT("Spool"),i),V(-6,37.*(1-i),-43),Rot(0,0,0),Base);
            S.Piece(NAME_None,"Tablet",{0,0,0},{7.,33.,31.},Iron,{},Slip,.09f);
            S.Piece(NAME_None,"Tablet",{3.6,0,-4.1},{5.,29.,13.},Cool,{},Slip,.17f);
            S.Piece(NAME_None,"Sheet",{6.3,0,-3.8},{.92,26.3,6.6},Wine,{},Slip,.27f);
            for(int k=0;k<3;k++)S.Piece(NAME_None,"Roll",{7.55,0.,-10.+k*2},{1.28,28,1.68},Porcelain,Rot(0,0,90),Slip,.24f);
            S.Piece(NAME_None,"Roll",{7.01,0.,-1.},{2.12,28,2.73},Butter,Rot(0,0,90),Slip,.28f);
            for(int side:{-1,1})S.Piece(NAME_None,"Egg",{7.,16.1*side,-4.1},{4.,3.17,3.17},Mark[i],{},Slip,.42f);
        }
        S.Piece(NAME_None,"Tablet",{1.,0.,-57.},{20,122,6},Heel,{},Base,.16f);
        S.Piece(NAME_None,"Tablet",{11.,0.,-53.6},{3,115,4.5},Porcelain,{},Base,.22f);
    }
    for(int i=0;i<3;i++)
    {
        double Span=J?39.:37.;
        double Y=(1-i)*Span;
        S.Piece(NAME_None,"Loaf",{-8.,Y,-7.},{16,35.,57.},Body[i],Rot(4.,0,0),Base,.07f);
        for(int side:{-1,1})S.Flex(NAME_None,{{-2,Y+side*7,21},{2,Y+side*18,17},{-4,Y+side*18,-2},
            {1,Y+side*16,-24},{-2,Y+side*7,-31}},1.48f,Mark[i],.175f,.2f,0,Base);
        V Rest=J?V(9,Y,-27):V(2,Y,-46.52);
        auto* Paper=S.Root(K(TEXT("PulseTape"),J,i),Rest,Rot::ZeroRotator,Base);
        S.Piece(NAME_None,"Sheet",{0,0,0},{1.28,21,13.4},Butter,Rot::ZeroRotator,Paper,.49f);
        PrintFlat(Printed(S,NAME_None,Paper,{.72,0,0},Vertical),Heading(J?5:i+1),20.,9.);
    }
}
}
void InstallReeds(AShiftScenery& S,USceneComponent* Root,FName Reed,int I)
{
    auto* Rim=S.Root(Key(Reed,TEXT("Voice")),V(14.5,0,15.5),Vertical,Root);
    S.Piece(NAME_None,"Disk",{0,0,0},{13.45,13.45,3.1},Heel,{},Rim,.17f);
    S.Piece(Key(Reed,TEXT("Wire")),"Ring",{0,0,1.7},{13.67,13.67,1.3},Mark[I],{},Rim,.37f);
    PrintDial(Printed(S,NAME_None,Rim,{0,0,2.58}),KeyArt(I),5.63);
    if(Reed==K(TEXT("Reed"),0,I))
    {
        for(int j=0;j<3;j++)
        {
            auto* Letter=S.Root(Pod(I,j),{});
            S.Piece(NAME_None,"Roll",{0,0,0},{14.55,14.55,29.51},0xf7b863,{},Letter,.42f);
            S.Piece(NAME_None,"Roll",{0,0,0},{15.41,15.41,16.65},Milk,{},Letter,.56f);
            for(int k:{-1,1})S.Piece(NAME_None,"Disk",{0,0,9.9*k},{16.2,16.2,3.},Body[I],{},Letter,.29f);
            S.Piece(NAME_None,"Disk",{0,0,-14.1},{14,14,4.},Mark[I],{},Letter,.76f);
            S.Hide(Pod(I,j),true);
        }
    }
    if(I==2)Carriage(S,Reed==K(TEXT("Reed"),0,I)?0:1);
}
void Valves(AShiftScenery& S,float Dt)
{
    AShiftDirector& G=*S.Dir;
    const bool Flow=G.Current==EShift::Duct||
        (G.Current==EShift::Mouth&&G.R.Part>0);
    bool Enabled=G.R.SceneAction==13||G.R.SceneAction==23;
    bool Rev=G.Current==EShift::Reverse;
    float BeatPhase=G.R.Phase/.75f;
    int Part=FMath::Clamp(G.R.Part,0,3);
    bool Active=Enabled&&(G.Current==EShift::Duct||Rev);
    int Beat=FMath::FloorToInt(BeatPhase);
    const bool Receiving=Beat>=0&&Beat<3+Part;
    int Hit=Receiving?Conduit(Part,Beat):int(G.LastPress);
    float HitV=Receiving?InOut(Frac(BeatPhase),0,.17f,.66f,.97f):FMath::Clamp(G.HitTime/.36f,0.f,1.f);
    int Hint=G.Settings->Assist||S.Times.FindRef("TraceCode")>0?Conduit(Part,Rev?2+Part-G.R.Score:G.R.Score):-1;
    bool Visible=Active&&!Receiving&&BeatPhase>=3+Part+.45f;
    if(Visible)S.Times.FindOrAdd("TraceCode")=FMath::Max(0.f,S.Times.FindRef("TraceCode")-Dt);
    for(int i=0;i<3;i++)
    {
        for(int j=0;j<3;j++)
        {
            auto Id=Pod(i,j);
            bool Seen=Flow&&(G.Current==EShift::Duct||i==1);
            S.Hide(Id,!Seen);
            if(!Seen)continue;
            float L=Frac(.092f*G.Clock+j/3.f+i*.164f);
            V Here=EnvelopePosition(i,L);
            auto Angle=FRotationMatrix::MakeFromZ(EnvelopePosition(i,L+.001f)-Here).Rotator();
            S.Pose(Id,Here,Angle,Same(.004+.93*InOut(L,.005f,.07f,.937f,.998f)));
        }
        for(int j=0;j<2;j++)
        {
            bool On=Active&&(Rev?1:0)==j;
            float Rising=On&&Hit==i?HitV:0;
            const bool Note=On&&Visible&&(Hint==i||G.Hover==i);
            FName Reed=K(TEXT("Reed"),j,i);
            S.Tint(Key(Reed,TEXT("Wire")),Rising>.23f?Milk:Note?Butter:Mark[i],Rising>.23f?1.52f:Note?.94f:.41f);
            S.Pose(Key(Reed,TEXT("Voice")),{2*Rising,0,1.42*Rising},Rot(0,7*Rising,0),Same(1+.064*Rising));
            FName Strip=K(TEXT("PulseTape"),j,i);
            float& Dt0=S.Times.FindOrAdd(Strip);
            Dt0=FMath::FInterpTo(Dt0,Rising,Dt,12.f);
            S.Hide(Strip,Dt0<.02f||!On);
            if(Dt0>.02f)S.Pose(Strip,{Dt0*11,0,-4*Dt0},Rot(-53*Dt0,0,0),{.2+.8*Dt0,1.,Dt0});
        }
    }
}
}
#undef Z
