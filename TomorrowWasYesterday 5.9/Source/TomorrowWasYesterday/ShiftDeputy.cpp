#include "ShiftForms.h"
#include "ProceduralMeshComponent.h"
#include "Materials/MaterialInterface.h"

namespace OfficeSet
{
UStaticMeshComponent* Ceramic(AShiftScenery&,FName,const TCHAR*,V,Rot,USceneComponent*,float,float,const TCHAR*);
}
// The final service counter. The building insists on filling in the signature
// box itself. Every animation time is a point on the story clock so stopping
// in the middle of the sequence, then restoring the slot, never restarts it.
namespace OfficeForms
{
namespace
{
constexpr uint32 Plum=0x49233f,Ink=0x24304e,Lining=0x663553,Brass=0xe49b6d;
constexpr float Down=14.55f,EndContact=14.74f;
const Block Ticket={0,0,1024,448},Statement={1024,0,1024,592};
const Block DeputySeal={1024,592,432,432},Verdict={1456,592,592,432};
const Rot Face(0,180,90),Top(0,180,0);
V Axle(int I)
{
    const double Along=3.5-I;
    return {-448.+Along*28.3,302.+Along*Along*1.52,281.};
}
UProceduralMeshComponent* Print(AShiftScenery& S,FName ID,USceneComponent* Parent,V At,Rot A)
{
    auto* Page=Printed(S,ID,Parent,At,A);
    Page->SetMaterial(0,LoadObject<UMaterialInterface>(nullptr,TEXT("/Game/NightShift/Press/M_Deputy.M_Deputy")));
    return Page;
}
void OverlayPaper(AShiftScenery& S,FName ID,const Block& Page,V At,Rot R,double W,double H,USceneComponent* Parent=nullptr)
{
    PrintFlat(Print(S,ID,Parent,At,R),Page,W,H);
}
// A sheet winds onto a spindle, with a short curled lip. Keep the printing
// the same size while it is taken up, including the moment it clears her eyes.
void QueueSheet(AShiftScenery& S,int I,float Raised,float Phase,float Speed)
{
    FName ID=K(TEXT("VisitorTape"),I);
    auto* P=Cast<UProceduralMeshComponent>(S.Parts.FindRef(ID));
    if(!P)return;
    constexpr int N=22;
    constexpr double H=105.;
    double Length=180.-Raised;
    const Block Art={256*I,1024,256,1024};
    TArray<V> Points,Normals;TArray<FVector2D> UV;TArray<int> Index;
    for(int j=0;j<=N*2;j++)
    {
        // Two pieces allow the perforation between tickets to run off the reel.
        int K0=j<=N?0:1;
        int Row=j-K0*N;
        double F=double(Row)/N;
        double Full=FMath::Min(H,Length);
        double Run=K0==1?FMath::Max(0.,Length-Full):Full;
        double At=F*Run+(K0==1?Full:0.);
        double Q=At/Length;
        double Bow=FMath::Sin(Q*UE_PI);
        double Curl=FMath::Exp(-At/9.);
        double D=1.35*Bow*Wave(Phase+float(Q)*3)+4.3*Curl+Speed*8.*Bow*Wave(Phase-float(Q)*2.7f);
        double V0=1.-F*Run/H;
        for(int k=0;k<2;k++)
        {
            const double Side=k?1.:-1.;
            Points.Add({-Side*13.79+.23*Wave(Phase)*Bow,D+.18*Side*Bow+Q*Side*.71,At+.29*Side*Wave(Phase+1.4f)*Bow});
            Normals.Add(V(0,-1,-.42*Curl).GetSafeNormal());
            UV.Add(Art.Sample(k,V0));
        }
        if(Row>0)
        {
            int A=Points.Num()-4;Index.Append({A,A+2,A+1,A+1,A+2,A+3});
        }
        if(j==N) // insert the top half with a fresh UV origin at the perforation
        {
            for(int k=0;k<2;k++)
            {
                Points.Add(V(Points[2*N+k]));Normals.Add(V(Normals[2*N+k]));UV.Add(Art.Sample(k,1.));
            }
        }
    }
    TArray<FColor> White;White.Init(FColor::White,Points.Num());
    if(!P->GetProcMeshSection(0))P->CreateMeshSection(0,Points,Index,Normals,UV,White,{},false);
    else P->UpdateMeshSection(0,Points,Normals,UV,White,{});
    V Bottom(0,0,Raised);
    S.Pose(ID,Bottom);
    S.Pose(K(TEXT("VisitorRung"),I),Bottom+V(0,4.3,0));
    S.Pose(K(TEXT("VisitorSpindle"),I),V::ZeroVector,Rot(0,0,-Raised*11.6f));
}

void CeilingBank(AShiftScenery& S)
{
    for(int I=0;I<8;++I)
    {
        V Pivot=Axle(I);auto ID=K(TEXT("VisitorTape"),I);
        const Rot A(0,(3.5-I)*5.78,0);
        S.Piece(NAME_None,"Frame",Pivot+V(0,1.4,18),{27.9,18.1,42},Ink,A,nullptr,.16f);
        S.Piece(NAME_None,"Lip",Pivot+V(0,-1.,0),{28,19,16},I%2?0x963757:0x7f335b,A,nullptr,.32f);
        S.Piece(K(TEXT("VisitorSpindle"),I),"Roll",Pivot+V(0,-8,1),{9.2,9.2,22.5},0xb6604c,Rot(90,A.Yaw,0),nullptr,.52f);
        S.Piece(K(TEXT("VisitorLamp"),I),"Disk",Pivot+V(0,-9.75,14.),{5.8,5.8,1.65},Butter,Rot(90,-90,0),nullptr,.56f);
        S.Piece(NAME_None,"Disk",Pivot+V(0,-8.82,14.),{8.5,8.5,1.3},Brass,Rot(90,-90,0),nullptr,.37f);
        auto* Curtain=Print(S,ID,nullptr,Pivot-V(0,0,180),A);
        // A deforming sheet is only a few millimetres thick. Near the eye
        // previous-frame occlusion can hide a whole sheet for one frame.
        Curtain->SetBoundsScale(3.5f);
        Curtain->bUseAsOccluder=false;
        Curtain->UpdateOcclusionBoundsSlack(55.f);
        S.Piece(K(TEXT("VisitorRung"),I),"Frame",Pivot-V(0,0,180),{27.9,1,1.48},I<2||I>=6?Ink:Lining,A,nullptr,.18f);
        QueueSheet(S,I,0,.93f*I,0);
    }
    // Recessed tracks carry the dockets back into the registry.
    for(int I=0;I<8;I++)
    {
        V P=Axle(I);
        S.Flex(NAME_None,{P+V(0,4,9),P+V((I-3.5)*1.85,52.,13),P+V((I-3.5)*2.6,102.,12),V(-447.+(3.5-I)*18,457,278)},3.75f,
                I%2?0xa0405d:0x862e50,.26f,.2f);
    }
}
void Autograph(AShiftScenery& S)
{
    // The existing white pad is the feed stock. It keeps its collider.
    S.Piece(NAME_None,"Frame",{-404,281,79.84},{32.6,21.4,.34},0xc28b79,Rot::ZeroRotator,nullptr,.32f);
    OverlayPaper(S,"TransitForm",Statement,{-404,281,80.08},Top,31.63,20.6);
    PrintDial(Print(S,"OfficeNotary",nullptr,{-412.,279.,80.18},Rot(0,164,0)),DeputySeal,4.77);
    const V Origin(-412.,279.,87.66);
    auto* Press=S.Root("NotarialHammer",Origin);
    OfficeSet::Ceramic(S,"BrassBell",TEXT("ArmatureBell"),V::ZeroVector,{},Press,1.f,69.f,TEXT("Bindings"));
    for(int k=0;k<2;k++)
    {
        auto Cuff=K(TEXT("EnamelCuff"),k);
        OfficeSet::Ceramic(S,Cuff,TEXT("Pledge"),V::ZeroVector,{},nullptr,1.f,72.f,TEXT("Bindings"));
        S.Hide(Cuff,true);
    }
    for(int j=0;j<2;j++)
    {
        const double Sign=j?1.:-1.;
        S.Piece(NAME_None,"Tablet",{-381.,281.+Sign*10.5,85.6},{6,6,16},Plum,Rot::ZeroRotator,nullptr,.32f);
        S.Piece(NAME_None,"Roll",{-381.,281.+Sign*10.5,94.6},{4.77,4.77,15.7},Brass,Rot::ZeroRotator,nullptr,.57f);
    }
    S.Piece(NAME_None,"Tablet",{-381,281,96.7},{10.6,30,9.9},Lining,{},nullptr,.32f);
    S.Piece(NAME_None,"Tablet",{-381,281,84},{11,19,12.4},Ink,{},nullptr,.22f);
    for(int j=0;j<4;j++)S.Piece(NAME_None,"Ruffle",{-381.,272.+6*j,104.},{11,7,16.},j%2?Cherry:0xd9676b,Rot(12,0,0),nullptr,.43f);
    S.Piece(NAME_None,"Disk",{-381,267,97.5},{8.4,8.4,4.19},Brass,Rot(90,-90,0),nullptr,.47f);
    S.Piece("SigningLight","Disk",{-381,264.7,97.5},{5,5,.71},Butter,Rot(90,-90,0),nullptr,.78f);
    S.Piece(NAME_None,"Tablet",{-404,292.,80.2},{36.,4.2,5.37},Ink,{},nullptr,.38f);
    S.Piece(NAME_None,"Roll",{-404,290.8,80.9},{2.85,2.85,32},Brass,Rot(90,0,0),nullptr,.48f);
    // A permanent supply of each one-off request.
    S.Piece(NAME_None,"Frame",{-528,297,78.12},{61.,56.,1.2},Plum,Rot(0,-9,0),nullptr,.23f);
    for(int J=0;J<9;J++)
    {
        double Y=-6*Wave(J*1.6f);
        S.Piece(NAME_None,"Folio",{-530.+Y,297.+3*Wave(float(J)),80.14+J*2.4},{46.6,32.7,2.28},J%3?0xc6a590:0xe4c4a3,Rot(0,Y-8,0),nullptr,.47f);
        S.Piece(NAME_None,"Folio",{-530.+Y,297.+3*Wave(float(J)),79.11+J*2.4},{47.3,33.5,.39},J%3?0x564567:0xaf4052,Rot(0,Y-8,0),nullptr,.41f);
    }
    V Cap(-530.-6*Wave(12.8f),297.+3*Wave(8),100.59);
    OverlayPaper(S,NAME_None,Verdict,Cap,Rot(0,172.-6*Wave(12.8f),0),45.8,31.7);
    S.Piece(NAME_None,"Frame",{-529.,255.,83.87},{52,3.7,11.97},Brass,{},nullptr,.39f);
    OverlayPaper(S,NAME_None,{0,448,1024,190},{-529.,253.,83.87},Face,50.4,10.6);
    S.Piece(NAME_None,"Loaf",{-529.,255.,78.46},{55,12.,1.37},Plum,{},nullptr,.25f);
}
}

void InstallDeputy(AShiftScenery& S)
{
    CeilingBank(S);
    // Old desk dimensions, drawers and collision remain in the independently streamed floor.
    S.Piece(NAME_None,"Frame",{-462,289,77.23},{219.7,100.2,.39},0x66324c,{},nullptr,.21f);
    S.Piece(NAME_None,"Folio",{-462,289,77.48},{213.6,95.5,.13},0x98604d,{},nullptr,.34f);
    S.Piece(NAME_None,"Folio",{-462,289,77.62},{211.9,94.1,.13},0x253751,{},nullptr,.31f);
    for(int j=0;j<2;j++)
    {
        S.Piece(NAME_None,"Loaf",{-462.,241.9+j*94.1,77.78},{211.9,.18,.11},Brass,{},nullptr,.52f);
        S.Piece(NAME_None,"Loaf",{-568.+j*212.,289,77.78},{.18,94.1,.11},Brass,{},nullptr,.52f);
    }
    // A double-sided ticket from the first morning. The shorter wing trembles first.
    S.Piece(NAME_None,"Sheet",{-439.,259.,78.03},{30.4,13.2,.36},Brass,Rot(0,10,0),nullptr,.23f);
    OverlayPaper(S,"SisterTicket",Ticket,{-439.,259.,78.286},Rot(0,190,0),30.,13.);
    S.PaperBird("FoldedEvidence",{-445,270,80.27},16.3f,0xfff2cb,0xe79444);
    S.GlowAt("TicketLight",{-444,269,127},0xffe2b8,60,155);
    Autograph(S);
    // A file tray stamped with a folded corner at the opposite edge.
    S.Piece(NAME_None,"Folio",{-375.,318.5,79.3},{38.6,31.,2.92},Lining,Rot(0,6,0),nullptr,.19f);
    OverlayPaper(S,NAME_None,{0,832,1024,192},{-375.,318.5,80.85},Rot(0,186,0),37.,7.1);
    // Clock hands, driven in eight small jumps. The floor goes quiet on the last release.
    const V Hub(-446.,482.,209.);
    for(int j=0;j<2;j++)
    {
        S.Piece(NAME_None,"Disk",Hub+V(0,2.-j*2.4,0),V(203.-5*j,203.-5*j,3.85),j?Ink:Brass,Rot(90,-90,0),nullptr,j?.16f:.56f);
        S.Piece(NAME_None,"Ring",Hub+V(0,-5.-1.*j,0),V(200.-17*j,200.-17*j,2.11),j?Lining:Brass,Rot(90,-90,0),nullptr,.52f);
    }
    for(int i=0;i<40;i++)
    {
        double Yaw=i*UE_TWO_PI/40.;
        V Mark=Hub+V(94.5*FMath::Sin(Yaw),-6.,94.5*FMath::Cos(Yaw));
        S.Piece(NAME_None,"Key",Mark,{i%5?.97:2.3,2.61,i%5?4.6:9.43},i%5?0xb08879:Butter,Rot(-9.*i,0,0),nullptr,.46f);
    }
    S.Piece("DeputyBell","Egg",{-381.,280.,104.},{13,14,17},0xbf4851,{},nullptr,.39f);
}

void Deputy(AShiftScenery& S,float T)
{
    auto& D=*S.Dir;
    const bool Arrival=D.Current==EShift::Door,Scene=D.Current==EShift::Recognition;
    const bool Released=D.Current>=EShift::Answer;
    const float Time=Scene?D.R.Time:Arrival?0.f:21.f;
    const bool Moving=Time>3.80f&&Time<12.54f;
    const float Punch=Scene?InOut(Time,Down-.04f,Down+.069f,EndContact,EndContact+.31f):0.f;
    // At 30 Hz the finger first touches the top of key +3 in row two on frame 437.
    float Depress=Scene?InOut(Time,431/30.f,437/30.f,442/30.f,451/30.f):0.f;
    S.Pose("ReturnCap",V(0,0,-.295f*Depress));
    S.Tint("ReturnCap",Depress>.3f?Milk:Coral,Depress>.3f?.98f:.62f);
    float Tension=InOut(Time,12.45f,13.65f,14.28f,14.64f);
    float Cycle=Arrival||Scene?Time:T;
    S.Pose("NotarialHammer",V(0,0,3.38*Tension-6.17*Punch),Rot(0,0,0));
    S.Pose("DeputyBell",V(0,0,2.1*Tension),Rot(0,0,0),Same(.92+.04*Wave(Cycle*1.21f)+Tension*.41-Punch*.11));
    S.Tint("SigningLight",Released?Mint:Punch>.16?Milk:0xf5624e,Released?.29f:Punch>.16?1.42f:.78f);
    S.Hide("OfficeNotary",Time<14.635f);
    const V Tip(-412.,279.,101.+3.38*Tension-6.17*Punch);
    S.Flex("Sinew",{{-381,280,104},{-386,281,110.+6*Tension},{-398,280.,112.+8.*Tension-5.*Punch},{-409,279.,106.+6.2*Tension-6.*Punch},Tip},3.28f,Cherry,.34f,.27f,Cycle*.97f);
    S.Pose("FoldedEvidence",V(0,0,.54*Bell(Time,2.1f,.51f)),Rot(0,-19,0));
    for(int i=0;i<2;++i)
    {
        float Wavelet=Bell(Time,1.74f+.15f*i,.19f)+.42f*Bell(Time,2.28f+.13f*i,.25f);
        if(Released)Wavelet=.72f*Bell(Frac(T*.4f),.62f+.036f*i,.19f);
        float F=i?1.f:-1.f;
        S.Pose(Key("FoldedEvidence",TEXT("Arm"),i),{},Rot(0,0,-F*(4+18*Wavelet)),i?V::OneVector:V(.95,.68,.98));
    }
    // Peel the numbered receipts apart in pairs before winding all eight back
    // to their parent mechanism. No paper animation allocates during free roam.
    float& Last=S.Times.FindOrAdd("ServiceCounter",-1.f);
    if(Moving||Last<0||(Arrival&&Last!=0)||(!Moving&&Last!=0&&Last!=21.f)||(!Scene&&!Arrival&&Last!=21.f))
    {
        for(int I=0;I<8;I++)
        {
            float Distance=FMath::Abs(3.5f-I)-.5f;
            float Lead=3.89f+.10f*Distance;
            float First=Blend(Time,Lead,Lead+.84f);
            float Second=Blend(Time,10.44f+.20f*Distance,11.66f+.205f*Distance);
            float Wind=First*(48.f-4.65f*Distance)*(1-Second)+Second*166.f;
            QueueSheet(S,I,Wind,T*2.38f+I*.53f,4*First*(1-First)+4*Second*(1-Second));
        }
        Last=Moving?Time:Time<=3.80f?0:21.f;
    }
    float& Prior=S.Times.FindOrAdd("DeputyMark",-1);
    if(Scene&&Prior>0&&Time>Prior&&Time-Prior<1)
    {
        if(Prior<1.62f&&Time>=1.62f)D.Sound("Wing",.31f,ESoundBus::FX,1.15f);
        if(Prior<3.55f&&Time>=3.55f)D.Sound("Rail",.48f,ESoundBus::FX,.89f);
        if(Prior<10.71f&&Time>=10.71f)D.Sound("Rail",.43f,ESoundBus::FX,1.05f);
        if(Prior<13.51f&&Time>=13.51f)D.Sound("Servo",.36f,ESoundBus::FX,.89f);
        if(Prior<14.635f&&Time>=14.635f)D.Sound("Stamp",.82f,ESoundBus::FX,.82f);
    }
    Prior=Time;
    const float Mask=D.R.LinkMask;
    auto& LastMask=S.Times.FindOrAdd("Cables",-2);
    if(LastMask!=Mask)
    {
        for(int I=0;I<8;I++)
        {
            const bool Connected=(D.R.LinkMask&(1<<(I%3)))!=0;
            S.Tint(K(TEXT("VisitorLamp"),I),Connected?Butter:Mint,Connected?.91f:.38f);
        }
        LastMask=Mask;
    }
}
}
