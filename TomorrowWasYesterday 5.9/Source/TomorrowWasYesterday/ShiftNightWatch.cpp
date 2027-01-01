#include "ShiftBook.h"
#include "Components/SkeletalMeshComponent.h"
namespace Notebook
{
namespace Canary
{
// Eye centres, viewing apertures, desk bays and the three soldering points
// are all in coordinates of the streamed TakeWing level. One score is shared
// by the lids, the cast light, the shutter click and the detection test.
struct Socket
{
    V At;
    double Radius,From,To,Offset;
    int Facing;
};
static const Socket Eyes[]={
    {{1071,19,417},169,196,980,0,0},
    {{2175,-808,472},212,1375,2295,.19,1},
    {{2630,757,604},183,1830,2690,-.78,-1},
    {{4133,-40,682},247,3090,3789,.57,0},
    {{5451,-105,685},346,4407,5611,-.33,0}
};
static const V Locks[]={{4515,71,164},{4884,-590,245},{5301,559,252}};
static const V Captive(5100,0,164);
static const V SideBySide(5398,0,164);
static const V Crossing(8136,0,164);
constexpr int Floors[]={6,7,8};
constexpr uint32 Drape=0x282548,Porcelain=0xffc992,Lip=0xc75668,Cord0=0xf0875b,Cobalt=0x333664;
constexpr uint32 Threads[]={0xffc574,0xfd8171,0x6bdbde};
static int NowEye(const FSketchbook& N)
{
    return N.Readiness==2?4:N.Readiness==1?3:N.Readiness==0?0:-1;
}
static double Opening(double T)
{
    // An anticipatory lift, the hold, then a quick lower lid.
    return InOut(T,1.16f,2.04f,3.72f,4.18f);
}
static double Cycle(const FSketchbook& N,int I)
{
    double Speed=N.Mark[9]!=0?.808:1.;
    double Phase0=FMath::Fmod((N.Breath*Speed+Eyes[I].Offset)+52.8,5.28);
    return Phase0;
}
static double Sector(int I,V At)
{
    const auto& L=Eyes[I];
    double Near=At.X-L.From, Far=L.To-At.X;
    return FMath::Min(Near,Far);
}
static bool Outside(int I,V P)
{
    if(I==1&&P.Y>207&&P.X<1851)return true;
    if(I==2&&P.Y<-205&&P.X>2232&&P.X<2444)return true;
    if(I==4&&P.Y<-340&&P.X<4680)return true;
    return false;
}
static bool Between(const Spine& L,V A,V B)
{
    auto Start=L.Local(A),End=L.Local(B),Delta=End-Start;
    double Near0=0.,Far0=1.;
    for(int i=0;i<3;i++)
    {
        const double Lo=i==2?-L.Span.Z:-.5*L.Span[i],Hi=i==2?0.:.5*L.Span[i];
        if(FMath::Abs(Delta[i])<.01)
        {
            if(Start[i]<Lo||Start[i]>Hi)return false;
            continue;
        }
        double C=(Lo-Start[i])/Delta[i],D=(Hi-Start[i])/Delta[i];
        if(C>D)Swap(C,D);
        Near0=FMath::Max(Near0,C);Far0=FMath::Min(Far0,D);
        if(Near0>Far0)return false;
    }
    return Far0>.001&&Near0<.993;
}
static int Prior(const FOfficeTrip& T,const FSketchbook& N)
{
    double Best=1.e7;int Target0=-1;
    for(int j=0;j<3;j++)if(!N.Mark[j])
    {
        double R=V::Distance(T.Place,Locks[j]);
        if(R<Best){Best=R;Target0=j;}
    }
    return Target0;
}
static double OpenDoor(const FSketchbook& N){return Ease(N.Slider[3]);}
static double Free(const FSketchbook& N){return Ease(N.Slider[4]);}
static double Join(const FSketchbook& N){return N.Exit==4?Inter(N.ExitTime,0.,2.71):N.Exit==3?1.:0.;}
static double Chase(const FOfficeTrip& T,const FSketchbook& N)
{
    return N.Exit==3?Inter(T.Place.X,5400,8050):0.;
}
static V LeftMoor(const FSketchbook& N){return Captive+V(-95,-95,0);}
}
void Book::EscapePlan()
{
    using namespace Canary;
    Shelf(0,{297,0,0},{1666,916,172},0x416e81,9);
    // A high, short route over the ledgers and a continuous lower return on the right.
    Shelf(1,{1480,-301,80},{645,406,173},0xc06158,0);
    Shelf(2,{2150,-301,164},{705,432,188},0x448885,0);
    Shelf(3,{1580,308,0},{902,409,111},0x4d7b8c,9);
    Rot Slope(18.93,0,0);
    Shelf(4,V(2021,309,0)+Slope.Vector()*252.,{504,391,81},0x4d8d94,7,Slope);
    Shelf(5,{3240,0,164},{1500,982,174},0x52778b,9);
    Shelf(6,{4852,0,164},{1724,1704,197},0x467080,9);
    Shelf(7,Locks[1],{464,359,89},0xcc7459,0);
    Shelf(8,Locks[2],{480,373,102},0x3b8b99,0);
    // Cover: full height file presses block both the capsule and the sight ray.
    Shelf(10,{733,-226,298},{142,259,298},0x3d415c,10);
    Shelf(11,{1576,3,424},{850,162,571},0x583353,10);
    Shelf(12,{1921,300,352},{85,151,369},0x333964,8);
    Shelf(13,{2303,2,573},{545,124,473},0x4c4b70,8);
    Shelf(14,{3214,243,531},{123,297,367},0x4e4a6b,10);
    Shelf(15,{3597,-264,498},{125,306,334},0x694c71,10);
    Shelf(16,{3968,-368,749},{112,398,611},0x512a4e,9);
    Shelf(17,{3968,368,749},{112,398,611},0x512a4e,9);
    Shelf(18,{4801,4,420},{111,249,261},0x643654,10,Rot::ZeroRotator,N.Threads<3);
    Shelf(19,{5108,266,451},{328,93,287},0x373659,8,Rot::ZeroRotator,N.Threads<3);
    Shelf(20,{5335,-292,504},{118,218,340},0x40385d,8,Rot::ZeroRotator,N.Threads<3);
    Shelf(21,{4940,-49,240},{174,316,76},0x6b3b4e,6,Rot::ZeroRotator,N.Threads<3);
    // The sill is really blocked until she is free. It disappears with the ribs.
    Shelf(22,{5621,0,931},{147,1740,767},0x3c274a,8,Rot::ZeroRotator,N.Threads<3);
    Shelf(23,{4040,0,669},{66,343,509},0x692c51,8,Rot::ZeroRotator,N.Slider[3]<.78);
    Shelf(24,{6818,0,164},{2575,550,137},0xd29874,6,Rot::ZeroRotator,N.Threads>=3);
}
double Book::Shutter(int I)const
{
    if(I<0||I>4)return 0;
    if(N.Threads>=3||N.Exit==3||N.Exit==4)return 0.;
    if(N.Exit==1)return I==0?InOut(N.ExitTime,1.71f,2.75f,3.62f,4.21f):0.;
    if(N.Exit==2)return I==4?Inter(N.ExitTime,2.36,3.27):0.;
    if(I==4&&N.Readiness<2)return .021;
    return Canary::Opening(Canary::Cycle(N,I));
}
bool Book::LineOfSight(int I)const
{
    using namespace Canary;
    if(I<0||I>=5||N.Threads>=3||N.Exit||!N.OnFloor)return false;
    if(I==4&&N.Readiness<2)return false;
    if(Sector(I,T.Place)<0||Outside(I,T.Place))return false;
    V Probe=T.Place+Zed(108.);
    for(const auto& H:Decks)
        if(H.Id>=10&&H.Id<=23&&H.Active&&Between(H,Eyes[I].At,Probe))return false;
    return true;
}
bool Book::Watchful()const
{
    return N.Warning>0&&N.StopMotion<.001f&&!N.Exit&&N.Threads<3;
}
void Book::EscapeTime(float Dt)
{
    using namespace Canary;
    N.Mark[9]=Assist()?1:0;
    if(N.Exit==1)
    {
        if(N.ExitTime>2.02&&N.Mark[6]==0){N.Mark[6]=1;G.Sound("Servo",.61f);}
        if(N.ExitTime>4.45)
        {
            N.Exit=0;N.ExitTime=0;N.Breath=0;N.OnFloor=true;N.BeatTime=0;
            N.Readiness=0;Save();
        }
        return;
    }
    if(N.Exit==2)
    {
        if(N.ExitTime>1.56&&!N.Mark[7]){N.Mark[7]=1;G.Sound("PulseFX",.64f);}
        if(N.ExitTime>5.26)
        {
            N.Exit=0;N.ExitTime=0;N.Breath=0;N.OnFloor=true;N.BeatTime=0;
            N.Readiness=2;T.Pivot=V::ZeroVector;N.Idle=0;
            MarkPoint(V(4240,0,164),6);
            AdvanceStep(3);Save();
        }
        return;
    }
    if(N.Exit==4)
    {
        if(N.ExitTime>3.11&&!N.Mark[16]){N.Mark[16]=1;G.Sound("Feather",.6f);}
        if(N.ExitTime>4.17)
        {
            N.Exit=3;N.ExitTime=0;N.BeatTime=0;N.Idle=0;N.Walk=0;N.Run=0;
            T.Place=SideBySide;T.Yaw=0;T.Pivot=V::ZeroVector;T.Speed=V::ZeroVector;
            MarkPoint(SideBySide,6);AdvanceStep(5);
        }
        return;
    }
    if(N.Exit==3)
    {
        bool Running=GoHeld(EKeys::W)||GoHeld(EKeys::Up)||GoHeld(EKeys::SpaceBar);
        int Sideways=int(GoHeld(EKeys::D)||GoHeld(EKeys::Right))-int(GoHeld(EKeys::A)||GoHeld(EKeys::Left));
        N.Run=FMath::FInterpConstantTo(N.Run,Running?299.f:0.f,Dt,Running?450.f:663.f);
        if(T.Place.X>Crossing.X-178.)N.Run=FMath::Max(266.f,N.Run);
        T.Place.X+=Dt*N.Run;
        T.Place.Y=FMath::Clamp(T.Place.Y+Dt*Sideways*N.Run*.41,-142.,142.);
        T.Place.Y*=1.-Inter(T.Place.X,7440.,8110.)*FMath::Min(1.f,Dt*4.f);
        N.Idle=Running?0:N.Idle+Dt;
        N.Walk+=Dt*N.Run/159.375;
        if(T.Place.X>6000&&!N.Mark[17]){N.Mark[17]=1;G.Sound("Wing",.78f);}
        if(T.Place.X>7390&&!N.Mark[18]){N.Mark[18]=1;G.Sound("Sea",.48f);}
        if(T.Place.X>=Crossing.X)
        {
            Count("TwoHands",TEXT("这一次，我们一起。"));
            G.CloseEdition();return;
        }
        return;
    }
    if(T.Pause>0)return;
    N.OnFloor=true;
    N.Breath+=Dt;
    N.Slider[3]=FMath::FInterpConstantTo(N.Slider[3],N.Readiness?1.f:0.f,Dt,1.82f);
    if(T.Place.X>3759&&N.Readiness==0)
    {
        N.Readiness=1;G.Sound("Latch",.63f);
    }
    if(T.Place.X>4140&&N.Readiness==1&&T.Ground==6)
    {
        N.Exit=2;N.ExitTime=0;N.Warning=0;N.Risk=0;T.Speed=V::ZeroVector;T.Yaw=0.;
        G.Held.Reset();G.Sound("Pulse",.57f);Save();return;
    }
    if(T.Stage==0&&T.Place.X>997&&T.Ground==0)
    {
        MarkPoint(V(1044,0,0),0);AdvanceStep(1);
    }
    if(T.Stage==1&&T.Place.X>2720&&T.Ground==5)
    {
        MarkPoint(V(2809,0,164),5);AdvanceStep(2);
    }
    if(T.Stage==2&&T.Place.X>3792&&T.Ground==5&&T.Check.X<3500)
    {
        MarkPoint(V(3818,0,164),5);Save();
    }
    N.Slider[4]=FMath::FInterpConstantTo(N.Slider[4],N.Threads>=3?1.f:0.f,Dt,.79f);
    for(int j=0;j<3;j++)
        N.Slider[j]=FMath::FInterpConstantTo(N.Slider[j],N.Mark[j]?1.f:0.f,Dt,1.36f);
    int Sight0=0;
    bool Alert0=false,Danger0=false;
    for(int I=0;I<5;I++)
    {
        N.Slider[10+I]=Shutter(I);
        if(!LineOfSight(I))continue;
        Sight0|=1<<I;
        double Part=Shutter(I);
        Danger0|=Part>.923;
        Alert0|=Part>.041;
    }
    N.Mark[14]=Sight0;
    int Status=Danger0?2:Alert0?1:0;
    if(N.Warning!=Status)
    {
        if(Status==1&&N.Warning==0)G.Sound("Servo",.55f,ESoundBus::FX,1.12f);
        if(Status==2)G.Sound("Snap",.54f,ESoundBus::FX,.74f);
        if(Status==0&&N.Warning>0)G.Sound("Feather",.49f);
    }
    N.Warning=Status;
    bool Moving=T.Speed.Size2D()>36||!N.Afoot;
    if(Danger0&&Moving&&N.StopMotion<=0)
    {
        N.Risk+=Dt;
        if(N.Risk>(Assist()?.551f:.319f))
        {
            N.Mark[14]=0;
            Recall(true);
        }
    }
    else N.Risk=FMath::Max(0.f,N.Risk-Dt*2.3f);
}
void Book::EscapeKey()
{
    using namespace Canary;
    if(N.Readiness<2||!N.Afoot){N.Hint=2.87f;return;}
    if(N.Threads==3)
    {
        if(Close(Captive,168.,100.)&&T.Ground==6&&N.Slider[4]>.71)
        {
            N.Exit=4;N.ExitTime=0;N.Hint=0;T.Speed=V::ZeroVector;N.Standby=T.Place;N.Run=T.Yaw;
            G.Held.Reset();N.Idle=0;G.Sound("Wing",.6f);Save();
        }
        else N.Hint=2.4f;
        return;
    }
    for(int i=0;i<3;i++)
        if(!N.Mark[i]&&T.Ground==Floors[i]&&Close(Locks[i],151,96))
        {
            N.Mark[i]=1;N.Threads++;
            N.Hint=0;N.BeatTime=0;N.Idle=0;
            G.Sound("Snap",.71f,ESoundBus::FX,.7f+.25f*i);
            MarkPoint(Locks[i],Floors[i]);
            if(N.Threads==3)
            {
                N.Warning=0;N.Risk=0;
                AdvanceStep(4);
                G.Sound("Wing",.76f);Count("BrokenCord",TEXT("我剪开了最后一根线。"));
            }
            Save();return;
        }
    N.Hint=3.12f;
}
V Book::EscapeGoal()const
{
    using namespace Canary;
    if(N.Exit==3)return Crossing+Zed(186);
    if(N.Readiness==2)
    {
        int I=Prior(T,N);
        if(I<0)return Captive+Zed(166);
        if(I==2&&T.Place.X<4775)return V(4773,538,208);
        if(I==1&&T.Place.X<4650)return V(4680,-467,204);
        return Locks[I]+Zed(144);
    }
    if(T.Place.X<967)return {1004,8,56};
    bool Left=T.Place.Y<-100;
    if(T.Place.X<1532)return V(1510,Left?-292:436,Left?118:59);
    if(T.Place.X<1965)return V(1983,Left?-292:436,Left?212:55);
    if(T.Place.X<2467)return V(2610,Left?-294:327,211);
    if(T.Place.X<2836)return V(2940,36,213);
    if(T.Place.X<3720)return V(3751,9,224);
    return V(4286,0,223);
}
void Book::EscapeUI(FShiftDraw& D)
{
    if(N.Exit)
    {
        if(N.Exit==1&&S.DeskLayer)
        {
            const double Splice=Inter(N.ExitTime,.67,2.978);
            if(Splice<1)
            {
                TArray<V2> Pts,Uv;
                TArray<FColor> Colors;
                TArray<SlateIndex> Tris;
                // A soft wipe travelling across the bands of light on the files.
                for(int y=0;y<=52;y++)
                {
                    double v=y/52.;
                    for(int x=0;x<=26;x++)
                    {
                        double u=x/26.,Along0=.028*Wave(71*v+u*1.32)+.78*v+.12*u;
                        double A=1.-Inter(Splice,-.024+Along0*.81,.284+Along0*.81);
                        int j=Pts.Num();
                        Pts.Add({1600.*u,900.*v});Uv.Add({u,v});
                        Colors.Add(FColor(255,255,255,FMath::RoundToInt(255*A)));
                        if(x&&y)Tris.Append({SlateIndex(j-28),SlateIndex(j-27),SlateIndex(j),SlateIndex(j-28),SlateIndex(j),SlateIndex(j-1)});
                    }
                }
                Pigment(D,S.DeskLayer,Pts,Uv,Colors,Tris);
            }
        }
        if(N.Exit==2&&G.Settings->Subtitles)
            D.Line(TEXT("姐？"),800,766,32,InOut(N.ExitTime,2.11f,2.48f,3.79f,4.29f),376);
        if(N.Exit==3)
        {
            const float Bars=float(Inter(T.Place.X,7110.,8095.));
            if(Bars>.001f)
            {
                D.Box(0,0,1600,49*Bars,0x111b2a);
                D.Box(0,900-47*Bars,1600,47*Bars,0x111b2a);
            }
        }
        if(N.Exit==3&&N.Idle>1.06&&N.Idle<7.6)D.Cue(TEXT("W"),801,764,22);
        return;
    }
    using namespace Canary;
    if(N.Warning>0&&N.StopMotion<=0)
    {
        // Two short eyelids, no meter. They close when movement is safe.
        double Open0=N.Warning==2?9.:5.;
        uint32 Dye=N.Warning==2?0xff9363:0xffde91;
        V2 Old0(774,98),Old1=Old0;
        for(int i=1;i<=14;i++)
        {
            double X=774.+52.*i/14.,H=Open0*Wave(i*UE_PI/14.);
            auto A=V2(X,98.-H),B=V2(X,98.+H);
            D.Rule(Old0.X,Old0.Y,A.X,A.Y,Dye,2.8f);
            D.Rule(Old1.X,Old1.Y,B.X,B.Y,Dye,2.8f);
            Old0=A;Old1=B;
        }
        D.Oval(800.,98.,Open0*.77,Open0*.77,Dye);
    }
    if(T.Stage==0&&(N.BeatTime<5.2||N.Hint>0||T.Tries>0))
    {
        if(N.Warning==2)Whisper(D,TEXT("别动。"));
        else if(T.Tries>0||N.Idle>2.1)Whisper(D,TEXT("眼睛睁开时，停住脚步。"));
    }
    if(N.Readiness<2)
    {
        if(T.Stage==1&&T.Place.X<1224&&T.Place.Y<-150)EchoAt(D,V(1302,-283,151),true,TEXT("_"));
        if(N.Idle>7||N.Hint>0)Whisper(D,TEXT("合眼时走。高处的档案夹也能挡住视线。"));
        return;
    }
    for(int j=0;j<3;j++)if(!N.Mark[j]&&T.Ground==Floors[j]&&Close(Locks[j],151.,96.))
        EchoAt(D,Locks[j]+Zed(154));
    if(N.Threads==3)
    {
        if(Close(Captive,168.,100.)&&T.Ground==6&&N.Slider[4]>.71)EchoAt(D,Captive+Zed(193));
        else if(N.Hint>0||N.Idle>6.)Whisper(D,TEXT("去拉住她的手。"));
    }
    else if((N.Idle>6||N.Hint>0)&&!Watchful())Whisper(D,TEXT("顺着她手腕上的线，找到另一头。"));
}

namespace Canary
{
static void Retina(AShiftScenery& S,int I)
{
    // Lamp cowls and the split, fringed wall fan share one hinge shape.
    // Local X is the optical axis. The two lips, glass, iris and pupil
    // have distinct pivots and do not scale as a complete eye sprite.
    Joinery B;
    B.Ellipse({-33,0,0},{93,252,175},0x47263d,14,32,21);
    // Everted brass iris diaphragm and the red cable from the original
    // office lamp. Both lips keep their independent hinge axes.
    for(int s:{-1,1})
    {
        B.Cable({-47.,88.*s,34.},{-73.,126.*s,51.},{-113.,108.*s,176.},{-64.,22.*s,14.},7.3,0xc65361,15,14);
        B.Cable({-47.,88.*s,34.},{-73.,103.*s,51.},{-113.,91.*s,176.},{-64.,22.*s,14.},2.6,0xffad78,15,16);
        B.Tube({-39.,97.*s,4.},{-39.,132.*s,4.},31,28,0x384065,16,22);
        B.Tube({-39.,132.*s,4.},{-39.,134.*s,4.},21,19,0xe66853,3,22);
    }
    for(int j=0;j<56;++j)
    {
        auto Brow=[](double theta){return V(-3+1.5*FMath::Sin(4*theta),119.*FMath::Cos(theta),82*FMath::Sin(theta));};
        B.Line(Brow(j*UE_TWO_PI/56),Brow((j+1)*UE_TWO_PI/56),4.9,j%14?0xba5a59:0xffc37c,16);
    }
    B.Ellipse({-11,0,0},{64,231,153},0x942f55,0,32,21);
    B.Ellipse({1,0,0},{58,212,132},0x321d48,0,32,20);
    for(int j=0;j<31;j++)
    {
        double Theta=UE_TWO_PI*j/31.;
        auto R=[&](double D){return V(-8,D*FMath::Cos(Theta),.705*D*FMath::Sin(Theta));};
        B.Line(R(107),R(119),1.9,0xc36861,4);
        if(j%3==0)B.Ellipse(R(124),Same(9),Warm,4);
    }
    B.Finish(S,Token(TEXT("Fixture"),I));
    // The adjusting stem is aligned end to end every pose. It retracts
    // with the housing, never with the sight ray or the lower shutter.
    B.Tube(U(0),U(100),10.,8.,0x853456,14,12);
    B.Tube(U(1),U(15),16.,14.,0xa35956,16,12);
    B.Tube(U(87.),U(99.),11.,14.,0x854464,16,12);
    for(int j:{-1,1})
        B.Cable(V(0,j*6.,0),V(29.,j*19.,7),V(61.,j*29.,-6),V(100,j*6.,0),3.,0xc85d65,12,14);
    B.Finish(S,Token(TEXT("Steady"),I));
    // Build a shallow, vaulted cornea rather than a flat circle. The rim
    // folds into the two shutters and the centre stops just below the lens.
    auto Shell=[](double a,double rho)
    {
        double c=FMath::Cos(a),s=FMath::Sin(a);
        return V(66.2-34.7*rho*rho,100.6*c*rho,62.4*s*rho*(1.-.25*c*c));
    };
    for(int k=0;k<44;k++)
    {
        double a=UE_TWO_PI*k/44.,b=UE_TWO_PI*(k+1)/44.;
        float Back=float((1.+FMath::Sin(a))*.5);
        B.Triangle(U(66.2),Shell(a,.31),Shell(b,.31),0xffedc8,.96f,3);
        for(int h=0;h<9;h++)
        {
            double r=.31+.69*h/9.,z=.31+.69*(h+1)/9.;
            float Thin=float(Inter(r,.46,1.));
            uint32 Tone0=Mix(0xffedc8,Mix(0xec8e82,0xbc6370,Back),.848f*Thin);
            B.Face(Shell(a,r),Shell(a,z),Shell(b,z),Shell(b,r),Tone0,0,1.f-.16f*Back*Thin,3);
        }
    }
    B.Finish(S,Token(TEXT("Sclera"),I));
    // The iris carries the same etched tick rhythm as the office dial.
    // The warm glass and the dark pupil separate from the cooler housing.
    B.Tube(U(-6.),U(4.),34.,32.,0x51223c,14,40);
    for(int j=0;j<48;j++)
    {
        auto E=[](double a,double r){return V(12.9-.009*r*r,r*FMath::Cos(a),r*FMath::Sin(a));};
        double t=UE_TWO_PI*j/48.,a=UE_TWO_PI*(j+1)/48.;
        float glint0=float((.5+.5*Wave(5*t))*(.53+.47*Wave(t*2.)));
        B.Face(E(t,32.),E(t,29.),E(a,29.),E(a,32.),0x912447,0,1.f,3);
        B.Face(E(t,29.),E(t,19.6),E(a,19.6),E(a,29.),Mix(0xe63549,0xff9752,glint0),0,1.f,2);
        B.Face(E(t,19.6),E(t,14.2),E(a,14.2),E(a,19.6),Mix(0xfd8447,0xffdf7d,glint0),0,1.f,2);
        if(j%2==0)B.Line(E(t,j%3?21.:18.)+U(.61),E(t,29.)+U(.61),j%6?.54:1.16,j%6?0x882443:0xffdd83,3);
    }
    B.Ellipse(U(11.),V(13.1,34.,42.),0x110d2a,17,28,16);
    B.Ellipse({17.8,10.2,12.8},V(4,12.4,12.4),0xfff5d8,2);
    B.Ellipse({17.,-12.4,-10.},V(2,5,5),0x9ae5f1,2);
    B.Finish(S,Token(TEXT("Iris"),I));
    for(int s:{-1,1})
    {
        V Old(33,-100,0);
        for(int j=1;j<=30;j++)
        {
            double W=UE_PI*j/30.,K0=FMath::Sin(W);
            auto A=V(32+31*K0,-100*FMath::Cos(W),s*61*K0);
            B.Line(Old,A,s<0?6.3:9.1,s<0?0xa53f59:0xe56b64);
            B.Line(Old+U(4),A+U(4),2.3,0x481736);
            if(j%2==0)
            {
                V End=A+V(4.,-12*FMath::Cos(W),s*(j%4?21.:35.)*K0);
                B.Tube(A,End,3.67,.71,s>0?Drape:0xa84554,4,7);
                if(s<0)B.Ellipse(End,Same(6),0xff9652,4,6,4);
            }
            Old=A;
        }
        B.Finish(S,Token(s>0?TEXT("BlindUpper"):TEXT("BlindLower"),I));
    }
    // Ember beads follow the closing lid. A bar through the optical axis
    // used to cut across the pupil during the whole half-open phase.
    for(int j=6;j<24;j++)
    {
        auto LipAt=[](int n)
        {
            const double t=UE_PI*n/30.;
            return V(39.+31.*FMath::Sin(t),-100.*FMath::Cos(t),61.*FMath::Sin(t));
        };
        B.Line(LipAt(j),LipAt(j+1),1.76,0xff9251,2);
    }
    B.Finish(S,Token(TEXT("Slit"),I));
}
static void TurnEye(AShiftScenery& S,int I,const FSketchbook& N,V Focus,double Rise,double Now)
{
    auto& Optic=Eyes[I];
    // Lift the housing out of the trailing camera only after leaving
    // its monitored interval. The sight origin, eyelid score and ray test
    // continue to use the unchanged optic location in LineOfSight().
    const double Retract=I==3?Inter(Focus.X,Optic.To+5.,Optic.To+319.):
                          I<3?Inter(Focus.X,Optic.To+14.,Optic.To+345.):0.;
    V At=Optic.At+Zed(Retract*(I==3?678.:493.));
    double Fold0=I<4?1.:1.-Free(N);
    double Shrink=Fold0*Optic.Radius*.01;
    V Bias=I==1?V(-.58,.83,-.34):I==2?V(-.72,-.76,-.4):V(-1,0,-.38);
    V Ray=(Focus+Zed(97)-At).GetSafeNormal();
    V Watch=FMath::Lerp(Bias.GetSafeNormal(),Ray,.53*Rise);
    if((Focus.X-At.X)>86&&I!=4)Watch=Bias;
    Rot Angle0=Watch.Rotation();
    double Breathe=1.+.043*Wave(1.97*Now+.45*I);
    auto Pose=[&](const TCHAR* Id,V P,V Scale0,bool Vanish=false,Rot R=Rot::ZeroRotator)
    {
        FName Key0=Token(Id,I);
        S.Hide(Key0,Shrink<.002||Vanish);
        if(Shrink>=.002&&!Vanish)
            S.Pose(Key0,At+Angle0.RotateVector(P)*Shrink,Angle0+R,Scale0*Shrink);
    };
    Pose(TEXT("Fixture"),V::ZeroVector,V(1.,1.,Breathe));
    Pose(TEXT("Sclera"),V::ZeroVector,V(1.,1.,Rise),Rise<.025);
    const int Bay=I==0?6:I==1?10:I==2?11:I==3?16:20;
    const double Span=Bay<10?832.:1097.;
    V Anchor(-727.+298.*Bay,0,Span-53.);
    if(I==1||I==2)
    {
        const double Side0=I==1?-1.:1.;
        const double t=.684,u=1.-t;
        Anchor.Y=Side0*(u*u*u*902.+3.*u*u*t*1163.+3.*u*t*t*1108.);
        Anchor.Z=-53.-910.*u*u*u+Span*(.63*u*u*t+3.*u*t*t+t*t*t);
    }
    const V Pivot=At+Angle0.RotateVector(V(-46.,0,47.))*Shrink;
    V Stem=Anchor-Pivot;
    FName Steady0=Token(TEXT("Steady"),I);
    const bool Clear0=Stem.Z<0||Stem.Size()<12.||Shrink<.002;
    S.Hide(Steady0,Clear0);
    if(!Clear0)S.Pose(Steady0,Pivot,Stem.Rotation(),V(.01*Stem.Size(),Shrink,Shrink));
    auto Gaze=Angle0.UnrotateVector(Ray);
    V Offset(68.,FMath::Clamp(47.*Gaze.Y,-37.,37.),FMath::Clamp(37.*Gaze.Z,-21.,21.)*Rise);
    Pose(TEXT("Iris"),Offset,V(1,1.,Rise),Rise<.075);
    Pose(TEXT("BlindUpper"),V(0,0,2.7),V(1.,1.,.026+Rise),false,Rot(-2.5*(1-Rise),0,0));
    Pose(TEXT("BlindLower"),V(0,0,-2.7),V(1.,1.,.019+Rise));
    Pose(TEXT("Slit"),V(0,0,2.7),V(1.,1.,.026+Rise),Rise<.13||Rise>.88,Rot(-2.5*(1.-Rise),0,0));
}
static void Bands(AShiftScenery& S,const TArray<Spine,TInlineAllocator<64>>& Floors0,int I)
{
    // Strips of warm light are clipped to the same platform faces the player
    // uses. Only the shutter facing a bay paints those floor boards.
    Joinery B;
    auto& Lens0=Eyes[I];
    for(auto& H:Floors0)
    {
        if(H.Id>8||!H.Active)continue;
        auto V0=H.At;
        for(double X=Lens0.From+49;X<Lens0.To;X+=102.)
        {
            if(FMath::Abs(X-V0.X)>H.Span.X*.5-13.)continue;
            V A(X,V0.Y-H.Span.Y*.48,H.At.Z);
            V D(X,V0.Y+H.Span.Y*.48,H.At.Z);
            A.Z=H.Surface(A)+2.9;D.Z=H.Surface(D)+2.9;
            B.Face(A,D,D+U(7.6),A+U(7.6),0xff8c68,0,.64f,2);
            B.Face(A-U(9),D-U(9),D-U(7),A-U(7),0xc86164,0,.68f,2);
        }
    }
    B.Finish(S,Token(TEXT("RakingLight"),I));
}
static void Vessels(AShiftScenery& S,int Strip)
{
    Joinery B;
    // The strip lights have become a series of ribs. Insulated conductors
    // run from one lid to the next, then back to the desk at the end.
    const int Start=Strip==0?0:Strip==1?8:14;
    const int End=Strip==0?8:Strip==1?14:22;
    if(Strip<3)for(int q=Start;q<End;q++)
    {
        V Base(-727+q*298.,0,-53);
        for(double s:{-1.,1.})
        {
            double H=q<10?832.:1097.;
            double Y=q>=15?1109.:902.;
            B.Block(Base+V(0,s*(Y+385),230),V(293,94,2117),q%3?0x354368:0x303260);
            B.Block(Base+V(0,s*(Y+301),205),V(245,74,940),q%3?0x253650:0x292846);
            for(int i=0;i<10;i++)
                B.Block(Base+V(0,s*(Y+237),-44+i*77.),V(254,42,49),i%3==0?0x476c8b:0x394f71);
            V A=Base+V(0,Y*s,-910),C=Base+V(0,s*(Y+261),H*.21);
            V D=Base+V(0,s*(Y+206),H);
            // The visible conduit continues through the socket, rather than
            // ending in front of the wall. Samples lie on the same cubic
            // as the rib so the clamps follow both changes in the vault.
            const V Crown=Base+Zed(H);
            auto Arc=[&](double t)
            {
                const double u=1.-t;
                return u*u*u*A+3.*u*u*t*C+3.*u*t*t*D+t*t*t*Crown;
            };
            B.Cable(A,C,D,Crown,q%4?15.:29.,q%4?0x913557:0xb34055,15,14);
            if(q%2==0)B.Cable(A+U(44),C+U(31),D+U(31),Crown+U(31),6.,0xe28665,15,16);
            for(double u:{.389,.58,.735})
            {
                const V P=Arc(u);
                const V Gate=V(P.X,s*(Y+294),P.Z);
                B.Line(P,Gate,10.,0x562944,14);
                B.Ellipse(P,V(48,55,61),0xb04660,14,8,6);
                B.Tube(P-U(24.),P+U(24.),24.,25.,0x9b525b,16,9);
            }
            // Two staggered banks of window glass are sunk behind the
            // shutters. The slats still read as dark office venetians.
            if(q%4==1||q%4==2)
            {
                const V Q=Base+V(0,s*(Y+260),309.);
                B.Family=19;
                B.Block(Q,{223,8,742},q%4==1?0x4a8c9f:0x4f7f98);
                B.Family=0;
                B.Block(Q-Side(6.*s),{14,10,753},0x2b3352);
            }
            if(q%3==2&&q<19)
            {
                const V lamp0=Base+V(0,s*(q<15?697.:934.),q<10?665.:873.);
                const V Stem=Arc(q<15?.731:.69);
                B.Cable(lamp0+Side(s*112.)+Zed(19),lamp0+Side(s*185.)+Zed(103.),Stem-Zed(48),Stem,9.,0xb75d59,8,16);
                B.Line(lamp0-Side(s*118.)+Zed(14.),Arc(.795),6.,0x815362,16);
                B.Round(lamp0,V(87,316,44),21,0x2d3152,7.,14);
                B.Round(lamp0-Zed(23),V(56,276,9),15,0xa0eeeb,4.,3);
                B.Round(lamp0-Side(s*155.),V(63,15,26),5,0xd38d5d,2.,16);
            }
        }
        const V Apex=Base+Zed(q<10?832.:1097.);
        B.Round(Apex,V(104,141,66),29.,0x543352,12.,14);
        if(q<21)
        {
            const V Next0=Apex+V(298.,0.,q==9?265.:0.);
            B.Line(Apex,Next0,26.,0x662d4c,14);
            for(int s:{-1,1})B.Line(Apex+Side(45*s),Next0+Side(45*s),9.,0xbc6d5c,16);
        }
        if(q%6==1)B.Finish(S);
    }
    if(Strip<2)return;
    if(Strip==2)
    {
        // A drowned filing city way below the catwalk.
        for(int j=0;j<64;j++)
        {
            V P(97.*j-643.,(j%2?1:-1)*(330.+234.*Wave(7.4*j)),-688.+209*Wave(j*.7));
            B.Block(P-Zed(414.),V(167,154,831),j%2?0x493258:0x293455);
            B.Round(P,V(163,162,51),8,0x995369,3);
            B.Line(P+Zed(14.),P+Zed(59.),11.,0xff884e,3);
        }
        B.Finish(S,"Aorta");
        return;
    }
    for(int j=(Strip-3)*3;j<(Strip-2)*3;j++)
    {
        int s=j%2?1:-1;
        V P(321.+382.*j,s*(s<0?638.:656.),j<5?0.:145.);
        B.Local(P,Rot(0,-90*s,0));
        B.Round(V(0,0,66),V(153,263,14),9,0xaf5d67,6);
        B.Block(V(0,0,71),V(83,238,6),Rose);
        B.Round(V(-3,0,122),V(11,124,91),4,0x202741,2);
        B.Family=3;B.Block(V(-9,0,124),V(2,108,67),0x6ec9d7);B.Family=0;
        B.Line(V(24,0,64),V(24,0,-297),23.,Drape);
        B.Round(V(-57,0,38),V(61,68,13),5,0x5b3958,3);
        B.Round(V(-84,0,78),V(14,68,94),5,0x60334a,3);
        // The work surface, seat and the cable loop are one bracket
        // cantilevered from the same shutter bank as the overhead ribs.
        B.Tube(V(-57,0,35),V(-57,0,-22),7.2,9.2,0x474162,16);
        B.Line(V(-57,0,-21),V(24,0,-21),8.,Drape,14);
        B.Cable(V(24,0,-258),V(21,0,-497),V(-320,0,-325),V(-603,0,-343),21.,0x383352,10,14);
        B.Tube(V(-611,0,-343),V(-538,0,-343),45.,29.,0x774154,16);
        B.Cable(V(-91,0,39),V(-178,66,-50),V(-167,91,139),V(-177,34,202),7.3,Lip,15);
        B.Cable(V(-177,34,202),V(-211,14,319),V(-423,0,245),V(-605,0,358),7.3,Lip,15);
        B.Tube(V(-611,0,358),V(-570,0,358),21.,12.,0x996065,16);
        B.Finish(S);
        if(auto* C=S.ActorBody(Token(TEXT("NightDesk"),j),j%3==0?TEXT("YuVeil"):j%3==1?TEXT("ManVeil"):TEXT("YanVeil"),
            P+V(0,54.*s,0),Rot(0,-90*s,0)))
        {
            C->VisibilityBasedAnimTickOption=EVisibilityBasedAnimTickOption::OnlyTickPoseWhenRendered;
            if(auto* Cloth=Cast<UMaterialInstanceDynamic>(C->GetMaterial(0)))Cloth->SetScalarParameterValue("Nocturne",.943f);
        }
    }
    if(Strip<5)return;
    // Two surrounding shutters are the door to the executive suite.
    for(int s:{-1,1})
    {
        B.Round(V(0,s*84.,234),V(57,171,469),13.,0x743760,6);
        B.Block(V(-31,s*84.,215),V(11,139,327),0x382452);
        B.Block(V(-40,s*84.,215),V(6,107,298),0x51325c);
        B.Line(V(-45.,s*33.,148),V(-45.,s*33.,236),9.,Warm,4);
        B.Finish(S,s>0?"RetinaB":"RetinaA");
    }
}
}

void Book::Strings(bool Build)
{
    using namespace Canary;
    if(Build)
    {
        Joinery B;
        for(int j=0;j<3;j++)
        {
            auto Dye=Threads[j];
            B.Tube(Zed(3),Zed(13),78,70,Cobalt,0,32);
            B.Loop(Zed(12),69.,3.,Dye,36,3);
            for(double s:{-1.,1.})
            {
                B.Cable(V(0,38*s,9),V(32,57*s,48),V(0,51*s,93),V(0,10*s,108),9.,Lip,9);
                B.Ellipse(V(0,16*s,99),V(24,32,48),Dye,3);
            }
            B.Tube(Zed(12),Zed(99),26.,5.,0x45245c);
            B.Finish(S,Token(TEXT("Switchboard"),j));
            B.Loop(V::ZeroVector,39,5.,Dye,36,2);
            B.Line(Side(-28)-Zed(28),Side(23)+Zed(22),3.,Paper,2);
            B.Ellipse(Side(-22)-Zed(22),Same(12),Sun,4);
            B.Finish(S,Token(TEXT("GlassKnot"),j));
            for(int q=0;q<2;q++)
            {
                // Cable in local X; each socket is a pivot. It peels away from
                // the wrist in two stages. The joint is never a painted decal.
                // Splay above the wrists before rising to the ceiling. This
                // leaves the eye line open as the camera approaches the seat.
                const double Bend=q?-.21:.083;
                const double Fan=q?(j==0?97.:j==1?-73.:12.):10.;
                const double Fan2=q?(j==0?65.:j==1?-45.:-6.):-6.;
                B.Cable(V::ZeroVector,V(155,Fan,Bend*126.),V(322,Fan2,Bend*92.),U(536),q?2.14:1.81,Dye,26,3);
                B.Cable(V::ZeroVector,V(155,Fan+3,Bend*126.-3.),V(322,Fan2+5,Bend*92.-3.),U(536),.81,0x912c61,26);
                V J=q?U(0):U(536);
                // Orient each ferrule along the endpoint tangent. A sleeve
                // parallel to the chord would protrude out of the braid.
                const V Tangent=(q?V(155,Fan,Bend*126.):V(-214,Fan2,Bend*92.)).GetSafeNormal();
                B.Tube(J,J+Tangent*7.,3.05,2.69,0xb67562,16,12);
                B.Tube(J+Tangent*6.,J+Tangent*9.,2.87,2.76,0xf7b269,16,12);
                B.Finish(S,Token(TEXT("Umbilical"),j,q));
            }
            B.Ellipse(V::ZeroVector,V(10.,10.4,9.4),0x563348,14,12,9);
            B.Ellipse(V(-.69,.18,1.25),V(10.2,10.8,8.9),0xcb8959,16,12,8);
            B.Ellipse(V(-1.57,0,2.71),V(8.,7.5,7.),Dye,17,13,9);
            B.Finish(S,Token(TEXT("Terminal"),j));
        }
        if(auto* C=S.ActorBody("OneAtTheTop",TEXT("Yao"),V::ZeroVector,Rot::ZeroRotator))
            C->SetBoundsScale(1.4f);
        B.Round(V(0,0,40),V(63,65,12),7.,0x5a314c,4);
        B.Line({0,0,1},{0,0,41},5.,0x26344a);
        B.Round(V(25,0,83),V(13,58,96),5,0x582041,2.);
        B.Finish(S,"EmptyThrone");
        for(int j=-10;j<=10;j++)
        {
            V A=V(5498,j*45.,992.+60*Wave(j*3.73));
            V End=V(5117,j*33.,356.+131.*Wave(j*1.82));
            B.Cable(A,A+V(-46,74.,-187),End+V(-58.,6,151.),End,j%4?5.:11.,j%2?0x71204d:0xc6656c,14);
            V Plug=(V(-58.,6.,151.)).GetSafeNormal();
            const double Width=j%4?7.:14.;
            B.Tube(End-Plug*(Width*.46),End+Plug*(Width*1.27),Width*.61,Width*1.14,j%2?0xac4964:Lip,14,12);
            B.Tube(End+Plug*Width,End+Plug*(Width*1.75),Width*1.13,Width*.98,0xd17b69,16,12);
            B.Ellipse(End-Plug*(Width*.48),V(Width*1.11,Width*1.1,Width*1.45),0xb85759,17,10,6);
        }
        B.Finish(S,"Vagus");
        // Slats conceal the face from the entrance, then open in sequence.
        for(int j=0;j<8;j++)
        {
            B.Round(V::ZeroVector,V(5.,111.,11.7),2.,j%2?0x483047:0x4d2950,1.,0);
            B.Finish(S,Token(TEXT("Redaction"),j));
        }
    }
    const double Free0=Free(N);
    auto Release=N.Readiness==2?1.:N.Exit==2?Inter(N.ExitTime,.38,1.83):0.;
    V Sit=Captive;
    bool Skip=N.Exit==3;
    // Keep the animation sample, the pressed sleeve and its two cords on
    // the same tick. The pose is already in stage space, not world space.
    if(!Skip&&N.Exit!=4)
    {
        S.Pose("OneAtTheTop",Sit,Rot(0,180,0));
        if(N.Threads==3)
        {
            if(Free0<.999)S.Perform("OneAtTheTop","Arise",Free0*1.5f,1,false);
            else S.Perform("OneAtTheTop","Breathe",N.BeatTime-1.23f);
        }
        else if(N.Exit==2)S.Perform("OneAtTheTop","Manager",FMath::Clamp(N.ExitTime-.53f,0.f,4.69f),1.f,false);
        else if(N.Readiness==2)S.Perform("OneAtTheTop","Quiet",Seconds());
        else S.Perform("OneAtTheTop","Manager",0.f,1,false);
    }
    auto* Principal=S.Performers.FindRef("OneAtTheTop").Get();
    const auto Fastener=[&](int Index,V Fallback)
    {
        if(!Principal||Skip||N.Exit==4||N.Slider[Index]>=.999)return Fallback;
        static const FName Hooks[]={TEXT("hand_L"),TEXT("hand_R"),TEXT("neck")};
        auto BoneId=Hooks[Index];
        if(Principal->GetBoneIndex(BoneId)==INDEX_NONE)return Fallback;
        V Centre=Sit+Rot(0.,180.,0.).RotateVector(Principal->GetSocketTransform(BoneId,RTS_Component).GetLocation());
        // Tie the third connector to the top of the collar at the nape,
        // keeping it behind the visible jaw and never in front of the eyes.
        if(Index==2)Centre+=V(4.6,1.1,-3.3);
        else Centre+=V(.26,Index==0?1.6:-1.6,2.34);
        return Centre;
    };
    for(int j=0;j<3;j++)
    {
        double Cut=Ease(N.Slider[j]);
        // Lock housings are on the far rim of their floor recess. Leave
        // enough room to stand over the connection without clipping its stem.
        V Base=Locks[j]+U(76.);
        const double Press=1.-Inter(Gap(T.Place,Base),24.,91.);
        const double Stem=1.-.965*Press;
        auto Id=Token(TEXT("Switchboard"),j);
        S.Pose(Id,Base,Rot::ZeroRotator,V(.76,.76,FMath::Max(.012,.85+.08*Wave(Seconds()*4.1+j)-.81*Cut)*Stem));
        FName Eyelet=Token(TEXT("GlassKnot"),j);
        S.Pose(Eyelet,Base+Zed((95+6*Wave(Seconds()*3+j))*Stem),Rot(90.-12.*Stem,0,0),Same((1.-Cut*.97)*Stem));
        S.Hide(Eyelet,Cut>.94);
        // Left wrist, right wrist, neck. Keep the plinth in view for the three cuts.
        V BreakPt=Fastener(j,Captive+V(j==0?-43.:j==1?-35.:4.,j==0?27.:j==1?-28.:0.,j==2?139.:97.));
        FName Terminal0=Token(TEXT("Terminal"),j);
        S.Hide(Terminal0,Cut>.237||Skip||N.Exit==4);
        S.Pose(Terminal0,BreakPt,Rot::ZeroRotator,Same(FMath::Max(.002,.81*(1.-Inter(Cut,0.,.238)))));
        V Latch0=Base+Zed(88.*Stem);
        V BossEye=V(5396.+66*j,j==0?156.:j==1?-156.:9.,775.);
        for(int q=0;q<2;q++)
        {
            V A=q==0?Latch0:BreakPt;
            V C=q==0?BreakPt:BossEye;
            if(q==0)C=FMath::Lerp(C,A,Cut);
            else A=FMath::Lerp(A,C,Inter(Cut,.13,1.));
            auto Knot=Token(TEXT("Umbilical"),j,q);
            S.Hide(Knot,Cut>.974);
            S.Pose(Knot,A,(C-A).Rotation(),V(FMath::Max(.001,(A-C).Size()/536.),.9+.095*Wave(Seconds()*7+j),1.));
        }
    }
    for(int j=0;j<8;j++)
    {
        double Part=Inter(Release,.046*j,.66+.043*j);
        FName Id=Token(TEXT("Redaction"),j);
        S.Hide(Id,Part>.985);
        S.Pose(Id,Captive+V(-72,0,92+j*11.1+117*Part),Rot(77*Part,0,0));
    }
    S.Pose("Vagus",Zed(987*Free0));S.Hide("Vagus",Free0>.98);
    S.Pose("EmptyThrone",Captive+V(18+126*Free0,0,-228.*Free0));
    S.Hide("EmptyThrone",Free0>.8);
    if(auto* Sister=S.Performers.FindRef("OneAtTheTop").Get())
        if(auto* Skin=Cast<UMaterialInstanceDynamic>(Sister->GetMaterial(0)))
        {
            Skin->SetVectorParameterValue("Tint",FMath::Lerp(FLinearColor(.11f,.09f,.15f),FLinearColor(1.15f,.93f,1.1f),float(Release)));
            Skin->SetScalarParameterValue("Nocturne",.95f-.71f*Release);
        }
    S.Hide("OneAtTheTop",Skip||N.Exit==4);
}
void Book::Escape(bool Build)
{
    using namespace Canary;
    // Build the distant gallery in bands underneath the original, live
    // desk shot. Complete every band before the first visible part of the
    // wipe, even on a slow machine or when resuming a checkpoint.
    int Prepared=Build?0:FMath::RoundToInt(S.Times.FindRef("GalleryBuild"));
    const int Already=Prepared;
    int Needed=N.Exit==1 ? FMath::Min(13,int(26.*N.ExitTime)) : 13;
    while(Prepared<Needed)
    {
        if(Prepared<6)Vessels(S,Prepared);
        else if(Prepared<11)
        {
            const int Eye=Prepared-6;
            Retina(S,Eye);Bands(S,Decks,Eye);
        }
        else if(Prepared==11)Strings(true);
        else Reunion(true);
        ++Prepared;
    }
    S.Times.Add("GalleryBuild",float(Prepared));
    // Match the two open sheets to the preceding diary spread. As her
    // gaze rises, the monitor and stamp take the place of the stems of
    // the first shutter. Only this non-interactive insert uses this lens.
    const V PaperEye(657.,414.,140.5),PaperTarget(630.,411.,81.);
    constexpr float PaperLens=77.f;
    if(Build&&N.Exit==1)
        CreatePanel(PaperEye-S.Studio,PaperTarget-S.Studio,PaperLens,1376,774);
    if(S.DeskEye)
    {
        if(N.Exit==1&&N.ExitTime<2.98)
        {
            S.DeskSpill(true);
            const float DeskEnabledAt=S.Times.FindOrAdd("DeskWarmAt",N.Hours);
            // Keep exposure and TAA warm-up, all moving frames and the
            // settling frames. Pausing or resuming cannot skip the first view.
            S.DeskEye->bCaptureEveryFrame=(N.Hours-DeskEnabledAt<.74f)||
                (N.ExitTime>=.145f&&N.ExitTime<=2.79f);
            double Look=Inter(N.ExitTime,.19,2.64);
            V P=FMath::Lerp(PaperEye,V(668.,421.,153.),Look);
            V At=FMath::Lerp(PaperTarget,V(571.,428.,129.),Look);
            S.DeskEye->FOVAngle=FMath::Lerp(PaperLens,70.f,float(Look));
            S.DeskEye->SetRelativeLocationAndRotation(P-S.Studio,(At-P).Rotation());
        }
        else if(S.DeskEye->bCaptureEveryFrame||!S.DeskOffscreen.IsEmpty()||!S.DeskFill.IsEmpty())
        {
            S.DeskEye->bCaptureEveryFrame=false;
            S.DeskSpill(false);
        }
    }
    bool Gone=N.Exit==3;
    for(int j=0;j<9;j++)
    {
        S.Perform(Token(TEXT("NightDesk"),j),j%2?"Office":"Tapping",Seconds()+j*.512,.85f);
    }
    for(int i=0;i<5;i++)
    {
        double Q=Shutter(i);
        auto Name=Token(TEXT("RakingLight"),i);
        S.Hide(Name,Gone||Q<.13||N.Threads>=3);
        TurnEye(S,i,N,T.Place,Q,Seconds());
    }
    for(int i:{18,19,20,21,22,23})
    {
        auto K0=Token(TEXT("BoundShelf"),i);
        if(i==23)S.Hide(K0,true); // the two driven door leaves have one shared sweep
        else if(N.Threads==3)
        {
            auto& L=*Decks.FindByPredicate([&](const Spine& A){return A.Id==i;});
            S.Hide(K0,Free(N)>.978);
            S.Pose(K0,L.At-Zed(1093.*Free(N)));
        }
    }
    for(int j:{-1,1})
    {
        auto SideLeaf=j==1?"RetinaB":"RetinaA";
        S.Pose(SideLeaf,V(4040,187.*j*OpenDoor(N),164));
        S.Hide(SideLeaf,N.Readiness==2||N.Exit==2);
    }
    if(N.Readiness==2||N.Exit==2)
    {
        for(int j:{16,17})S.Hide(Token(TEXT("BoundShelf"),j),true);
    }
    if(N.Exit==2||N.Exit==4)
        for(int j:{18,19,20})S.Hide(Token(TEXT("BoundShelf"),j),true);
    if(Already>=12)Strings(false);
    if(Already>=13)Reunion(false);
    if(N.Exit==1)
    {
        double Relief=Inter(N.ExitTime,2.69,4.41);
        MoveCamera(FMath::Lerp(V(-216,-119,227),T.Track,Relief),FMath::Lerp(Eyes[0].At,T.Aim,Relief),58.+14*Relief);
    }
    if(N.Exit==2)
    {
        // The face comes into focus ahead of the cords. Pull back along
        // a wrist so the player sees where to break the first connection.
        double Hug=InOut(N.ExitTime,0.,1.52f,3.38f,5.22f);
        V P=FMath::Lerp(T.Track,Captive+V(-229,-31,131),Hug);
        V Point=FMath::Lerp(T.Aim,Captive+V(-11.,-2.,103.),Hug);
        MoveCamera(P,Point,72.-32.*Hug);
    }
}

namespace Canary
{
static void Garden(AShiftScenery& S)
{
    Joinery B;
    // The ribs and blinds of the last meeting room are also the imposts and
    // panes of the archway. They keep their spacing as they lift into the skyline.
    for(int j=0;j<9;j++)
    {
        double X=5657.+j*294.;
        for(double s:{-1.,1.})
        {
            V A(X,s*366,144),C(X,s*366,643);
            B.Line(A,C,24.,j%2?Drape:0x443056);
            for(double h:{17.,429.,477.})B.Line(A+Zed(h),A+Zed(h+23),39,j%2?0xb75852:Cobalt);
            B.Line(C,V(X,0,643),19.,Cobalt);
            for(int i=0;i<7;i++)
                B.Line(A+Zed(i*71+32),A+V(267,0,i*71+32.),11.,j%2?0x344868:0x59375c);
        }
        B.Finish(S,Token(TEXT("ShiftingWall"),j));
        for(double s:{-1.,1.})
        {
            V Base(X,s*348,148);
            B.Tube(Base,Base+Zed(353.),33,23,Paper,3,12);
            B.Tube(Base+Zed(337.),Base+Zed(382.),34.,45.,0xf6a55e,3);
            B.Cable(Base+Zed(371),Base+Zed(624),V(X,81*s,701),V(X,0,748),24,0xf8d19e,17,3);
            B.Cable(Base+Zed(371)+Side(-37*s),Base+Zed(586)+Side(-37*s),V(X,89*s,659),V(X,0,701),6.,Sun,13,2);
            B.Line(V(X,0,705),V(X,0,642),3.,Warm,4);
            B.Ellipse(V(X,0,634),Same(25),Neon,2);
            B.Line(V(X,s*231,164),V(X+291,s*231,164),5.,0xffdb95,2);
        }
        B.Finish(S,Token(TEXT("Viaduct"),j));
    }
    FRandomStream Toss(754376);
    for(int j=0;j<47;j++)
    {
        V P(5690.+j*161,(j%2?1:-1)*Toss.FRandRange(770,4150),Toss.FRandRange(-890.,-416.));
        double R=Toss.FRandRange(71,186),H=Toss.FRandRange(383,1433);
        uint32 Cap=j%3==1?0xb3545c:j%3==2?0x366674:0x644477;
        B.Tube(P-Zed(981),P+Zed(H),R,R*.98,0xe8b180,0,12);
        B.Tube(P+Zed(H),P+Zed(H+R*1.93),R*1.17,3.,Cap,0,12);
        B.Tube(P+Zed(H-58),P+Zed(H-31),R*1.1,R*1.1,0xffc477,3,12);
        B.Ellipse(P+Zed(H+R*1.93),Same(23),Warm,2,8,5);
        B.Line(P+Zed(H+R*1.94),P+Zed(H+R*2.66),2.,Warm,2);
        B.Triangle(P+Zed(H+R*2.62),P+Zed(H+R*2.17),P+V(17,133,H+R*2.35),j%2?Paper:Red);
        for(int k=0;k<8;k++)
        {
            V V0=P+About(k*UE_PI/4,R*.964,H-196);
            B.Line(V0,V0+Zed(81),14.,0xffdb99,2);
        }
        if(j%8==0)B.Finish(S);
    }
    B.Finish(S,"DistantSpires");
    for(int j=0;j<6;j++)
    {
        for(int k=0;k<12;k++)
        {
            V P(6779.+(k%6)*556.+Toss.FRandRange(-245.,176.),(k%2?1:-1)*Toss.FRandRange(540.,1960.),-139.+Toss.FRandRange(-190.,76.));
            double Size=Toss.FRandRange(139.,413.);
            for(int n=0;n<3;n++)
                B.Ellipse(P+V((n-1)*Size,6.*n,31.*n),V(2.3,2.7,1.13+(n==1?.71:0.))*Size,
                    j%2?0xffd7be:0xebdcde,3,15,9);
        }
        B.Finish(S,Token(TEXT("FrontCloud"),j));
    }
    // The bridge and the apartment-scale set share a horizon in camera space.
    // The jambs come to rest at the same projected spacing as the real sash.
    // The last row of archive towers sinks behind the sill as the view opens.
    B.Face({9001,-2500,2600},{9001,2500,2600},{9001,2500,-1530},{9001,-2500,-1530},Pure,0,1,19);
    B.Finish(S,"GlassSea");
    auto* DawnInk=LoadObject<UMaterialInterface>(nullptr,TEXT("/Game/NightShift/Press/M_Daybreak.M_Daybreak"));
    auto* SillHorizon=Cast<UProceduralMeshComponent>(S.Parts.FindRef("GlassSea").Get());
    if(SillHorizon&&DawnInk)
    {
        auto* Dye=UMaterialInstanceDynamic::Create(DawnInk,S.EchoRoot);
        Dye->SetVectorParameterValue("Stand",FLinearColor(S.Studio.X,S.Studio.Y,S.Studio.Z+164.));
        Dye->SetScalarParameterValue("Room",-.19f);
        SillHorizon->SetMaterial(0,Dye);
    }
    // The columns at the sides are the last open pages of the ledger. They
    // fold into a two-panel blind, physically closing the gaps at the edges.
    for(int j:{-1,1})
    {
        double s=j;
        B.Family=19;
        B.Block({0,0,226},{13,6.6,472},0x82493e);
        B.Block({2,s*39,189},{14,72.6,416},j>0?0xf4bb85:0xd4996c);
        if(j>0)
        {
            // Align the side sash and its broad sill to the west return. The
            // folded jambs open below, above and to the right of the glass.
            B.Block({2,119,37},{12,94,81},0xe8a67f);
            B.Block({2,119,422},{12,94,265},0xe9ad80);
            B.Block({-3,77,181},{15,3.4,221},0x875346);
            B.Block({4,592,197},{18,861,647},0xf3b07f);
            B.Block({-4,163,182},{15,3.3,222},0xb87951);
            B.Family=13;
            B.Block({-10,119,75},{24,89,7.2},0x773833);
        }
        else
        {
            B.Family=13;
            B.Block({7,-532,196},{25,922,643},0xa56851);
        }
        B.Family=13;
        B.Block({-4,s*5,178},{13,6,144},0xd4834a);
        B.Block({-2,s*37,4},{13,74,8},0x63333c);
        B.Finish(S,j>0?"RightJamb":"LeftJamb",nullptr,V(8377,96*s,164));
    }
    // The chapter ends just beyond the last traversable plank. Continue
    // the grain to the ledge, without changing the collision or destination.
    B.Family=13;
    B.Block({8251.,0.,133.75},{292.,596.,60.},0xb48f7f);
    // The seams reach the window wall at the same pitch as the office tiles.
    for(int I=-3;I<=3;++I)B.Block({8349.5,-17.+I*80.,163.86},{92.,.53,.12},0x784e49);
    B.Finish(S,"BridgeApron");
    // The waiting bench and split-leaf plant have counterparts on the
    // miniature sill. Mirror the planted office coordinates about the window,
    // so their silhouettes are already present when the shot crosses scales.
    B.Family=12;
    B.Round({0,0,25},V(175.,71.,47.),3.4,0xdf7968,1.5,12);
    B.Round({0,33.,62.},V(175.,12.4,34.),2.,0xa65051,1.,12);
    B.Finish(S,"ArrivalBench",nullptr,V(8204.,226.4,164.));
    B.Family=14;
    B.Tube({0,0,0},{0,0,25},13,18,0x9a483f);
    B.Tube({0,0,23},{0,0,28},19,19,0xcb7756);
    B.Tube({0,0,28},{0,0,28.4},16,16,0x432638);
    for(int K=0;K<21;++K)
    {
        // The silhouette is folded out of veined paper. The overlap echoes
        // the real leaves next to the sofa, avoiding a late pop on the cut.
        double A=K*2.4;
        V Rad=Radial(A),Wide0=Radial(A+UE_HALF_PI);
        double H=86.-K*2.46;
        V P=Zed(H)+Rad*(6.+K*1.1);
        B.Tube(Zed(25),P,1.12,.61,0x264735,13,6);
        uint32 Leaf0=K%3==0?0x59782a:K%3==1?0x386934:0x7e971b;
        double Length=17.+(K%4)*1.8;
        auto F=[&](double U0,double W0)
        {
            return P+Rad*(Length*U0)+Wide0*(W0*11.2*FMath::Sin(UE_PI*FMath::Pow(U0,.78)))+
                Zed((K<4?16.:6.)*FMath::Sin(U0*2.45)-U0*U0*21.-4.*FMath::Abs(W0));
        };
        for(int J=0;J<6;++J)
        {
            double A0=J/6.,A1=(J+1)/6.;
            for(double Sign:{-1.,1.})
            {
                V a=F(A0,0.),b=F(A1,0.);
                V c=F(A1,Sign),e=F(A0,Sign);
                float Lit=Sign>0?1.04f:.70f;
                if(J==0)B.Triangle(a,b,c,Leaf0,Lit,15);
                else if(J==5)B.Triangle(a,b,e,Leaf0,Lit,15);
                else B.Face(a,b,c,e,Leaf0,0,Lit,15);
            }
        }
    }
    B.Finish(S,"ArrivalFern",nullptr,V(8326.,176.,164.));
    for(double s:{-1.,1.})
    {
        B.Family=13;
        B.Block({0,s*48,52.5},{17,96,105},0x9d674f);
        B.Block({0,s*48,106},{21,96,7},0x793d3e);
        B.Block({-1,s*48,247},{15,96,8},0xb36349);
        B.Block({1,s*48,438},{17,96,375},0xc48b61);
        B.Block({0,s*2.,175},{12,4.4,142},0x834944);
        B.Block({0,s*75,186.5},{2,1.4,115},0x8e5345);
        for(int i=0;i<5;i++)
        {
            B.Local({-9,s*48,245.-4.7*i},Rot(24,0,0));
            B.Block({0,0,0},{7.3,96,1.39},i%2?0xe6ab61:0xe4a56b);
        }
        B.Local({});B.Family=0;
    }
    B.Finish(S,"LaterFrame",nullptr,V(8377,0,164));
    for(int k=-8;k<=8;k++)
    {
        double Y0=k*69.+6.,Z0=238.+39.*Wave(4.68*k)+54.*FMath::Abs(k)/6.;
        B.Round(V(8503,Y0,Z0-178),V(41,64,354),6,k%3?0xa6758b:0xc68c8e,3,19);
        for(int row=0;row<3;++row)
            B.Block(V(8480,Y0,Z0-19.-row*26),V(3,35.,7),0xfacf99);
    }
    B.Finish(S,"LastBlocks");
    for(int j=0;j<2;j++)
    {
        if(auto* Model=S.ActorBody(j?"RunRin":"RunYao",j?TEXT("Rin"):TEXT("Yao"),V::ZeroVector,Rot::ZeroRotator))
            Model->SetBoundsScale(1.5f);
    }
}
}
void Book::Reunion(bool Build)
{
    using namespace Canary;
    if(Build)Garden(S);
    double Clip=Seconds();
    bool Together=N.Exit==4||N.Exit==3;
    double Escape0=Chase(T,N);
    for(int j=0;j<9;j++)
    {
        double Flower=Inter(Escape0,.078*j,.255+.072*j);
        auto WallId=Token(TEXT("ShiftingWall"),j),ArcId=Token(TEXT("Viaduct"),j);
        S.Hide(WallId,Flower>.995);
        S.Pose(WallId,Zed(396*Flower),Rot::ZeroRotator,V(1.,1.+.99*Flower,1.));
        S.Hide(ArcId,Flower<.003);
        S.Pose(ArcId,Zed(186*(1.-Flower)),Rot::ZeroRotator,V(1.,1.+.45*(1.-Flower),1.));
    }
    for(int j=0;j<6;j++)
    {
        double A=Inter(Escape0,.055*j,.35+j*.068);
        auto Id=Token(TEXT("FrontCloud"),j);
        S.Hide(Id,A<.02);
        S.Pose(Id,V(79*Wave(Clip*.175+j),66*Wave(Clip*.261+j),-1190*(1-A)+51*Wave(Clip*.35+j)));
    }
    S.Hide("RunRin",!Together);S.Hide("RunYao",!Together);
    if(!Together)return;
    bool Run=N.Exit==3;
    const double Unfold=Run?Inter(T.Place.X,6920.,8134.):0.;
    // The returned room starts to form at the same rate as its jambs fold in.
    const double ReturnLight=Run?Inter(T.Place.X,7590.,8125.):0.;
    S.Pose("ArrivalFern",Zed(-111.*(1.-ReturnLight)),Rot(0,12.*(1.-ReturnLight),0));
    S.Pose("ArrivalBench",Zed(-86.*(1.-ReturnLight)));
    const double Wide=1.+1.96*(1.-Unfold);
    const double Tall=1.+1.61*(1.-Unfold);
    S.Pose("LaterFrame",V::ZeroVector,Rot::ZeroRotator,V(1.,Wide,Tall));
    for(int J:{-1,1})
    {
        S.Pose(J>0?"RightJamb":"LeftJamb",Side(J*96.*(Wide-1.)),Rot::ZeroRotator,V(1.,1.,Tall));
    }
    S.Pose("LastBlocks",Zed(-226.*Inter(Unfold,.18,.94)));
    if(auto* Glass0=Cast<UProceduralMeshComponent>(S.Parts.FindRef("GlassSea").Get()))
        if(auto* Dye=Cast<UMaterialInstanceDynamic>(Glass0->GetMaterial(0)))
            Dye->SetScalarParameterValue("Room",float(-.193-.435*Escape0-.45*Unfold));
    if(Run&&T.Place.X>6560.&&!S.Times.Contains("WestWindowReady"))
    {
        // Render the outgoing theatre with its own exposure, while warming
        // the actual office light stream. Do not advance the story clock.
        S.Times.Add("WestWindowReady",1.f);
        G.SetLighting(7,true);
    }
    double Meet=Join(N);
    V Ground0=Run?T.Place:SideBySide;
    for(int j=0;j<2;j++)
    {
        auto Id=j?"RunRin":"RunYao";
        V Arrive=Ground0+Side(j?-38:38);
        V Begin=j?N.Standby:Captive;
        V Dst=Run?Arrive:FMath::Lerp(Begin,Arrive,Meet);
        double Face0=Run?0.:LerpD((Arrive-Begin).Rotation().Yaw,0.,Inter(Meet,.62,.997));
        if(!Run)Face0=LerpD(j?N.Run:180.,Face0,Inter(N.ExitTime,0.,.41));
        S.Pose(Id,Dst,Rot(0,Face0,0));
        if(Run&&N.Walk>.02)
            S.Perform(Id,j?"HoldEast":"HoldWest",N.Walk);
        else if(!Run&&N.ExitTime<2.53)
            S.Perform(Id,"Walk",V::Dist(Begin,Dst)/80.);
        else S.Perform(Id,j?"ReachEast":"ReachWest",Run?1.07f:FMath::Max(N.ExitTime-2.53f,0.f),1.f,false);
        if(auto* Model=S.Performers.FindRef(Id).Get())
            if(auto* Coat=Cast<UMaterialInstanceDynamic>(Model->GetMaterial(0)))
            {
                Coat->SetScalarParameterValue("Nocturne",float(.61-.56*Escape0-1.03*ReturnLight));
                Coat->SetVectorParameterValue("Tint",FMath::Lerp(FLinearColor(1.07f,1.022f,1.09f),
                    FLinearColor(.825f,.711f,.667f),float(ReturnLight)));
            }
    }
    if(N.Exit==4)
    {
        double Hold=InOut(N.ExitTime,1.74f,2.74f,3.52f,4.17f);
        auto CloseView=FMath::Lerp(T.Track,SideBySide+V(-368,-164,136),Inter(N.ExitTime,0.,2.17));
        V Eye=FMath::Lerp(CloseView,SideBySide+V(-133,-17,121),Hold);
        V Look=FMath::Lerp(FMath::Lerp(T.Aim,SideBySide+V(174,0,113),Inter(N.ExitTime,0.,2.24)),SideBySide+V(10,0,99),Hold);
        MoveCamera(Eye,Look,72-16*Hold);
    }
}
}
