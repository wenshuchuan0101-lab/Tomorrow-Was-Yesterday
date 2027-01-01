#include "ShiftBook.h"
#include "ShiftTravelMesh.h"
#include "Components/SkeletalMeshComponent.h"

namespace Notebook
{
namespace Pendulum
{
constexpr double Angle[]={0.,5.93,11.74,15.67,20.88};
constexpr double Beam=340.;
constexpr double GateHeight=483.;
constexpr double Width0=874.;
constexpr uint32 Ribbon=0xb54852,Plum=0x723556,DarkTeal=0x2d5360,SkyDye=0x449396;
static V Basket={1193,-1012,205};
static V Place(double Angle0,V Local){return Rot(0,0,Angle0).RotateVector(Local);}
static V Cradle(const FSketchbook& N)
{
    double Beta=N.Slider[2];
    double Across=Inter(Beta,.42,1.);
    return V(1955.-948*Across,810.+338*Across,216.-452.*Inter(Beta,.02,.58));
}
static V Ledger(const FSketchbook& N)
{
    return Place(N.Incline,V(327,1102,0));
}
static V LastSeat(const FSketchbook& N)
{
    return Place(N.Incline,V(394,1644,35));
}
static V Folio(const FSketchbook& N,int I)
{
    return I==0?Place(N.Incline,V(277,62,0)):I==1?Basket:Cradle(N);
}
static V Gate(){return {343,-1511,GateHeight};}
static double Open(const FSketchbook& N)
{
    return FMath::Clamp(double(N.Incline)/Angle[4],0.,1.);
}
static double Fold(const FSketchbook& N)
{
    return Ease(N.Slider[1])*(1.-Inter(N.Slider[2],.0,.36));
}
static bool Poised(const FSketchbook& N)
{
    return N.Clamps==3&&N.Slider[0]>2.99f;
}
static double Change(double Steps)
{
    int I=FMath::Clamp(int(Steps),0,3);
    return LerpD(Angle[I],Angle[I+1],Ease(Steps-I));
}
static double Final(const FSketchbook& N){return N.Exit==1?Inter(N.ExitTime,1.21,6.81):0.;}
static double NearSide(const FSketchbook& N){return Place(N.Incline,V(0,1370.,0)).Y;}
static void RecallSpot(FOfficeTrip& T,const FSketchbook& N)
{
    if(T.CheckDeck==0)
    {
        double Y=N.Clamps==0&&N.Held==0?0.:N.Held==2?-977.:N.Clamps==1?849.:N.Clamps==2?779.:1084.;
        T.Check=Place(N.Incline,V(408,Y,0.));
    }
    if(T.CheckDeck==4)T.Check=Cradle(N);
}
}
void Book::PalacePlan()
{
    using namespace Pendulum;
    Rot Pitch0(0,0,N.Incline);
    Shelf(0,V(Beam,0,0),{Width0,2740,144},0xaf6b4b,6,Pitch0).Cloth=true;
    // A fixed mezzanine. At first the knee of the shelf is above jump height.
    // Work pulls down the near side; only then does the far edge reach the shelf.
    Shelf(1,Basket,{611,646,152},0x386f79,0);
    // The folded memo is a real variable-slope inclined plane. The installed screw
    // and moving hanger share the same angle as the collision plane.
    double Alpha=Fold(N);
    Rot Slope(86.4-65.55*Alpha,0.,0.);
    V Pivot(778,811,-FMath::Tan(FMath::DegreesToRadians(double(N.Incline)))*811.);
    auto& Page=Shelf(2,Pivot+Slope.Vector()*440.,{880,222,41},0xf6c677,7,Slope,Alpha>.775);
    Page.Cloth=true;Page.BlockHead=false;
    // The lower edge of the portfolio folds down after it has been collected.
    double Handed=Ease(N.Slider[3]);
    Rot Back(80.-62.1*Handed,0,0);
    V Far=Basket+V(-300,0,0);
    auto& Flap=Shelf(3,Far-Back.Vector()*158.,{316,220,24},0x7eac96,4,Back,Handed>.98);
    Flap.BlockHead=false;
    Shelf(4,Cradle(N),{522,390,112},0x4a7c81,10).Cloth=true;
    Shelf(5,LastSeat(N),{394,316,84},0xe09b52,2,Pitch0,Poised(N)).Cloth=true;
}
void Book::PalaceKey()
{
    using namespace Pendulum;
    if(!N.Afoot||N.Clamps>=3){N.Hint=2.4f;return;}
    if(N.Held)
    {
        if(Close(Ledger(N),161,157)&&T.Ground==0)
        {
            N.LastBeat=N.Held;
            N.Held=0;N.Clamps++;N.Hint=0;N.Mark[11]=0;N.Mark[13]=0;
            N.BeatTime=0;N.Idle=0;N.TargetAngle=Angle[N.Clamps];
            MarkPoint(T.Place,0);RecallSpot(T,N);
            AdvanceStep(N.Clamps);
            G.Sound("Press",.58f,ESoundBus::FX,.77+.056*N.Clamps);
            return;
        }
        N.Hint=2.7f;return;
    }
    int idx=N.Clamps;
    const int Standings[]={0,1,4};
    if(T.Ground==Standings[idx]&&Close(Folio(N,idx),151,121))
    {
        N.Held=idx+1;
        MarkPoint(Deck(T.Ground)->At,T.Ground);RecallSpot(T,N);
        N.Idle=N.BeatTime=N.Hint=0;N.Mark[12]=0;
        G.Sound("Paper",.7f);
        if(idx>0)G.Sound("Latch",.42f);
        Save();
    }
    else N.Hint=2.7f;
}
void Book::PalaceTime(float Dt)
{
    using namespace Pendulum;
    if(N.Exit==2)
    {
        if(N.ExitTime>3.12f){N.Exit=0;N.ExitTime=0;N.Idle=0;Save();}
        return;
    }
    if(N.Exit==1)
    {
        // Do not hand the reader the outcome here. Leave the second page face down.
        N.Slider[0]=FMath::Min(4.f,N.Slider[0]+Dt*.645f);
        N.Incline=Change(N.Slider[0]);
        T.Place=Place(N.Incline,N.Standby);
        T.Yaw=-90;N.Walk=0.;
        if(N.ExitTime>=1.29f&&!N.Mark[10])
        {
            N.Mark[10]=1;G.Sound("Latch",.74f);G.Sound("Wing",.62f);
        }
        if(N.ExitTime>7.01f)NewJournal(5);
        return;
    }
    N.Slider[0]=FMath::Min(float(N.Clamps),N.Slider[0]+Dt*.591f);
    N.Incline=Change(N.Slider[0]);
    double PaperOp=FMath::Clamp((N.Slider[0]-1.243f)/.757f,0.f,1.f);
    N.Slider[1]=PaperOp;
    if(N.Held==2)N.Slider[3]=FMath::Min(1.f,N.Slider[3]+Dt*1.55f);
    if(N.Held==3)
    {
        N.Slider[2]=FMath::Min(1.f,N.Slider[2]+Dt*.417f);
        if(N.Slider[2]>.39&&!N.Mark[12])
        {
            N.Mark[12]=1;G.Sound("Tumbler",.55f);
        }
    }
    if(N.Clamps&&!N.Mark[11]&&N.Slider[0]>N.Clamps-.11)
    {
        N.Mark[11]=1;G.Sound("Keys",.51f);
        Save();
    }
    if(N.Afoot&&T.Ground==0&&T.CheckDeck!=0)
    {
        MarkPoint(T.Place,0);RecallSpot(T,N);
        Save();
    }
    if(N.Clamps==1&&!N.Held&&T.Ground==0&&T.Place.Y<-756&&!N.Mark[13])
    {
        N.Mark[13]=1;T.Check=Place(N.Incline,V(568,-927,0));Save();
    }
    if(!N.Mark[13])RecallSpot(T,N);
    if(T.Ground==4&&N.Held==3&&N.Slider[2]>.998f)T.Check=Cradle(N);
    if(N.Clamps<3)return;
    // A deliberate final jump is the only action that can put the sister
    // on the threshold. No automatic footswitch, timed win or fourth prop.
    if(Poised(N)&&!N.Afoot&&T.Jumped&&T.Speed.Z>40.&&T.Place.Y>NearSide(N)-260.)N.Mark[8]=1;
    if(N.Afoot&&T.Ground==0)N.Mark[8]=0;
    if(T.Ground==5&&N.Afoot&&N.Mark[8])
    {
        N.Exit=1;N.ExitTime=0;N.Hint=0;G.Held.Reset();N.TargetAngle=Angle[4];
        N.Standby=Rot(0,0,N.Incline).UnrotateVector(T.Place);
        Count("Counterweight",TEXT("最后一格，没有图纸可放了。"));
        G.Sound("Press",.51f,ESoundBus::FX,.65f);Save();
    }
}
V Book::PalaceGoal()const
{
    using namespace Pendulum;
    if(N.Clamps>=3)return LastSeat(N)+Zed(51.);
    if(N.Held)
    {
        if(N.Held==2&&T.Place.X>790)return V(685,-1012,94);
        if(N.Held==3&&T.Ground==4)return Cradle(N)+Zed(86.);
        return Ledger(N)+Zed(81);
    }
    if(!N.Clamps)return Folio(N,0)+Zed(114);
    if(N.Clamps==1)
    {
        if(T.Place.Y>-759.)return Place(N.Incline,V(631,-1052,69));
        return Basket+Zed(88);
    }
    if(T.Ground==0||T.Place.X<895.)return Place(N.Incline,V(879,812,79));
    return Cradle(N)+Zed(119);
}
void Book::PalaceUI(FShiftDraw& D)
{
    using namespace Pendulum;
    bool Help=N.Hint>0||N.Idle>6.9;
    if(N.Clamps>=3)
    {
        if(!Poised(N))return;
        if(T.Place.Y>982.&&N.Afoot)EchoAt(D,LastSeat(N)+Zed(85),true,TEXT("_"));
        if(Help)Whisper(D,TEXT("只差最后一点重量。"));
        return;
    }
    if(N.Held)
    {
        if(T.Ground==0&&Close(Ledger(N),161,157))EchoAt(D,Ledger(N)+Zed(146));
        else if(Help&&N.Held==3&&N.Slider[2]<.99)Whisper(D,TEXT("别松手，缆车要下去了。"));
        else if(Help)Whisper(D,TEXT("放到右边的秤盘。"));
        return;
    }
    V Paper0=Folio(N,N.Clamps);
    if(Close(Paper0,151,121)&&N.Afoot)EchoAt(D,Paper0+Zed(161));
    else if(N.Clamps==1&&T.Place.Y<-680&&T.Place.X>486&&T.Ground==0)
        EchoAt(D,Basket+V(-194,0,43),true,TEXT("_"));
    else if(N.Clamps==2&&T.Ground==2&&T.Place.X>1250)
        EchoAt(D,Cradle(N)+V(-131,0,32),true,TEXT("_"));
    if(!Help)return;
    if(!N.Clamps)Whisper(D,TEXT("先帮她交这份稿。"));
    else if(N.Clamps==1)Whisper(D,TEXT("另一头翘起来了，跳上书架。"));
    else if(N.Clamps==2)Whisper(D,TEXT("顺着展开的稿纸上去。"));
}

namespace Pendulum
{
// The pinions, birthday candles and filing towers use the same scalloped roofs.
// Silhouettes are deliberately quiet in the arc through which both arms swing.
static void Turret(Joinery& B,V Base,double R,double H,uint32 Cap,uint32 Stone,int Flavour=0)
{
    V CrownPt=Base+Zed(H);
    B.Tube(Base,CrownPt,R,R*.933,Stone,0,16);
    for(double h:{.08,.61,.67,.94,1.})
        B.Tube(Base+Zed(H*h-7),Base+Zed(H*h+7),R*1.04,R*1.08,h>.9?Warm:Cap,4,16);
    for(int j=0;j<9;j++)
    {
        double Heading=j*UE_TWO_PI/9.;
        V Start=Base+About(Heading,R*.97,.731*H);
        B.Line(Start,Start+Zed(.122*H),.085*R,j%3||Flavour?Neon:0x874352,j%3?2:0);
        if(!Flavour)B.Line(Start-Zed(.309*H),Start-Zed(.157*H),.097*R,Plum);
    }
    B.Tube(CrownPt-Zed(4),CrownPt+Zed(R*.38),R*1.24,R*.92,Cap,0,16);
    B.Tube(CrownPt+Zed(R*.38),CrownPt+Zed(R*2.06),R*.92,3.,Cap,0,16);
    for(int j=0;j<8;j++)
        B.Line(CrownPt+About(j*UE_PI/4,R*.922,.38*R),CrownPt+Zed(R*2.07),2.,0xf4a94e,4);
    B.Ellipse(CrownPt+Zed(2.05*R),Same(.21*R),Neon,4,10,6);
    B.Line(CrownPt+Zed(2.01*R),CrownPt+Zed(2.819*R),1.81,Sun,4);
    B.Triangle(CrownPt+Zed(2.81*R),CrownPt+Zed(2.26*R),CrownPt+V(-.37*R,.79*R,2.43*R),Flavour?Paper:Ribbon,1.,3);
}
static void Fondant(Joinery& B,V P,double Unit)
{
    B.Local(P,Rot::ZeroRotator,Same(Unit));
    B.Tube(Zed(-15),Zed(4),123,137,0xe29262,4,40);
    for(int tier=0;tier<2;tier++)
    {
        double R=tier?68.:109.;
        double Base=tier*65.;
        B.Tube(Zed(Base),Zed(Base+66),R,R,tier?Paper:Ribbon,0,44);
        B.Tube(Zed(Base+52),Zed(Base+68),R+3,R+1,0xffdc94,3,44);
        for(int j=0;j<24;j++)B.Ellipse(About(j*UE_TWO_PI/24.,R,Base+49),V(13.,13.,18.),Paper,3,7,4);
    }
    for(double s:{-1.,0.,1.})
    {
        auto P0=V(s==0?15:-6,32*s,133);
        B.Line(P0,P0+Zed(57),5,0x53868d);
        for(int j=0;j<4;j++)B.Line(P0+Zed(4.+14*j),P0+Zed(9.+14*j),5.6,Paper);
        B.Ellipse(P0+Zed(72.),V(13,13,22),Neon,2);
        B.Tube(P0+Zed(77.),P0+V(-3,2,95),6.,0.,Sun,2);
    }
    B.Local(V::ZeroVector);
}
// The home side opens toward a rose window. The office side is a working
// book press. The courtyards and gear housings are all below the walkable
// surface, grouped with the tilting bridge instead of world space.
static void Arcades(Joinery& B)
{
    for(int s:{-1,1})
    {
        uint32 Stone=s<0?0xc86c52:0x315c71;
        uint32 Dark=s<0?0x7d3453:0x253956;
        uint32 Lamps=s<0?0xffd88f:0x6dbabf;
        V Bay(340,s*772.,-276.);
        B.Round(Bay,{757,1164,301},18,Dark,9.,13);
        B.Round(Bay-Zed(142.),{769,1178,27},16,Stone,6.,13);
        B.Round(Bay-Zed(153.),{779,1182,11},13,0xd88d50,3.,16);
        B.Round(Bay+Zed(123.),{793,1182,37},17,Stone,5.,13);
        // Arcade bays cut the facade into a repeating rhythm; the end bays
        // step upward to frame each actual landing.
        for(int side0:{-1,1})
        {
            V Wall=Bay+U(383.*side0);
            for(int k=-2;k<=2;++k)
            {
                V Q=Wall+Side(224.*k);
                B.Round(Q,V(18,190,252),5,Stone,3.,13);
                B.Round(Q+U(10*side0)-Zed(4.),V(4,156,206),2,Dark,1.,14);
                for(double rim:{-1.,1.})
                {
                    V A=Q+U(14.*side0)+Side(rim*65.);
                    B.Tube(A-Zed(121),A+Zed(42),8.,6.,0xffad62,16,9);
                    for(double h:{-102.,41.})B.Tube(A+Zed(h),A+Zed(h+12),11,12,0x965454,16,9);
                    B.Cable(A+Zed(46),A+Zed(94),Q+V(side0*14.,rim*24.,90),Q+V(side0*14.,0,109),7.,0xffb465,8,16);
                    B.Round(Q+U(17.*side0)+Side(rim*20.)-Zed(6.),V(6,24,117),3,Lamps,1.,18);
                }
            }
            for(double y:{-550.,-336.,-112.,112.,336.,550.})
            {
                V P=Wall+Side(y);
                B.Line(P-Zed(163),P+Zed(140),14,Stone,13);
                B.Tube(P-Zed(187),P-Zed(151),19,28,0xc88b58,16,10);
            }
        }
        for(int k=0;k<3;++k)
        {
            V Q(340,s*(1228-237*k),-439.);
            B.Round(Q-Zed(89+73.*k),{651,257,178.+146*k},9,Stone,6.,13);
            B.Round(Q-Zed(167+146.*k),{673,269,27},9,Dark,4.,14);
            B.Round(Q-Zed(179+146.*k),{682,276,9},6,0xdf954e,2.,16);
        }
        // Split inset guard bands in the deck distinguish the two sides but
        // do not form signs or extra UI targets.
        for(int j:{-1,1})
        {
            for(int k=0;k<6;++k)
            {
                V P(340+j*348.,s*(254.+189*k),2.2);
                B.Round(P,V(47,185,2.2),8,k%2?Dark:Stone,.76,13);
                B.Triangle(P+V(-19,-s*57.,1.4),P+V(19,-s*57.,1.4),P+V(0,s*36.,1.4),k%2?0xe2a657:0xffc785,1,16);
            }
            B.Line({340+j*320.,s*166.,2.},{340+j*320.,s*1297.,2.},1.8,0xf7b366,16);
        }
    }
    for(int j:{-1,1})
    {
        V Hub(340+j*503.,0.,0.);
        // The pointer rotates about exactly the same axis as the beam.
        V End=Hub+U(j*37.)-Zed(496.);
        B.Line(Hub+U(j*37.),End,11.,0x9c3f43,16);
        B.Tube(End-U(22),End+U(22),74.,74.,0x244356,16,28);
        B.Tube(End-U(26),End+U(26),52.,52.,0xffbc57,16,28);
        B.Tube(End-U(31),End+U(31),34.,34.,0xaa4249,14,28);
    }
}
static void LightWell(Joinery& B,V P)
{
    // A folded sunrise behind the doors, framed rather than projected
    // over the screen. The far wall is backlit, with no text or story clue.
    V O=P+V(0,-484,151);
    for(int k=0;k<18;++k)
    {
        auto Ray0=[&](int i,double R){return O+V(FMath::Cos(UE_PI*i/18.)*R,0,FMath::Sin(UE_PI*i/18.)*R);};
        B.Triangle(O,Ray0(k,393),Ray0(k+1,393),k%2?0xfba754:0xffc86d,1,18);
        B.Line(Ray0(k,381)+Side(4),Ray0(k+1,381)+Side(4),9.,0xe28747,16);
    }
    B.Tube(O+Side(4),O+Side(12),122,122,0xffe79f,2,40);
    for(int s:{-1,1})
    {
        V V0=P+V(493*s,-386,-372);
        B.Round(V0,V(130,639,792),37,0xb95c52,17.,13);
        for(int j=0;j<3;j++)
        {
            V F=V0+V(s*18,303,236-j*224.);
            B.Line(F-Zed(49),F+Zed(49),24.,0xffcb75,18);
            B.Round(F-Zed(73.),V(139,71,19),8,0xe6945a,2,16);
        }
        for(int i=0;i<5;i++)
        {
            double x=s*(562.+108*i);
            V A=P+V(x,-610.,-492.);
            B.Round(A-Zed(987),V(103,142,1921),12,0xac5752,6.,13);
            B.Tube(A-Zed(37),A+Zed(215.-36*i),52,48,0xf59866,13,10);
            B.Tube(A+Zed(210.-36*i),A+Zed(385.-36*i),62,3,0x84405a,14,10);
        }
    }
    // Thick jambs catch the raking light as the doors open.
    for(int j=0;j<3;++j)
    {
        for(int s:{-1,1})
        {
            V A=P+V(s*(181.-j*13.),-85.-91*j,0);
            B.Line(A,A+Zed(399.),13.,0x97404b,13);
            B.Line(A+Side(4.),A+Side(4.)+Zed(399.),6.,0xffb867,18);
        }
        B.Line(P+V(-183.,-82.-91*j,399),P+V(183.,-82.-91*j,399),18.,0xe7a068,13);
    }
}
static void OfficeRise(AShiftScenery& S)
{
    // A cool counterweight beyond the tray. Step the towers down towards
    // the hinge and leave the route to the cable carriage unobstructed.
    Joinery B;
    for(int j=-3;j<=3;++j)
    {
        V A(370+357*j,2996+116*Wave(j*2.6),-1892);
        int Count=11-FMath::Abs(j)*2;
        B.Round(A+Zed(Count*95.-218),V(343,630,Count*190.+436),23,0x203558,13,14);
        for(int k=0;k<Count;++k)
        {
            V F=A+V(0,-331,95.+190*k);
            B.Round(F,V(314,33,177),8,(j+k)%2?0x246377:0x284769,6.,14);
            B.Round(F-Side(18)+Zed(33),V(147,9,43),4,0xf39e54,2.,16);
            B.Block(F-Side(23)+Zed(33),V(137,4,34),k%3?0xc4c69a:0x80c8c4);
            B.Line(F-Side(36)-Zed(32)-U(52.),F-Side(36)-Zed(32)+U(52.),7.,0xd6996a,16);
        }
        V Cap=A+Zed(Count*190.);
        B.Round(Cap,V(364,716,41),17.,0x372d54,8.,13);
        for(int s:{-1,1})
        {
            V F=Cap+V(128*s,-211,14);
            B.Tube(F,F+Zed(127),41,39,0x47789a,13,12);
            B.Tube(F+Zed(124),F+Zed(221),52,1,0xe68754,16,12);
        }
    }
    B.Finish(S,"BalanceArchive");
}
// A ring of elevated galleries ties the distant towers to the city below.
// All of it lies beyond the playable deck and behind its swept envelope.
static void Viaduct(Joinery& B,V StartV,V EndV,double R1,double R2,bool CoolSide)
{
    V Delta=EndV-StartV;
    double D=Delta.Size2D();
    if(D<2.+R1+R2)return;
    uint32 Wall=CoolSide?0x335272:0x995267;
    uint32 Trim=CoolSide?0x5ba0a2:0xe69d62;
    double Lift=FMath::Clamp(D*.318,162.,462.);
    V Reach=(Delta*V(1,1,0)).GetSafeNormal();
    V Inward=V::UpVector.Cross(Reach)*58.;
    V A=StartV+Delta*((R1*.72)/D),E=EndV-Delta*((R2*.72)/D);
    auto Location=[&](double Q){return FMath::Lerp(A,E,Q);};
    auto Spring=[&](double Q){return Location(Q)-Zed(72.+Lift*(1.-FMath::Sqrt(FMath::Max(0.,4.*Q*(1-Q)))));};
    for(int i=0;i<10;++i)
    {
        double p=.5-.5*FMath::Cos(i*UE_PI/10.),q=.5-.5*FMath::Cos((i+1)*UE_PI/10.);
        V L0=Location(p),L1=Location(q);
        V Arch0=Spring(p),Arch1=Spring(q);
        for(double s:{1.,-1.})
        {
            V Dir=Inward*s;
            B.Face(L0+Dir,L1+Dir,Arch1+Dir,Arch0+Dir,Wall,0,1.,13);
            B.Face(Arch0+Dir,Arch1+Dir,Arch1+Dir+Zed(14),Arch0+Dir+Zed(14),Trim,0,1,16);
        }
        B.Face(Arch0+Inward,Arch0-Inward,Arch1-Inward,Arch1+Inward,Wall,0,.77f,13);
    }
    B.Face(A-Inward,E-Inward,E+Inward,A+Inward,Wall,0,1,13);
    B.Tube(A+Inward,E+Inward,12.,12.,Trim,16,7,false);
    B.Tube(A-Inward,E-Inward,12.,12.,Trim,16,7,false);
}
static void Silhouette(Joinery& B,V FloorPt,double Rad,double CrownZ,uint32 RoofDye,uint32 Brick,int Variant)
{
    V Foundation(FloorPt.X,FloorPt.Y,-3346.);
    B.Tube(Foundation,FloorPt+Zed(14),Rad*1.43,Rad*.956,Brick,13,12,false);
    B.Tube(FloorPt-Zed(48.),FloorPt+Zed(29.),1.17*Rad,1.04*Rad,RoofDye,16,12);
    if(Variant!=1)
    {
        Turret(B,FloorPt,Rad,CrownZ-FloorPt.Z,RoofDye,Brick,1);
        return;
    }
    // A stepped book-press silhouette interrupts the line of spires.
    V Cap(FloorPt.X,FloorPt.Y,CrownZ);
    B.Block((Cap+FloorPt)*.5,V(2*Rad,1.82*Rad,CrownZ-FloorPt.Z+4),Brick);
    for(int i=0;i<4;++i)
    {
        B.Block(Cap-Zed(77.*i),V(2.17*Rad,1.98*Rad,27),RoofDye);
        for(double s:{-1.,1.})
        {
            B.Block(Cap+V(s*Rad,0,-37.-77*i),V(10,1.03*Rad,13),0xf7b377);
            B.Block(Cap+V(0.,s*.916*Rad,-37.-77*i),V(1.24*Rad,10,13),0xf7b377);
        }
    }
    B.Block(Cap+Zed(.23*Rad),V(1.54*Rad,1.49*Rad,.47*Rad),Brick);
    B.Tube(Cap+Zed(.454*Rad),Cap+Zed(1.43*Rad),.73*Rad,3,RoofDye,13,4);
}
static void Towers(AShiftScenery& S)
{
    Joinery B;
    OfficeRise(S);
    FRandomStream Dice(581113);
    V Junction[31];
    double Radius[31];
    for(int i=0;i<31;i++)
    {
        double Angular=i*UE_TWO_PI/31.;
        double Roof=Dice.FRandRange(72,164);
        V Out=V(406,0,0)+About(Angular,Dice.FRandRange(3310,5460),Dice.FRandRange(-510,490));
        double H=Dice.FRandRange(820,2250);
        if(Out.Y<-2520)H+=586.;
        if(Out.Y>1720&&FMath::Abs(Out.X-370)<1520)Out.Y+=1450;
        const double PortalLine=-630.+84.*Wave(3*Angular);
        uint32 Tone=Out.Y>360?(i%3?0x2d5979:0x41456b):(i%4==0?0x744961:i%3?0xbd745a:0xe59d69);
        double Crest=FMath::Max(-228.+72*Wave(4.53*i),Out.Z-1770.+H);
        Junction[i]=V(Out.X,Out.Y,PortalLine);
        Radius[i]=Roof;
        Silhouette(B,Junction[i]-Zed(544.),Roof,Crest,i%3?0x344f6d:0x765578,Tone,i%4);
        if(i%6==0)B.Finish(S);
    }
    for(int i=0;i<31;i++)
    {
        int j=(i+1)%31;
        Viaduct(B,Junction[i],Junction[j],Radius[i],Radius[j],Junction[i].Y>210);
    }
    B.Finish(S,"OuterArcades");
    // A single bed of violet atmospheric colour instead of a flat cutoff
    // between the bases of the piers and the underside of the sky.
    B.Tube(V(0,0,-3132),V(0,0,-3125),27700.,27700.,0x35355c,0,48);
    B.Finish(S,"DeepTown");
    // Blocks of confectionery-like archive towers form a paper city deep below.
    for(int i=0;i<63;i++)
    {
        V Origin=About(i*UE_TWO_PI/63.,Dice.FRandRange(2004,4264),Dice.FRandRange(-1500,-804));
        double Q=Dice.FRandRange(86,251);
        B.Block(Origin-Zed(1320),V(1.3*Q,Q,2640),i%2?0x614968:0x9d5b68);
        B.Block(Origin-Zed(21),V(Q*1.34,Q+13,41),0xf9c181);
        for(int k=0;k<7;k++)
            B.Block(Origin+V(-Q*.65,0,-111-k*97.),V(12.,Q*.55,9),k%3?0xffcd7a:0x7f6e91);
    }
    // Fulcrum and plumb line, independent of the swinging timber.
    B.Line(V(-93,0,-89),V(789,0,-89),38.,0x855044,4);
    for(double x:{-143.,855.})
    {
        V Axis(x,0,0);
        B.Tube(Axis-U(40),Axis+U(40),128.,128.,DarkTeal,4,36);
        B.Tube(Axis-U(46),Axis+U(46),96.,96.,Warm,4,36);
        B.Tube(Axis-U(51),Axis+U(51),63.,63.,Ribbon,4,25);
        B.Tube(Axis-Zed(3199),Axis-Zed(94),214.,84.,0xb16158,0,12);
        for(int j=0;j<16;j++)B.Line(Axis+V(0,j*1.76,-166.-j*94),Axis+V(0,1+j*1.76,-176.-j*94),95.+j*4.6,j%4?Plum:Warm,4);
    }
    B.Tube({1193,-1012,-3150},{1193,-1012,58},232.,127.,0x305568,13,12);
    for(int k=0;k<7;k++)
    {
        V F0(1193,-1012,51.-k*212);
        B.Tube(F0-Zed(39),F0,198.,176.,k%3?0x854458:0xe5aa69,16,12);
    }
    B.Round({1193,-1012,42},V(594,616,23),12.,0xd98552,6.,16);
    B.Finish(S,"PanTown");
    // The doors do not move with the beam. The position of the sill is the puzzle.
    auto P=Gate();
    LightWell(B,P);
    B.Block(P+V(0,-340,-1810),V(897,695,3620),0xa74851);
    for(int i=0;i<8;++i)
    {
        double H0=-102.-i*167.;
        B.Block(P+V(0,-341,H0),V(911,708,i%3?21.:41.),i%3?0x9b4659:0xdf844f);
        for(double s:{-1.,1.})
        {
            B.Block(P+V(s*452.,-339.,H0-69),V(8,327,13),0xffcb84);
            B.Block(P+V(0,9,H0-65),V(624,7,11),0xd69760);
        }
    }
    B.Block(P+V(0,-340,-43),V(970,717,86),0xf3c883);
    B.Block(P+V(0,-342,-12),V(864,688,22),0xc06355);
    B.Block(P+V(0,-585,261),V(682,37,536),0xffd889);
    for(double s:{-1.,1.})
    {
        Turret(B,P+V(397*s,-147,-486),139,1133,Ribbon,0xe9be91,0);
        Turret(B,P+V(235*s,-444,-363),119,1282,0x306476,0xefbd8e,0);
        B.Block(P+V(s*263,-119,199),V(137,253,411),0xe6a070);
        for(double d:{48.,128.,206.})B.Line(P+V(s*210,-d,0),P+V(s*210,-d,391),17.,0xb75343);
    }
    for(int j=0;j<27;j++)
    {
        auto Spot=[](int K0){double W=K0*UE_PI/27.;return V(231*FMath::Cos(W),0,391+231*FMath::Sin(W));};
        B.Line(P+Spot(j),P+Spot(j+1),45.,j%2?0xf89e58:Paper);
        B.Line(P+Spot(j)*V(.8,1,.968),P+Spot(j+1)*V(.8,1,.968),7,Neon,2);
    }
    B.Local(P+V(0,-51,444),Rot(0,0,90));
    B.Tube(Zed(-12),Zed(12),186.,186.,0xa4494b,0,46);
    B.Tube(Zed(13),Zed(18),168.,168.,0xffd597,3,46);
    B.Local(V::ZeroVector);
    Fondant(B,P+V(0,12,374),.70);
    B.Finish(S,"BirthdayGate");
    // The landing is already part of the final automatic walk. Extend
    // a lip from the stationary sill to bridge the last 2 m on screen.
    B.Round(V(0,111,-11),V(293,227,21),4.,0xa44842,3.,13);
    for(int j:{-1,1})
    {
        B.Line(V(j*136,0,1),V(j*136,221,1),2.,0xffbd6a,16);
        B.Line(V(j*132,1,-21),V(j*132,218,-21),7.,0x863644,16);
    }
    B.Finish(S,"LandingLip");
    for(int s:{-1,1})
    {
        B.Round(V(91*s,0,190),V(182,40,380),8,0xb34342,2);
        B.Block(V(91*s,22,201),V(149,6,328),0xfcc075);
        B.Block(V(91*s,26,200),V(133,7,309),0xc85a43);
        for(int k=0;k<5;k++)B.Line(V(91*s,31.,93+k*56.),V(91*s,32.,93+k*56.),5.,Warm,4);
        B.Line(V(30*s,33,116),V(30*s,33,174),6.,Sun,4);
        B.Finish(S,s<0?"IcingLeft":"IcingRight");
    }
    // A whole moving building with a distinct carriage, an opening folio
    // and a balancing pan. The beam transform also drives the swept floor.
    for(double s:{-1.,1.})
    {
        B.Block(V(340,1315*s,-92),V(894,54,158),0x7d3649);
        for(int j=0;j<9;j++)B.Block(V(-60.+98*j,1348*s,-76),V(57,12,86),0xe5a962);
        V Start0(-98,0,-113);
        B.Line(Start0,Start0+Side(s*1320),24.,Sun,4);
        for(int j=0;j<8;j++)
        {
            V Near0=Start0+Side(j*168*s);
            B.Line(Near0,Near0+V(0,84*s,-159),15.,Nut);
            B.Line(Near0+V(0,84*s,-159),Near0+V(0,168*s,0),15.,Nut);
        }
        for(double x:{-205.,839.})
        {
            if(x<0)Turret(B,V(x,1268*s,-432),78.,589.,s<0?Ribbon:DarkTeal,s<0?0xf3c697:0xb17758,1);
            else
            {
                V P0(x-121.,s*1268.,-103.);
                B.Tube(P0-Zed(553.),P0,73.,57.,DarkTeal,14,14);
                B.Loop(P0-Zed(457),81.,11.,0xd4874e,16,16);
            }
        }
    }
    Arcades(B);
    // Paired, ordered copper accents lead to the pans; no textual arrows.
    for(int j=0;j<=21;j++)for(double s:{-1.,1.})
    {
        double X=s<0?-49.:733.;
        B.Tube(V(X,-1140+108.*j,1),V(X,-1140+108.*j,3),10.,9.,j%3?Nut:Sun,4,9);
    }
    B.Round(V(328,1101,6),V(434,339,8),44.,Plum,2.);
    B.Round(V(328,1101,10),V(401,310,8),42.,0xe5a75a,2.);
    B.Round(V(328,1101,14),V(367,284,7),32.,0x455572,1.);
    for(int i=-1;i<=1;i++)
        B.Round(V(328+i*111.,1103,18.),V(103,199,4),7.,0x887184,1.);
    for(int k=0;k<13;k++)
    {
        double Angle0=k*UE_TWO_PI/13;
        V X=About(Angle0,262.,0);
        B.Triangle(V(340,0,3)+X*.46,V(340,0,3)+X,V(340,0,3)+About(Angle0+.18,158.,0),k%2?0xe4a963:0xad634b);
    }

    B.Finish(S,"PendulumHouse");
    // File weight and the three coloured packages.
    for(int i=0;i<3;i++)
    {
        uint32 Dye=i==0?Ribbon:i==1?0x277278:0xcd703e;
        B.Round(V(0,0,1),V(35,66,14),3.,Dye,1);
        B.Round(V(0,3,2),V(35,62,10),3.,Paper,1);
        B.Round(V(0,1,8),V(35,64,2.1),2.,Dye,1);
        B.Block(V(0,1,10),V(21,31,1.5),0xffedcd);
        for(int j=0;j<=i;j++)B.Block(V(5.-4.*j,1.,11),V(1.7,21,1.3),Plum);
        B.Round(V(2,22,12),V(21,8,5),2.,Warm,1.,4);
        B.Finish(S,Token(TEXT("BalanceFile"),i));
    }
    B.Loop(V(0,0,3.),98.,5.,Neon,36,2.);
    B.Finish(S,"Mote");
    B.Loop(V(0,0,3.),85.,4.,Neon,34,2.);
    for(double s:{-1.,1.})B.Ellipse(V(15,23*s,5),V(65,29,5),0xffedbb,2);
    B.Finish(S,"LastPrint");
    B.Family=4;
    for(double s:{-1.,1.})
    {
        V C0(867,1423*s,-294);
        V C1(1955,810+145*s,1490);
        // Stay cables meet an actual frame joint, clear of the carriage.
        B.Cable(C0,{1204,1437*s,829},{1421,1865*s,1417},C1,5.,0xde8a59,23,16);
        B.Tube(C0-Zed(2890.),C0,71,36,0x94585b,0,10);
        B.Tube(C0-Zed(17.),C0+Zed(18.),49,53,0xd99a6e,16,12);
        B.Ellipse(C1,Same(37.),0xd29765,16,12,8);
    }
    for(int s:{-1,1})
    {
        V Anchor0(1955,810+145*s,1490);
        V Tail0(1007,1148+145*s,1490);
        B.Line(Anchor0,Tail0,9.,0x63536a,16);
        B.Line(Anchor0,Anchor0+V(525,46,-741),11.,0x344866,16);
        B.Line(Anchor0+V(525,46,-741),Anchor0+V(525,46,-2860),53,0x345469,14);
        B.Line(Tail0,Tail0+V(34,829,-426),11.,0x72515f,16);
        B.Line(Tail0+V(34,829,-426),Tail0+V(34,829,-3297),33.,0x354769,14);
    }
    B.Finish(S,"PanWires");
    B.Round({},V(57,352,51),17,0x2b516b,6.,14);
    for(int s:{-1,1})
        B.Tube({0,144.*s,-52},{0,144.*s,-8},28,38,0xe6ab63,16,16);
    B.Finish(S,"TravellingBlock");
    for(double s:{-1.,1.})B.Line(V(0,145*s,0),V(0,145*s,1752),4.,0xa87443,4);
    B.Finish(S,"Hanger");
    if(auto* Model=S.ActorBody("Promise",TEXT("Yao"),V::ZeroVector,Rot::ZeroRotator))
        Model->SetBoundsScale(1.72f);
}
}

void Book::Palace(bool Build)
{
    using namespace Pendulum;
    if(Build)Towers(S);
    const double Now=Seconds();
    const double Degree=N.Incline;
    double Fraction=Open(N);
    Rot Tilt(0,0,Degree);
    S.Pose("PendulumHouse",V::ZeroVector,Tilt);
    double Part=.51*Fraction+.49*Inter(Degree,Angle[3],Angle[4]);
    for(int j:{-1,1})S.Pose(j<0?"IcingLeft":"IcingRight",Gate()+U(j*179.*Part));
    const double Lower=N.Leaf>=5?1.:N.Exit==1?Inter(N.ExitTime,1.27,2.31):0.;
    const double LandingY=Gate().Y+11.;
    const double FarEdge=-NearSide(N);
    const double PitchEnd=FMath::Tan(FMath::DegreesToRadians(Degree));
    const double Upper=-FarEdge*PitchEnd;
    const double Opening=FMath::Max(1.,FarEdge-LandingY);
    const double SillPitch=FMath::RadiansToDegrees(FMath::Atan2(GateHeight-Upper,Opening));
    S.Hide("LandingLip",Lower<.006);
    if(Lower>.001)
        S.Pose("LandingLip",V(Gate().X,LandingY,GateHeight),Rot(0.,0.,SillPitch),V(1.,Lower*Opening/222.,1.));
    V Under=Cradle(N)-Zed(83);
    S.Pose("Hanger",Under,Rot::ZeroRotator,V(1.,1.,(1490.-Under.Z)/1752.));
    S.Pose("TravellingBlock",V(Under.X,Under.Y,1490));
    S.Hide("LastPrint",!Poised(N));
    if(Poised(N))S.Pose("LastPrint",LastSeat(N),Tilt);
    int Index=FMath::Clamp(N.Clamps,0,2);
    for(int I=0;I<3;I++)
    {
        bool Held=N.Held==I+1;
        bool Paid=N.Clamps>I;
        // Until picked up, the portfolio sits in a flush recess. Its visible
        // tab is on the far side, leaving the hand-off centre free for feet.
        V Display=Folio(N,I)+U(62.)+Zed(7.);
        V Tray=Place(Degree,V(328+(I-1)*111,1103,36));
        const double Cycle0=(N.Walk>.07f?T.Gait:0.)*(30./32.)*UE_TWO_PI;
        V Port=T.Place+Zed(107.+.91*Wave(2*Cycle0-.93))+Rot(0,T.Yaw,0).Vector()*35.;
        double Giving=Held?Inter(N.BeatTime,0.,.31):0.;
        double Settle=Paid&&N.Clamps==I+1?Inter(N.BeatTime,0.,.36):1.;
        V Actual=Paid?FMath::Lerp(Port,Tray,Settle):FMath::Lerp(Display,Port,Giving);
        const Rot Rest0=I==0?Tilt:Rot::ZeroRotator;
        Rot Grip0(-4.,T.Yaw,0.);
        Rot Face=Paid?Grip0+(Tilt-Grip0).GetNormalized()*Settle:
             Rest0+(Grip0-Rest0).GetNormalized()*Giving;
        V InHands(.71,.421,.36);
        V Form0=Paid?FMath::Lerp(InHands,V(2.58,2.58,1.94),Settle):
            FMath::Lerp(V(1.51,1.62,.642),InHands,Giving);
        S.Pose(Token(TEXT("BalanceFile"),I),Actual,Face,Form0);
    }
    S.Hide("Mote",N.Clamps==3);
    if(N.Clamps<3)
    {
        V Goal=N.Held?Ledger(N)+Zed(25):Folio(N,Index)+Zed(5);
        S.Pose("Mote",Goal,N.Held||Index==0?Tilt:Rot::ZeroRotator,Same(1+.15*Wave(3.*Now)));
    }
    // The sister only steps off after the full angle. Feet move up the rotating
    // floor, then through the fixed threshold. No image of the birthday is shown.
    double Out=N.Leaf>=5?1.:Final(N);
    double Along0=FMath::Max(0.,Out*862.);
    V Waiting=Place(Degree,V(340,-1084,0));
    V Walk=FMath::Lerp(Waiting,Gate()+Side(111),FMath::Clamp(Along0/392.,0.,1.));
    if(Along0>392.)Walk=Gate()+Side(111.-(Along0-392.));
    // Match the walk to the actual moving plane, lip and fixed door slab.
    double AcrossLip=FMath::Clamp((FarEdge-Walk.Y)/Opening,0.,1.);
    Walk.Z=Walk.Y>=FarEdge?-Walk.Y*PitchEnd:LerpD(Upper,GateHeight,AcrossLip);
    double Face0=LerpD(89.,-90.,N.Leaf?1.:N.Exit==1?Inter(N.ExitTime,.37,1.46):0.);
    S.Pose("Promise",Walk,Rot(0,Face0,0));
    const double Step0=FMath::Min(Along0,392.)*(Gate().Y+111.-Waiting.Y)*(-1./392.)+FMath::Max(0.,Along0-392.);
    if(auto* Rig=Cast<UShiftTravelMesh>(S.Performers.FindRef("Promise").Get()))
    {
        double LandingNormalAngle=LerpD(Degree,SillPitch,Inter(Walk.Y,FarEdge+16.,FarEdge-16.));
        LandingNormalAngle=LerpD(LandingNormalAngle,0.,Inter(Walk.Y,LandingY+17.,LandingY-17.));
        Rig->DeckUp=Rot(0,Face0,0).UnrotateVector(Rot(0,0,LandingNormalAngle).RotateVector(V::UpVector));
    }
    S.Perform("Promise",Out>0?"Sprint":"Look",Out>0?Step0/159.375:Now);
}
}
