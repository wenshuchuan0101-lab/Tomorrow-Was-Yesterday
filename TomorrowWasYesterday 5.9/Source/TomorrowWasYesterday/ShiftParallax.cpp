#include "ShiftBook.h"
#include "Components/SkeletalMeshComponent.h"

namespace Notebook
{
namespace Minutes
{
// Three views of the same argument. The centre line of the lectern runs east.
// The numbered tiles are not screen regions. They are solid contact surfaces
// shared by the shadow caster, the sweep and the camera collision test.
struct Survey
{
    V Stand,Socket;
    double Yaw;
    int Floor;
    uint32 Accent;
};
static const Survey Marks[]={
    {{270,-740,52},{428,0,0},17.,2,0xff9146},
    {{1505,989,261},{1806,0,176},-23.,13,0x75e1e0},
    {{3130,-1540,423},{2982,-610,258},31.,22,0xffb863}
};
const V Threshold(4440,-610,472);
const V Mouth(6625,-58,1525);
static V Sight(int I){return Rot(0,Marks[I].Yaw,0).Vector();}
static V Across(int I){return V::UpVector.Cross(Sight(I));}
static V ViewFrom(int I){return Marks[I].Stand-Sight(I)*235.+Zed(217.);}
static V Light(int I){return ViewFrom(I)+Sight(I)*945.+Zed(118.);}
static double Progress(const FSketchbook& N)
{
    return N.Exit==1?Inter(N.ExitTime,1.33,5.78):1.;
}
static double Formed(const FSketchbook& N,int I,int Slot)
{
    return Inter(N.Slider[I],.113*Slot,.63+.113*Slot);
}
static double Focal(const FSketchbook& N)
{
    return N.Leaf==4?1.:N.Exit==5?Inter(N.ExitTime,0.,1.95):0.;
}
static bool Crossing(int I,int Floor)
{
    return (I==0&&Floor==10)||(I==1&&Floor==20)||(I==2&&Floor==30);
}
static V CheckSpot(int I)
{
    const V Spot[]={{1332,0,176},{2554,-610,258},{4217,-610,472}};
    return Spot[FMath::Clamp(I,0,2)];
}
}
void Book::WordsPlan()
{
    using namespace Minutes;
    const double Unfold=Progress(N);
    auto Desk=[&](int Index,V A,V Size,uint32 Hue,int Style=8,Rot Face=Rot::ZeroRotator)
    {
        double Uplift=Inter(Unfold,.07+(Index/10)*.08,.67+(Index/10)*.092);
        V P=FMath::Lerp(V(750.+Index*27,A.Y*.07,-798.-Index*31),A,Uplift);
        auto& Item=Shelf(Index,P,Size,Hue,Style,Rot(0,0,(Index%2?37:-43)*(1-Uplift))+Face,Uplift>0);
        Item.Cloth=true;
    };
    // The two side flaps of the executive desk unfold into viewing galleries.
    Shelf(0,{85,0,0},{860,732,121},0xb06250,6);
    V RampPt(270,-460,26);
    Desk(1,RampPt,{204,171,42},0xca7453,6,Rot(15.37,-90,0));
    Desk(2,Marks[0].Stand,{398,381,134},0x365067,8);
    Desk(10,{1450,0,176},{900,660,162},0x935d63,6);
    Desk(12,{1491,600,261},{329,274,109},0x775777,8);
    Desk(13,Marks[1].Stand,{429,398,156},0x385374,8);
    Desk(14,{1500,771,261},{204,152,69},0xcb8656,4);
    Desk(20,{2670,-610,258},{800,702,187},0x905966,6);
    Desk(21,{2660,-1250,338},{417,396,129},0x705778,8);
    Desk(22,Marks[2].Stand,{437,436,183},0x324663,8);
    Desk(30,{4290,-610,472},{766,756,240},0xb87956,6);
    auto Fit=[&](int I,int K0,int Id,V A,V Size,int Style)
    {
        double Uplift=Formed(N,I,K0);
        auto& Item=Shelf(Id,A-Zed((1.-Uplift)*474),Size,Mix(Marks[I].Accent,Nut,.21+K0*.029),
            Style,Rot(0,(K0%2?1:-1)*79*(1.-Uplift),0),Uplift>.002);
        Item.Cloth=true;
    };
    Fit(0,0,3,{637,0,88},{244,244,244},9);
    Fit(0,1,4,{881,0,176},{244,244,244},9);
    Fit(1,0,15,{2106,0,176},{412,218,145},4);
    Fit(1,1,16,{2198,-268,258},{228,318,148},4);
    Fit(1,2,17,{2198,-580,258},{228,310,138},4);
    Fit(2,0,23,{3183,-610,334},{226,274,147},8);
    Fit(2,1,24,{3390,-610,408},{188,274,145},8);
    Fit(2,2,25,{3593,-610,472},{218,274,157},8);
    Fit(2,3,26,{3806,-610,472},{208,274,148},8);
}
V Book::Vantage(int I)const
{
    return Minutes::Marks[FMath::Clamp(I,0,2)].Stand;
}
double Book::Converge(int I)const
{
    if(I<0||I>=3||!N.Afoot||T.Ground!=Minutes::Marks[I].Floor)return 0;
    double D=Gap(T.Place,Vantage(I));
    return 1.-Inter(D,14.,(Assist()?83.:55.)-4.*I);
}
void Book::WordsTime(float Dt)
{
    using namespace Minutes;
    if(N.Exit==1)
    {
        int Beat0=N.ExitTime>3.09?3:N.ExitTime>1.37?2:N.ExitTime>.47?1:0;
        if(N.Mark[12]<Beat0)
        {
            G.Sound(Beat0==2?"Press":Beat0==1?"Drawer":"Tumbler",Beat0==2?.87:.63,ESoundBus::FX,Beat0==2?.63f:.89f);
            N.Mark[12]=Beat0;
        }
        if(N.ExitTime>=5.94)
        {
            N.Exit=0;N.ExitTime=0;N.BeatTime=0;G.Sound("Feather",.58f);
            Save();
        }
        return;
    }
    if(N.Exit==5){if(N.ExitTime>2.36)NewJournal(4);return;}
    int I=FMath::Clamp(T.Stage,0,3);
    for(int idx=0;idx<3;idx++)
    {
        N.Slider[idx]=FMath::FInterpConstantTo(N.Slider[idx],N.Pieces>idx?1.f:0.f,Dt,.886f);
        N.Slider[idx+3]=FMath::FInterpConstantTo(N.Slider[idx+3],N.Held==idx+1?1.f:0.f,Dt,1.87f);
    }
    if(I>=3){N.Parallax=0.;return;}
    if(N.Pieces>I&&Crossing(I,T.Ground)&&N.Afoot&&Deck(T.Ground)->Inside(T.Place,-27))
    {
        MarkPoint(CheckSpot(I),T.Ground);N.Parallax=0;N.Aligned=false;N.Relax=0;
        AdvanceStep(I+1);
        if(I<2)G.Sound("Press",.62f,ESoundBus::FX,.8f-.09f*I);
        return;
    }
    if(I==2&&T.Ground==21&&N.Afoot&&T.CheckDeck==20&&Deck(21)->Inside(T.Place,-32))
    {
        MarkPoint(Deck(21)->At,21);Save();
    }
    bool Solving=N.Pieces==I&&N.Held==0;
    double Range=V::Distance(T.Place,Marks[I].Stand);
    double Look=Solving?1.-Inter(Range,65.,339.):0.;
    N.Parallax=FMath::FInterpConstantTo(N.Parallax,float(Look),Dt,Solving?2.42f:1.65f);
    // The survey hinge is generous, but the physical eye still has to reach it.
    if(Solving&&Converge(I)>.18&&N.Parallax>.97&&T.Speed.Size2D()<101.)
        N.Relax=FMath::Min(.29f,N.Relax+Dt);
    else N.Relax=0;
    bool Match=N.Relax>=.285;
    if(Match&&!N.Aligned)G.Sound("Chime",.71f,ESoundBus::FX,1.f+.143f*I);
    N.Aligned=Match;
}
void Book::WordsKey()
{
    using namespace Minutes;
    int I=FMath::Clamp(T.Stage,0,3);
    if(I==3)
    {
        if(Close(Threshold,143.)&&T.Ground==30)
        {
            N.Exit=5;N.ExitTime=0;G.Held.Reset();
            Count("HisMeaning",TEXT("我把他说的每一句话，都铺在了脚下。"));
            G.Sound("Latch",.69f);Save();
        }
        else N.Hint=3.;
        return;
    }
    if(N.Pieces>I){N.Hint=2.5;return;}
    if(N.Aligned&&N.Held==0&&Converge(I)>.12&&N.Afoot)
    {
        N.Held=I+1;N.Aligned=false;N.Relax=0;
        N.BeatTime=0;N.Hint=0;N.Idle=0;
        MarkPoint(Marks[I].Stand,Marks[I].Floor);
        G.Sound("Snap",.6f);Save();return;
    }
    if(N.Held==I+1&&T.Ground==I*10&&Close(Marks[I].Socket,129,75))
    {
        N.Held=0;N.Pieces=I+1;N.BeatTime=0;N.Hint=0;
        MarkPoint(Marks[I].Socket-U(49),T.Ground);
        G.Sound("Tumbler",.61f,ESoundBus::FX,.73f+.12f*I);Save();return;
    }
    N.Hint=3.0;
}
V Book::WordsGoal()const
{
    using namespace Minutes;
    int I=FMath::Clamp(T.Stage,0,3);
    if(I==3)return Threshold+Zed(114);
    if(N.Pieces>I)
    {
        if(I==1&&T.Place.Y>-221&&T.Place.X>1980)return V(2198,-550,281);
        if(I==1&&T.Place.Y>-200)return V(2180,0,221);
        if(I==2&&T.Place.X<3450)return V(3400,-610,462);
        if(I==0&&T.Place.X<638)return V(642,0,135);
        return CheckSpot(I)+Zed(60);
    }
    if(N.Held==I+1)
    {
        if(I==2&&T.Place.Y<-1339&&T.Ground!=21)return V(2704,-1268,381);
        if(I==1&&T.Place.Y>697)return V(1490,531,319);
        return Marks[I].Socket+Zed(25);
    }
    if(I==1&&T.Place.Y<473)return V(1494,560,307);
    if(I==2&&T.Place.Y>-1067)return V(2660,-1217,404);
    return Vantage(I)+Zed(19.);
}
void Book::WordsUI(FShiftDraw& D)
{
    using namespace Minutes;
    const int I=FMath::Clamp(T.Stage,0,3);
    bool Remind=N.Hint>0||N.Idle>6.2||T.Tries>1;
    if(I==3){if(Close(Threshold,143))EchoAt(D,Threshold+Zed(141));return;}
    if(N.Pieces>I)
    {
        bool Jump=I==1?T.Ground==15:I==0?(T.Ground==0||T.Ground==3):T.Ground>=20&&T.Ground<=24;
        if(Jump&&(N.Idle>1.52||Remind))EchoAt(D,WordsGoal(),true,TEXT("_"));
        if(Remind)Whisper(D,I==1?TEXT("走到桌角，再向左跳。"):TEXT("跳上刚才那句话。"));
    }
    else if(N.Held)
    {
        if(T.Ground==I*10&&Close(Marks[I].Socket,129,75))EchoAt(D,Marks[I].Socket+Zed(88));
        else if(Remind||(I==0&&N.BeatTime<4))Whisper(D,TEXT("把它放进桌沿的凹槽。"));
    }
    else if(N.Aligned)
    {
        D.Cue(TEXT("E"),800,649,22,true);
        if(!I)Whisper(D,TEXT("取下"));
    }
    else if(N.Parallax>.36)
    {
        if(N.Idle>1.34||Remind)Whisper(D,TEXT("挪一小步，让断线接上。"));
    }
    else if(Remind||(I==0&&N.BeatTime<4.1))
        Whisper(D,I==0?TEXT("换个位置，听懂他的意思。"):I==2?TEXT("沿着窗框，跳上最后的铜环。"):TEXT("他又改口了。"));
}

namespace Minutes
{
struct Edge { V2 A,B; };
using Motif=TArray<Edge,TInlineAllocator<24>>;
static Motif Tracing(int I)
{
    Motif List;
    auto Rule=[&](V2 A,V2 B){List.Add(Edge{A,B});};
    if(I==0)
    {
        V2 A(0,179),B(162,97),C(162,-88),D(0,-175),E(-162,-88),F(-162,97),O(0,13);
        Rule(A,B);Rule(B,C);Rule(C,D);Rule(D,E);Rule(E,F);Rule(F,A);Rule(O,B);Rule(O,D);Rule(O,F);
    }
    if(I==1)
    {
        V2 A(-184,167),B(-37,167),C(-37,-44),D(176,-44),E(176,-166),F(-184,-166);
        Rule(A,B);Rule(B,C);Rule(C,D);Rule(D,E);Rule(E,F);Rule(F,A);
        const V2 Shift0(59,43);
        Rule(A,A+Shift0);Rule(A+Shift0,B+Shift0);Rule(B,B+Shift0);
        Rule(B+Shift0,C+Shift0);Rule(C+Shift0,C);Rule(C+Shift0,D+Shift0);
        Rule(D,D+Shift0);Rule(E,E+Shift0);Rule(E+Shift0,D+Shift0);
    }
    if(I==2)
    {
        // The last instruction is a doorway. The two curved courses meet
        // their verticals only in the reflection of the last brass bearing.
        for(double R:{94.,183.})
        {
            V2 Old(R,7);
            for(int k=1;k<=8;k++)
            {
                double Ang=k*UE_PI/8.;
                V2 P(R*FMath::Cos(Ang),7+R*FMath::Sin(Ang));
                Rule(Old,P);Old=P;
            }
            for(double s:{-1.,1.})Rule(V2(R*s,7),V2(R*s,-172));
        }
        for(double s:{-1.,1.})Rule(V2(94*s,-172),V2(183*s,-172));
    }
    return List;
}
static void Form(Joinery& B,int I,V Centre,V A,V D,double Scale,uint32 Dye,double Weight=7.,float Mode=2.f)
{
    for(auto L:Tracing(I))
        B.Tube(Centre+(L.A.X*A+L.A.Y*D)*Scale,Centre+(L.B.X*A+L.B.Y*D)*Scale,
            Weight*Scale,Weight*Scale,Dye,Mode,7);
}
static FName Phrase(int I,int Part){return Token(TEXT("Incomplete"),I,Part);}
static FName SurveyMark(int I){return Token(TEXT("SightBell"),I);}
static void Trace(AShiftScenery& S,int I)
{
    using namespace Minutes;
    auto& M=Marks[I];
    auto V0=ViewFrom(I);
    auto Axis=(Light(I)-V0).GetSafeNormal(),Right=Across(I),Up=Axis.Cross(Right);
    Joinery B;
    // Anamorphosis. Each 2-D line endpoint generates its own ray. The two
    // distances vary independently, so this is not a billboard facing the camera.
    FRandomStream Gen(19801+179*I);
    int Ordinal=0;
    for(const auto& L:Tracing(I))
    {
        int Part=Ordinal%4;
        double Near=I==2?.39:.48;
        double Far=I==2?1.67:1.55;
        double A=Gen.FRandRange(Near,.75f),D=Gen.FRandRange(1.07f,Far);
        if(Part==2||Part==1)Swap(A,D);
        auto Ray=[&](V2 Q,double Depth){return (Axis*950.+Right*Q.X+Up*Q.Y)*Depth;};
        auto Head=Ray(L.A,A),Foot=Ray(L.B,D);
        B.Tube(Head,Foot,A*7.6,D*7.6,Part?M.Accent:Paper,Part==0?3:2,9);
        B.Ellipse(Head,Same(16*A),Paper,2,8,5);
        B.Ellipse(Foot,Same(16*D),M.Accent,2,8,5);
        ++Ordinal;
    }
    B.Finish(S,Phrase(I,0));
    // A cut paper return behind the ivory edge separates it from the
    // clock face. Same perspective rays and unchanged alignment tolerance.
    Form(B,I,Axis*(950.*1.042),Right,Up,1.042,0x402642,14.,0);
    Form(B,I,Axis*950.,Right,Up,1.,Paper,11.,2);
    B.Finish(S,Phrase(I,1));
    // Portable wire sculpture. The same outline is engraved flat in the slot.
    Form(B,I,V::ZeroVector,Side(1),Zed(1),.169,M.Accent,17.,2.);
    B.Finish(S,Phrase(I,2));
    B.Tube(V(0,0,1.),V(0,0,6.),83.,80.,0x382742,0,32);
    B.Loop(Zed(7),72.,3.,M.Accent,40,4);
    Form(B,I,Zed(7),Side(1),U(1),.247,0xffdc9a,11,3);
    for(double s:{-1.,1.})B.Line(V(-34,94*s,3),V(68,94*s,3),3,Warm,4);
    B.Finish(S,Phrase(I,3));
    // Brass and optical glass run through the room like an exploded architect's instrument.
    B.Tube(V(0,0,1.),V(0,0,3.),122.,118.,0x272443,0,44);
    for(int q=0;q<32;++q)
    {
        double r=q*UE_TWO_PI/32;
        B.Line(About(r,90.,4.),About(r,q%4?103.:113.,4.),q%4?1.4:2.9,0xe0b676,4);
    }
    B.Loop(Zed(3),119.,4.,0xc78c50,48,4);
    B.Loop(Zed(4),77.,2.,Glass,40,4);
    B.Loop(Zed(4),41.,3.7,M.Accent,38,2);
    B.Tube(Zed(4),Zed(5),29.,29.,0x3f5565,4,24);
    B.Triangle({102,0,5},{63,17,5},{63,-17,5},Paper,1.,2);
    B.Finish(S,SurveyMark(I));
    B.Loop(V::ZeroVector,41.,2.8,M.Accent,40,2);
    B.Finish(S,Phrase(I,4));
}
static void Verdict(AShiftScenery& S,int I,bool Build,const FOfficeTrip& T,const FSketchbook& N,double Now)
{
    if(Build)Trace(S,I);
    auto& M=Marks[I];
    bool Today=T.Stage==I&&N.Pieces==I&&N.Held==0;
    double Arrive=I==0?Inter(Progress(N),.44,1.):Inter(N.BeatTime,.03,1.29);
    double Keep=N.Held==I+1?N.Slider[3+I]:0.;
    double Travel=N.Exit==1?Progress(N):1.;
    bool Show=Travel>.04&&Today;
    V TrueEye=ViewFrom(I);
    V Send=Mouth+V(-72*I,-53.*I,98.*I);
    S.Hide(Phrase(I,0),!Show);
    S.Hide(Phrase(I,1),!Show||!N.Aligned);
    if(Show)
    {
        const double Lack=1.-Inter(N.Parallax,0.,1.);
        double Bob=22.*Lack*Wave(1.46*Now);
        V P=FMath::Lerp(Send,TrueEye,Arrive)+Zed(Bob+286.*Wave(UE_PI*Arrive));
        S.Pose(Phrase(I,0),P,Rot(0,0,27.*(1.-Arrive)),Same(.018+.982*Arrive));
        if(N.Aligned)S.Pose(Phrase(I,1),TrueEye);
    }
    bool Pocket=N.Held==I+1;
    bool Fit=N.Pieces==I+1&&N.Slider[I]<.68;
    S.Hide(Phrase(I,2),!(Pocket||Fit));
    if(Pocket||Fit)
    {
        Rot Facing0(0,T.Yaw,0);
        V Carry=T.Place+Zed(107+Wave(Now*4.)*2.)+Facing0.Vector()*39.;
        V At0=Pocket?FMath::Lerp(Light(I),Carry,Ease(Keep)):FMath::Lerp(Carry,M.Socket+Zed(14.),Inter(N.Slider[I],0.,.68));
        double Scale=Pocket?1.+4.9*(1.-Ease(Keep)):1.+.33*Ease(N.Slider[I]);
        S.Pose(Phrase(I,2),At0,Rot(Fit?90*Inter(N.Slider[I],0.,.68):0,T.Yaw,0),Same(Scale));
    }
    // Brass grows out of its own leaf only after the desk has unfolded.
    // Include the two later sockets in the same assembly sequence.
    const double Seat=Inter(Travel,I==0?.39:.67+.092*I,.66+.143*I);
    const double Ring=Inter(Travel,.686+.092*I,.88+.06*I);
    S.Hide(Phrase(I,3),Seat<.006);
    if(Seat>.001)S.Pose(Phrase(I,3),M.Socket-Zed(6*(1.-Seat)),Rot::ZeroRotator,Same(.26+Seat*.74));
    S.Hide(SurveyMark(I),Ring<.006);
    if(Ring>.001)S.Pose(SurveyMark(I),M.Stand-Zed(3*(1.-Ring)),Rot(0,M.Yaw,0),Same(.42+Ring*.58));
    S.Hide(Phrase(I,4),!Today||Travel<.93||N.Parallax>.82);
    if(Today)S.Pose(Phrase(I,4),M.Stand+Zed(12.+11*Wave(Now*3.)),Rot::ZeroRotator,Same(1.35+.28*Wave(Now*3.)));
}

static void Chamber(AShiftScenery& S)
{
    Joinery B;
    // A close room at first: ivory blinds, a wine red rug, a lamp, the
    // return of the wall moulding and the same desk as the far lectern.
    B.Round(V(0,0,-24),V(2220,1930,42),11,0x743c49,5);
    for(double s:{-1.,1.})
    {
        B.Block(V(0,s*453,-1.3),V(2000,14.,2.),Warm);
        B.Block(V(0,s*413,-1.3),V(2000,4.,2.),0xd99265);
    }
    B.Finish(S,"ShortRug");
    for(int wing:{-1,1})
    {
        B.Block(V(0,wing*95,475),V(2300,183,2523),0x3b2d4f);
        B.Block(V(0,wing*-3.,87),V(2300,15,189),0x523344);
        for(double z:{22.,171.,184.,680.})B.Block(V(0,wing*-14.,z),V(2300,13,7),0xf5aa63);
        for(int j=0;j<6;j++)
        {
            V Mid(-853.+j*349.,0,425);
            B.Block(Mid+Side(wing*-12.),V(294,22,429),0x7f5263);
            B.Block(Mid+Side(wing*-25.),V(269,9,404),0x3d3457);
            if(wing<0)
            {
                B.Block(Mid+Side(30),V(241,11,363),0xf1a277,0,0,1.15f);
                for(int k=-6;k<=6;k++)
                    B.Block(Mid+V(0,45,k*28.),V(260,28,15),0x5f4155);
            }
            else
            {
                B.Stock(Mid+V(-8,-41,-193),V(124,77,120),6,j);
                B.Pen(Mid+V(112,-44,-199),Mid+V(28,-42,128),29.,j%2?0xcd5460:Sun);
                B.Block(Mid+V(0,-48,-203),V(318,128,22),0x7c4851);
            }
        }
        B.Finish(S,wing<0?"WallLeft":"WallRight");
    }
    // The clock and its blinds become a distant artificial sun.
    B.Block(V(190,0,254),V(70,3400,2230),0x482844);
    B.Local(V(114,0,147),Rot(90,0,0));
    B.Tube(V::ZeroVector,Zed(18),201,201,0x6d3e54,3,64);
    B.Tube(Zed(19),Zed(26),186,186,0xf58a4e,2,64);
    for(int j=0;j<60;j++)B.Line(About(j*UE_TWO_PI/60,j%5?171:150,32),About(j*UE_TWO_PI/60,179,32),1.6,0x893749);
    B.Loop(Zed(29),194,2.6,0xffc47c,72,18);
    B.Loop(Zed(27),153,1.,0x9f4d47,80,16);
    B.Loop(Zed(26.5),115,.71,0xf2b778,80,18);
    for(int i=0;i<12;++i)
    {
        const double t=i*UE_TWO_PI/12.;
        B.Triangle(About(t,147,27),About(t-.024,137,27),About(t+.024,137,27),0x823645);
    }
    B.Local(V::ZeroVector);
    for(int j:{-1,1})
    {
        for(int k=0;k<4;++k)
        {
            double Y0=(225+k*33.)*j;
            B.Round({94.+3*k,Y0,85},V(46,29,683-57.*k),5,k%2?0x723448:0x4e2944,2.,13);
            B.Line({69.+3*k,Y0,-224.+28*k},{69.+3*k,Y0,405.-28*k},3.1,0xd3874f,16);
        }
    }
    B.Local(V::ZeroVector);
    for(int j=-6;j<=6;j++)
    {
        V Base(122,436.*j,380);
        if(j)B.Block(Base,V(14,397,1776),0x76445a);
        if(j)for(double s:{-1.,1.})B.Block(Base+Side(175*s),V(27,17,1703),0x5d3646);
    }
    B.Finish(S,"JuryClock");
    for(int hand=0;hand<2;hand++)
    {
        B.Line(V(0,0,-21),V(0,0,hand?157:117),hand?2.8:5.6,0x662843);
        B.Tube(U(-7.),U(7.),8.,8.,0xffcd64,2);
        B.Finish(S,hand?"Tenure":"Revised");
    }
    // Furniture grouped at the boss's feet. Once the room has opened up
    // this object can still be recognised behind the final arch.
    B.Round(V(-94,0,70),V(142,384,10),9,0x973f34,3);
    B.Block(V(-151,0,33),V(8,363,62),0x653042);
    B.Block(V(-155,0,67),V(3,376,3),Sun);
    for(double s:{-1.,1.})
    {
        B.Round(V(-93,148*s,32),V(134,84,68),5,0x513251,3);
        for(int q=0;q<3;q++)B.Round(V(-89,148*s,8+q*21.),V(100,93,19),3,0x885261,1);
    }
    B.Block(V(-88,0,75.9),V(91,121,1.4),0x28354b);
    B.Round(V(-98,1,77),V(50,77,1.5),2,0xfac588,0.);
    B.Stock({-91,-119,76},{60,84,33},7,32);
    B.Pen({-115,52,78},{-62,50,78},2.5,Prussian);
    // Angular brass lamp pointing at the employee.
    V A(-104,112,78),C(-77,116,140),D(-125,88,152);
    B.Tube(A-Zed(2.),A+Zed(4.),19,16,0x20314b);
    B.Line(A,C,3,Neon,4);B.Line(C,D,2.7,Neon,4);
    B.Tube(D,D-V(9,2,16),6,23,0x263050);
    B.Tube(D-V(9,2,16),D-V(10,2,17),21.,21.,Neon,2);
    B.Round(V(0,0,43),V(54,58,9),7,0x3c1b2a,3);
    B.Line({0,0,0},{0,0,45},7.,0x453453);
    B.Round(V(25,0,98),V(15,68,106),8,0x542440,3,12);
    for(double s:{-1.,1.})
    {
        B.Line({18,s*32,59},{18,s*32,143},1.7,0xdca368,16);
        B.Line({13,s*30,61},{-23,s*30,61},3.,0x762e45);
        B.Line({-22,s*30,61},{-22,s*30,44},1.65,0xb68662,16);
    }
    B.Round(V(-96,0,-551),V(139,355,1105),9,0x4c2843,4.,13);
    B.Round(V(-93,0,2),V(153,377,12),11,0x33243f,3.,13);
    for(double s:{-1.,1.})
    {
        B.Round({-159,132*s,36},{19,95,54},5,0x803c4a,1.,13);
        B.Line({-170,132*s-24,37},{-170,132*s+24,37},2,0xe49d5d,16);
        B.Line({-157,80*s,29},{-157,4*s,29},.9,0xc58451,16);
    }
    B.Tube({-156,0,29},{-161,0,29},16,16,0x35223f,0,32);
    B.Tube({-161,0,29},{-162,0,29},11,11,0xb77344,16,24);
    B.Tube({-162,0,29},{-164,0,29},8,8,0x8d3445,14,24);
    B.Round({-49,0,76.1},{36,81,3},3,0x272644,1.,14);
    for(int i=0;i<5;i++)for(int j=-6;j<=6;++j)
        B.Round({-60.+5.92*i,5.7*j,78.4},{5,5.1,2.1},.72,i%3?0x8b6a69:0xa78063,.44,14,2);
    B.Finish(S,"TableOfLaw");
    if(auto* Body=S.ActorBody("Chief",TEXT("Man"),V::ZeroVector,Rot(0,180,0)))
    {
        Body->SetBoundsScale(1.7f);
        if(auto* Coating=Cast<UMaterialInstanceDynamic>(Body->GetMaterial(0)))
        {
            Coating->SetVectorParameterValue("Tint",FLinearColor(.485f,.352f,.565f));
            Coating->SetScalarParameterValue("Nocturne",.558f);
        }
    }
    // Scattered strips form a receding archive below the desk. Use the
    // same two metals as the rings, reserving the light values for the route.
    FRandomStream Rand(191642);
    for(int j=0;j<48;j++)
    {
        double X=Rand.FRandRange(-1100,6000);
        double Y=Rand.FRandRange(560,3410)*(j%2?1:-1);
        double H=Rand.FRandRange(-1880,-670);
        double L=Rand.FRandRange(112,281);
        B.Block(V(X,Y,H-1816),V(L*1.3,L,3632),j%3?0x433454:0x5f4057);
        B.Block(V(X,Y,H),V(L*1.35,L+16,26),0x966458);
        for(int k=0;k<8;k++)B.Block(V(X-.65*L,Y,H-109-130.*k),V(18,L*.47,13),k%3?0xe79856:0x7c5a58);
    }
    B.Finish(S,"BelowDesk");
    // The phrase about a door literally arches around the last crossing.
    for(int i=0;i<2;i++)
    {
        for(double s:{-1.,1.})B.Line(Side(s*144.),V(0,144*s,197),21.,0xf3a750,4);
        for(int k=0;k<21;k++)
        {
            auto Arc=[](int j){double W=j*UE_PI/21.;return V(0,144*FMath::Cos(W),197+144*FMath::Sin(W));};
            B.Line(Arc(k),Arc(k+1),21.,k%2?0xb75541:0xda7748,4);
            B.Line(Arc(k)*V(1,.89,.94),Arc(k+1)*V(1,.89,.94),3.,Neon,2);
        }
        B.Finish(S,Token(TEXT("VerdictArc"),i));
    }
    for(int s:{-1,1})
    {
        B.Block(V(0,s*85.,199),V(47,174,393),0x7d3849);
        B.Block(V(-26,s*83.,213),V(6,133,292),0x582435);
        B.Block(V(-31,s*83.,213),V(5,115,274),0xb45549);
        B.Line(V(-39,s*28.,138),V(-39,s*28.,198),7,Gold,4);
        B.Finish(S,s<0?"LeftVerdict":"RightVerdict");
    }
    // Inside the opened frame: a shallow, layered paper theatre. Keep the
    // cool filing stacks on the right and the warm peaked roofs to the left.
    // It is scenery at the end of the same push, not a second puzzle.
    B.Family=18;
    B.Block(V(260,0,193),V(16,369,409),0xffb16d);
    B.Family=0;
    const V Day(244,-22,149);
    B.Tube(Day,Day-U(1.5),63,63,0xffc775,18,48);
    B.Tube(Day-U(1.7),Day-U(3.1),57,57,0xffed9b,2,48);
    for(int k=-4;k<=4;++k)
    {
        V Field(232,41*k,0);
        const double Crest=81.+8.*FMath::Abs(k)+10.*Wave(k*3.2+.83);
        V Peak=Field+V(0,0,Crest);
        B.Block(Field+Zed(Crest*.5),V(5.,43.,Crest),0xbd6570);
        B.Triangle(Peak+V(0,-23.,0),Peak+V(0.,21.,0),Peak+V(0.,6.,24.),0xbf6460,1,15);
    }
    for(int s:{-1,1})
    {
        B.Block(V(0,s*186.,205),V(91,42,410),0x553645);
        B.Block(V(-48,s*186.,205),V(8,6,410),Warm);
        for(int i=0;i<4;++i)
        {
            V Pad(215.-4*i,s*(36.+22.*i),0);
            const double H=111.+(i==1?41.:i*9.);
            uint32 Shadow=s<0?0xa64852:0x334365;
            uint32 Clay=s<0?0xe87754:0x406587;
            if(s<0)
            {
                B.Tube(Pad,Pad+Zed(H),10.,10.,Clay,15,9);
                B.Tube(Pad+Zed(H),Pad+Zed(H+24.+7*i),13,0.,Shadow,15,9);
                B.Line(Pad+Zed(H+23.+7*i),Pad+Zed(H+37.+7*i),.56,0x824052);
                B.Triangle(Pad+Zed(H+37.+7*i),Pad+Side(10.)+Zed(H+33.+7*i),Pad+Zed(H+30.+7*i),Cord);
            }
            else
            {
                B.Block(Pad+Zed(.5*H),V(12,22,H),Clay);
                B.Block(Pad+Zed(H),V(15,25,4),Shadow);
                B.Block(Pad+Zed(H+3.),V(9,14,2),Gold);
            }
            for(int j=0;j<4;++j)
                B.Block(Pad-U(s<0?9.7:6.2)+Zed(H-7-j*11.),V(1.,s<0?2.6:13.,s<0?6.:2.),0xffcb83);
        }
        V Pillar(163,s*91.,0);
        B.Block(Pillar+Zed(54),V(17,121,108),0x5a3551);
        for(int k=0;k<8;++k)
            B.Block(Pillar+V(-4,-53+15.*k,111),V(8,7,9),0x5a3551);
        B.Block(Pillar+Zed(100),V(21,124,3),0xd6875a);
    }
    // Two die-cut edges and a distant reflection of the open passage.
    B.Block({177,0,43},{35,302,86},0x714259);
    B.Block({177,0,86},{37,302,3},0xe29a62);
    B.Block({111,0,-4},{281,384,8},0x70344c);
    B.Block(V(135,0,410),V(281,384,33),0x7a4151);
    for(double s:{-1.,1.})
    {
        B.Block(V(135,195*s,192),V(281,19,410),0xd78b52);
        for(double f:{15.,85.,155.})B.Line(V(f,172*s,0),V(f,172*s,394),4,0xffce70,2);
    }
    B.Finish(S,"AfterHours");

}
}
void Book::Words(bool Build)
{
    using namespace Minutes;
    if(Build)Chamber(S);
    double K0=Progress(N),Now=Seconds(),Exit0=Focal(N);
    double Strike=Bell(N.ExitTime,1.44f,.111f)*(N.Exit==1?1.:0.);
    V Teacher=FMath::Lerp(V(777,0,0),V(6810,-53,595),K0);
    double Size=LerpD(2.12,8.13,K0);
    S.Pose("Chief",Teacher,Rot(3.1*Strike,0,0),Same(Size));
    S.Perform("Chief","Manager",Now,1.15f,true);
    S.Pose("TableOfLaw",Teacher-Zed(7.*Strike),Rot::ZeroRotator,Same(Size));
    S.Pose("JuryClock",Teacher,Rot::ZeroRotator,Same(Size));
    S.Pose("Tenure",Teacher+V(59,0,147)*Size,Rot(0,0,-47.-6.*FMath::FloorToDouble(Now)-179.*K0),Same(Size));
    S.Pose("Revised",Teacher+V(65,0,147)*Size,Rot(0,0,56.-.3*Now-73*K0),Same(Size));
    S.Pose("ShortRug",V(0,0,-K0*1570),Rot(0,0,16*K0),V(1.+K0,1.+K0,1.));
    for(int s:{-1,1})
    {
        auto Back=s<0?"WallLeft":"WallRight";
        S.Pose(Back,V(144.+2570.*K0,(655.+1740.*K0)*s,-285*K0),Rot(0,2.8*s*K0,0),V(1.+K0*2.31,1.+3.6*K0,1.+K0*2.1));
    }
    for(int i=0;i<3;i++)Verdict(S,i,Build,T,N,Now);
    for(int i=0;i<2;i++)
    {
        auto Id=Token(TEXT("VerdictArc"),i);
        double Lift0=Inter(N.Slider[2],.27+.123*i,.87+.123*i);
        S.Hide(Id,Lift0<.01||(T.Place.X>3699.+229.*i&&T.Track.X<3636.+229.*i));
        S.Pose(Id,V(3584+229.*i,-610,472-441*(1.-Lift0)),Rot(-72*(1.-Lift0),0,0));
    }
    double Transom=Inter(K0,.72,.998);
    V PortalBase=Threshold-Zed(466.*(1.-Transom));
    S.Hide("AfterHours",Transom<.004);
    S.Pose("AfterHours",PortalBase+U(152.));
    S.Hide("LeftVerdict",Transom<.004);
    S.Hide("RightVerdict",Transom<.004);
    S.Pose("LeftVerdict",PortalBase+V(152,-186*Exit0,0));
    S.Pose("RightVerdict",PortalBase+V(152,186*Exit0,0));
    if(N.Exit==1)
    {
        // A low push to the desk, followed by an uninterrupted pull back
        // along the horizon while the room separates at its actual seams.
        double Look=Inter(N.ExitTime,.11,1.39),Fall=Inter(N.ExitTime,1.39,4.94);
        V From=FMath::Lerp(V(-299,125,134),V(142,-34,183),Look)+Zed(2.9*Strike);
        V At=FMath::Lerp(V(612,0,203),V(704,0,213),Look);
        // The wide half of the dolly follows the opening furniture, then
        // rejoins the gameplay boom at its actual current position.
        double Ribbon0=Inter(N.ExitTime,1.38,3.38)*(1.-Inter(N.ExitTime,3.67,5.83));
        V Eye0=FMath::Lerp(From,T.Track,Fall)+V(-332,-99,493)*Ribbon0;
        V Axis0=FMath::Lerp(At,T.Aim,Fall);
        V Incline0=FMath::Lerp(Axis0,V(1289,44,411),Ribbon0);
        MoveCamera(Eye0,Incline0,LerpD(59.,72.,Fall)+4.25*Ribbon0);
    }
    else if(N.Exit==5||N.Leaf==4)
    {
        double Reframe=N.Leaf==4?1.:Inter(N.ExitTime,0.,.98);
        MoveCamera(FMath::Lerp(T.Track,Threshold+V(192,0,142),Exit0),
                   FMath::Lerp(T.Aim,Threshold+V(560,0,118),Reframe),LerpD(72.,65.,Reframe));
    }
    else if(N.Parallax>.001)
    {
        int I=FMath::Clamp(T.Stage,0,2);
        const V Offset=T.Place-Vantage(I);
        const V Goal=Offset*(1.-Inter(Converge(I),.0,.18));
        // Crossing the sight's sweet spot used to move the virtual eye by
        // half a metre in a frame. Cushion the optics only. Always settle
        // at the exact authored projection before the existing chime.
        V& Residual=S.Homes.FindOrAdd("LensSurvey",Goal);
        if(N.Parallax<.13||N.Aligned||T.Pause>0.f)Residual=Goal;
        else
        {
            const double Dt0=G.GetWorld()->GetDeltaSeconds();
            const double Damp=FMath::Exp(-14.5*FMath::Clamp(Dt0,0.,.125))*(1.-Inter(N.Relax,.08,.251));
            Residual=FMath::Lerp(Goal,Residual,Damp);
        }
        V Sensor=ViewFrom(I)+Residual;
        double Scan=Ease(N.Parallax);
        MoveCamera(FMath::Lerp(T.Track,Sensor,Scan),FMath::Lerp(T.Aim,Light(I)+.33*(Sensor-ViewFrom(I)),Scan),LerpD(72.,62.,Scan));
    }
}
}
