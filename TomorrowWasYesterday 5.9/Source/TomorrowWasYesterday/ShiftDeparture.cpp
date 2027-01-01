#include "ShiftStationery.h"
#include "GameFramework/PlayerController.h"

// A pop-up timetable. The same pass that should have taken two people to
// the sea leads the new intern, alone, straight into the attendance machine.
namespace OfficeSet
{
void BuildHandset(AShiftScenery& S);
void HoldHandset(AShiftScenery&,int,float,float,V,Rot,double,double,bool);
namespace
{
using namespace OfficePress;
constexpr uint32 Harbor=0x145366, Shallow=0x1da29c, Salt=0xfff3ce, Tangerine=0xff633a, Berry=0xcc3141,
    Slip=0xffebbe, CopperRail=0xc8774c, Deep=0x272748, Engine=0x164476, Dome=0x25506e, Pewter=0x6088a3;
constexpr int SetNumber=714;
struct Edition:Batch
{
    void LabelFace(V A,V B,V C,V D,int Id,float L=0,float R=1,float Gain=1)
    {
        double X=0,Y=0,W=1024,H=512;
        if(Id==1){X=1024;Y=0;W=768;H=1024;}
        if(Id==2){X=0;Y=512;W=512;}
        if(Id==3){X=512;Y=512;W=512;}
        if(Id>=4){X=(Id-4)%4*512;Y=1024+((Id-4)/4)*256;W=512;H=256;}
        const int J=Print.Num();
        Face(A,B,C,D,Pure,0,Gain,0);
        auto Point=[&](double I,double K){return V2((X+6+(W-12)*I)/2048.,(Y+6+(H-12)*K)/2048.);};
        Print[J]=Point(L,0);Print[J+1]=Point(R,0);Print[J+2]=Point(R,1);Print[J+3]=Point(L,1);
    }
    void Plate(V P,double W,double H,int Id,float Light=1)
    {
        V Y(0,W*.5,0),Z=AtZ(H*.5);
        LabelFace(P+Z-Y,P+Z+Y,P-Z+Y,P-Z-Y,Id,0,1,Light);
    }
    void TimeFace(double Radius)
    {
        int N=72;
        V O=V::ZeroVector;
        for(int j=0;j<N;++j)
        {
            double U=j*UE_DOUBLE_TWO_PI/N, T=(j+1)*UE_DOUBLE_TWO_PI/N;
            V A=V(0,FMath::Cos(U),FMath::Sin(U)),B=V(0,FMath::Cos(T),FMath::Sin(T));
            int K0=Print.Num();
            Triangle(O,A*Radius,B*Radius,Pure);
            auto Cal=[](V Q){return V2(256+Q.Y*249.,768-Q.Z*249.)/2048.;};
            Print[K0]=Cal(O);Print[K0+1]=Cal(A);Print[K0+2]=Cal(B);
        }
    }
    void PlateBatch(AShiftScenery& S,FName N=NAME_None,V P=V::ZeroVector,Rot F=Rot::ZeroRotator)
    {
        auto Prev=S.InkPass;S.InkPass=S.Paints.FindRef("StationImporter");
        Finish(S,N,nullptr,P,F);S.InkPass=Prev;
    }
    void Sign(Edition& Paper,V P,double W,int Id,Rot A=Rot::ZeroRotator)
    {
        Local(P,A);
        Block({4,0,0},{8,W*1.052,W*.54},Harbor);
        Block({-1,0,0},{3,W*1.015,W*.51},Salt);
        Local({});
        Paper.Local(P,A);Paper.Plate({-3,0,0},W,W*.5,4+Id,1.22f);Paper.Local({});
    }
};
V Track(double X)
{
    return V(X,238*FMath::Sin(X*.0013-.3)+60*FMath::Sin(.0021*X+.6),173.+26*FMath::Sin(X*.0013));
}
V Across(double X)
{
    return (V::UpVector^(Track(X+.2)-Track(X-.2))).GetSafeNormal();
}
Rot Lay(double X){return (Track(X+.5)-Track(X-.5)).Rotation();}

void Bridge(AShiftScenery& S,Edition& Paper)
{
    Edition B;
    for(int j=-30;j<93;++j)
    {
        double X=81.*j;
        V A=Track(X), D=Track(X+81);
        V R=Across(X),Q=Across(X+81);
        auto Left=[&](double Side,double Up){return A+R*Side+AtZ(Up);};
        auto Right=[&](double Side,double Up){return D+Q*Side+AtZ(Up);};
        auto Slab=[&](double Top,double Width,double Height,uint32 Hue,uint32 Edge)
        {
            B.Face(Left(-Width,Top),Right(-Width,Top),Right(Width,Top),Left(Width,Top),Hue);
            for(int H:{-1,1})B.Face(Left(H*Width,Top),Right(H*Width,Top),Right(H*Width,Top-Height),Left(H*Width,Top-Height),Edge);
        };
        Slab(-10,87,49,Harbor,Dome);Slab(-46,91,9,CopperRail,CopperRail);
        Slab(-12,89,12,Tangerine,Tangerine);
        for(int Dir:{1,-1})
        {
            double Y=37*Dir;
            B.Tube(Left(Y,4),Right(Y,4),4.7,4.7,0xb3bdd6,4,8,false);
            B.Face(Left(Y+3,4),Right(Y+3,4),Right(Y+3,-9),Left(Y+3,-9),Deep);
            for(double Level:{10.,27.})B.Tube(Left(81*Dir,Level),Right(81*Dir,Level),1.5,1.5,Gold,-1,6,false);
            B.Line(Left(81*Dir,-9),Left(81*Dir,31),1.8,Harbor);
        }
        for(int K0=0;K0<2;K0++)
        {
            double U=X+K0*40.5;
            V P=Track(U)-AtZ(5);
            B.Local(P,Lay(U));
            B.Block({},{21,131,10},K0?0x915441:0xdd9355);
            B.Local({});
        }
        if(j%5==0)
        {
            B.Local(A,Lay(X));
            B.Block({0,0,-66},{84,207,24},Salt);
            B.Block({0,0,-82},{74,194,8},Berry);
            B.Block({0,0,-312},{63,123,459},0x517792);
            for(int H:{-1,1})B.Block({0,64.*H,-315},{44,10,464},Harbor);
            B.Local({});
            B.Tube(A-AtZ(189),Track(X+183)-AtZ(52),11.,12,Harbor,-1,8);
            B.Tube(A-AtZ(189),Track(X-183)-AtZ(52),11.,12,Harbor,-1,8);
        }
        if((j+1)%9==0)
        {
            V P=A+R*98;
            B.Tube(P-AtZ(53),P+AtZ(252),6,4,Harbor,-1,10);
            B.Tube(P+AtZ(175),P-R*80+AtZ(215),2.9,2.9,Deep,-1,8);
            B.Tube(P+AtZ(215),P-R*168+AtZ(215),3.8,4,Harbor,-1,8);
            B.Tube(P+AtZ(231),P+AtZ(258),5.7,5.7,0xff562b,3,10);
            V Previous=Track(X-729);
            for(int H:{40,136})
            {
                V Start=Previous+Across(X-729)*(98-H)+AtZ(213);
                for(int I=1;I<=8;++I)
                {
                    double U=I/8.;
                    V End=FMath::Lerp(Previous+Across(X-729)*(98-H)+AtZ(213),P-R*H+AtZ(213),U)-AtZ(FMath::Sin(UE_DOUBLE_PI*U)*22);
                    B.Tube(Start,End,1.28,1.28,Deep,-1,5,false);
                    Start=End;
                }
            }
        }
        if((j+3)%13==0 && j>0)
        {
            V P=A+R*148;
            B.Sign(Paper,P+AtZ(114),136,(j/13)%2?2:3,Lay(X)+Rot(0,31,0));
            B.Line(P+AtZ(84),P-AtZ(89),7,Harbor);
            B.Line(P-AtZ(85),A-AtZ(38),6,Harbor);
        }
    }
    B.Finish(S);
}

void Carriage(AShiftScenery& S,Edition& Paper)
{
    constexpr double Length=251;
    for(int I=0;I<5;++I)
    {
        Edition B;
        const bool Nose=I==0,Tail=I==4;
        B.Block({0,0,38},{Length,97,33},Engine);
        B.Block({0,0,56},{Length,99,25},Salt);
        B.Block({0,0,73},{Length,98,14},Tangerine);
        B.Block({0,0,92},{Length,98,29},0x243353);
        B.Block({0,0,119},{Length,99,28},Salt);
        B.Block({0,0,134},{Length+3.,102,7},Harbor);
        B.Block({0,0,141},{Length-8.,90,9},Shallow);
        if(!Tail)B.Block({-131,0,73},{23,80,89},Deep);
        if(Nose||Tail)
        {
            double Side=Nose?1.:-1.;
            B.Ellipse({117*Side,0,74},{72,104,103},Salt,0,20,12);
            B.Ellipse({132*Side,0,89},{51,99,54},0x233958,4,18,10);
            B.Block({132*Side,0,39},{26,90,18},Tangerine);
            for(int Z:{-1,1})
            {
                V P(144*Side,30*Z,58);
                B.Tube(P- V(Side*9,0,0),P,10.1,9.2,CopperRail,4);
                B.Tube(P,P+V(Side*5,0,0),7.4,6.7,Nose?0xffef91:0xff562b,5);
            }
        }
        for(int K0=0;K0<10;++K0)
        {
            double X=(K0-4.5)*24;
            B.Block({X,0,90},{3,100.5,39},Salt);
            for(int H:{-1,1})
            {
                B.Block({X+8.,49.3*H,92},{8,1.3,22.5},0x4b6985,0,0,.95f);
                if(K0%4==I%3)
                    B.Ellipse({X+11.,50.2*H,83},{11,1.8,16},Deep,0,7,5);
            }
        }
        for(int H:{-1,1})
        {
            double X=H*87;
            B.Block({X,0,18},{55,53,18},Deep);
            B.Block({X,0,77},{37,102,96},Shallow);
            B.Block({X,0,77},{1.9,104,96},Deep);
            for(int E:{-1,1})
            {
                B.Block({X+E*9.,0,95},{11.,104,26},Dome);
                B.Tube({X+E*14.,-40,22},{X+E*14.,40,22},14,14,Deep,-1,12);
            }
            B.Block({X*.59,0,150},{38,65,11},Salt);
            for(int F=-1;F<2;F++)B.Block({X*.59+10*F,0,156},{5,54,1.4},Harbor);
        }
        B.Finish(S,K(TEXT("MorningRail"),I));
    }
}

const V ClockBase(486,373,478);
const Rot ClockFacing(0,33,0);
void EastPier(AShiftScenery& S,Edition& Paper)
{
    Edition B;
    V Low=ClockBase-AtZ(337);
    B.Block(Low-AtZ(223),{298,317,666},Salt);
    B.Block(Low+AtZ(56),{342,342,32},Engine);
    B.Block(Low+AtZ(82),{367,361,25},Tangerine);
    V BridgeBase=Low+AtZ(113);
    for(int j=-2;j<=2;++j)
    {
        double Z=59.*j;
        B.Block({Low.X-151,Low.Y,Low.Z-86+Z},{7,249,40},Dome);
        for(int A=0;A<8;A++)B.Block({Low.X-156,Low.Y-117+A*33,Low.Z-86+Z},{11,7,42},Salt);
    }
    for(int j:{-1,1})for(int m:{-1,1})
    {
        V P=BridgeBase+V(j*93,m*103,0);
        B.Block(P+AtZ(72),{36,36,184},Shallow);
        B.Block(P,{69,61,36},Gold);
        B.Block(P+AtZ(145),{55,57,33},Harbor);
    }
    B.Local(ClockBase,ClockFacing);
    V Back(51,0,0);
    B.Tube({-1,0,0},Back,168,174,Harbor,4,52);
    B.Tube({-14,0,0},{-1,0,0},154,160,Gold,4,54);
    B.Tube({-16,0,0},{-14,0,0},146,149,Deep,-1,54);
    B.Tube({36,0,156},{36,0,265},11,8,Deep,4,12);
    B.Ellipse({36,0,260},{31,31,31},Gold,4,14,8);
    B.Triangle({36.,0.,245},{36.,0.,192},{-74,68,236},Tangerine,1,3);
    for(int H:{-1,1})
    {
        B.Block({19,158.*H,-34},{72,28,306},Harbor);
        B.Block({19,158.*H,101},{87,40,19},Tangerine);
        B.Tube({20,158.*H,117},{20,158.*H,167},8,6,Pewter);
        B.Ellipse({20,158.*H,167},{21,21,21},Tangerine);
    }
    B.Block({41,0,-175},{103,399,31},Harbor);
    B.Block({41,0,-191},{123,413,16},Gold);
    B.Tube({-34,0,0},{-17,0,0},10.2,10.2,Berry,4,18);
    B.Line({-23,0,5},{-23,-16,-84},6.5,Deep);
    B.Line({-25,-13,8},{-25,119,-25},4.,Harbor);
    B.Local({});
    Paper.Local(ClockBase+ClockFacing.RotateVector({-18,0,0}),ClockFacing);Paper.TimeFace(143.4);Paper.Local({});
    B.Sign(Paper,V(339,357,248),151,0,ClockFacing);
    B.Finish(S);
    B.Line({-29,0,-19},{-29,0,132},2.02,Berry);
    B.Finish(S,"DepartSecond",nullptr,ClockBase,ClockFacing);
}
void Water(AShiftScenery& S)
{
    Edition B;
    B.Sky();
    B.Face({-13500,-17700,-230},{-13500,17700,-230},{19700,17700,-230},{19700,-17700,-230},0x34aab8,0,1,9);
    B.PlateBatch(S, "MorningTide");
    FRandomStream Dice(417);
    for(int J=0;J<29;++J)
    {
        V P(Dice.FRandRange(-1510,3100),Dice.FRandRange(1150,6480),-225);
        B.Local(P,Rot(0,Dice.FRandRange(-11.,106.),0),Same(Dice.FRandRange(.55,1.35)));
        B.Block({0,0,9},{191,48,18},J%3?0xf36238:Engine);
        B.Block({-18,0,22},{127,44,12},Salt);
        B.Line({-11,0,24},{-11,0,163},2.7,Dome);
        B.Triangle({-12,0,156},{-12,0,41},{-111,5,31},Salt,1.31f);
        B.Triangle({-1,0,140},{-7,0,56},{74,2,38},J%2?Gold:Tangerine,1.1f);
    }
    B.Local({});
    B.Finish(S);
}
void StationGate(AShiftScenery& S,Edition& Paper)
{
    Edition B;
    FRandomStream Dice(260417);
    // The skyline is a wall of yearly ledgers on edge. Stagger tabs and
    // binding cloth so the paper scale becomes legible on the approach.
    for(int J=0;J<169;++J)
    {
        double X=Dice.FRandRange(2810,14260),Y=Dice.FRandRange(-9553,10981);
        if(J<15){X=3326+Dice.FRandRange(-215,863);Y=(J-7)*516.;}
        if(FMath::Abs(Y)<560.&&X<5230.)continue;
        // Put the imprinted cover on the *front*. Blank trim on edges
        // avoids four different, nonuniform scalings of a single spine.
        const double W=Dice.FRandRange(398,817),L=Dice.FRandRange(287,836),H=Dice.FRandRange(1436,3210);
        const double Group=Dice.FRandRange(-5.,9.),Tilt=Dice.FRandRange(-6,3);
        const double High=H-1549.;
        B.Local({X,Y,-1549.},Rot(0,Group,Tilt));
        uint32 Col=J%3?Cover(J):Harbor;
        B.Block({0,0,H*.5},{L,W-14,H},0xfce8bd,0,30);
        B.Block({-L*.5,0,H*.5},{49,W+8,H},Col);
        B.Block({0,0,H},{L+41,W+43,49},Col);
        V Q(-L*.5-26,0,H-81.-W*.572),V0(0,W*.488,0),U(0,0,W*.566);
        B.Face(Q+U-V0,Q+U+V0,Q-U+V0,Q-U-V0,Col,1+J%12);
        for(int K0:{-1,1})B.Block({0,W*.5*K0,H*.5},{L+32,29,H},Col);
        if(J<88 && High>-310)
        {
            for(int F=0;F<5;++F)
            {
                B.Block({-L*.5-29.,0,H-120.-1.16*W-F*72.},{13,W*.84,24},F==1?0xffbd39:Salt);
                B.Block({0,-W*.5-70,H*(.27+.13*F)},{169+F*39.,144,46},Cover(F+J+1));
            }
            B.Pen({-116,31,H},{-110,36,H+Dice.FRandRange(152,839)},22,CopperRail,J%2);
        }
    }
    B.Local({});
    for(int H:{-1,1})
    {
        double Y=H*466.;
        V P=V(3007,Y,145);
        // Twin time clocks, the only way into the office.
        B.Local(P);
        B.Block({0,0,69},{505,378,1298},Harbor);
        B.Block({0,0,706},{526,398,64},0xf3794b);
        B.Block({-253,0,281},{20,341,810},0x293756);
        for(int J=0;J<18;++J)
        {
            double Z=48*J-121;
            B.Block({-272.,0,Z},{51,369,14},J%3?Pewter:Shallow);
            B.Family=2;
            B.Block({-263.,0,Z+11},{4,321,8},J%6?Tangerine:Salt);
            B.Family=0;
        }
        B.Tube({0,0,754},{0,0,888},52,38,Harbor);
        B.Tube({0,0,888},{0,0,937},36,32,Ruby,2);
        B.Local({});
        B.Sign(Paper,{-298+P.X,Y,602},297,H>0?1:11);
        for(int J=0;J<4;++J)
        {
            int I=J*2+(H>0?1:0);
            V Q(1872+253*J,Y*.63,168);
            B.Tube(Q-AtZ(376),Q+AtZ(415),8,6,Dome);
            B.Ellipse(Q+AtZ(411),V(33),Gold);
            B.Sign(Paper,Q+AtZ(338),153,4+I);
        }
    }
    B.Block({3007,0,928},{462,1313,83},Deep);
    B.Block({3007,0,968},{507,1324,32},Gold);
    B.Block({3007,0,1012},{449,1282,77},Harbor);
    B.Stamp({3007,0,1060},4.76,Berry,33);
    B.Line({3007,0,921},{3007,0,804},39,Pewter,4);
    B.Finish(S);
    B.Block({0,0,112},{428,579,139},Berry);
    B.Block({0,0,52},{442,581,42},0x4f2131);
    B.Tube({0,0,163},{0,0,530},103,103,0x923844,4,32);
    B.Finish(S,"MorningPunch",nullptr,{3007,0,559});
    for(int J=0;J<16;J++)
    {
        B.Local({3103.+32*J,-1,464.});
        B.Volume({},{58.,69.,11.},J%11,0);
    }
    B.Finish(S);
}

void Bird(AShiftScenery& S,FName Tag,uint32 Main,uint32 Under)
{
    Edition B;
    V Beak(67,0,6),Back(-13,0,14),Chest(20,0,-13);
    for(int H:{-1,1})
    {
        V Elbow(3,23.*H,5),Foot(-34,11*H,-5);
        B.Triangle(Back,Beak,Elbow,Main,1.22f);
        B.Triangle(Beak,Chest,Elbow,Under);
        B.Triangle(Elbow,Back,Foot,Under,.89f);
        B.Triangle(Chest,Elbow,Foot,Under,.84f);
        B.Triangle(Back,{-76,35.*H,7},Foot,Main);
        B.Triangle(Back,{-76,35.*H,7},{-39,0,-2},Salt,1.1f);
        B.Triangle(Beak,Beak+V(-15,4*H,1.8),Beak+V(-18,3.*H,-5),Tangerine);
        B.Ellipse({37,11.48*H,5},{6,3.9,6},Dome,0,8,5);
    }
    auto* Body=S.Root(Tag,{});
    B.Finish(S,NAME_None,Body);
    for(int H:{-1,1})
    {
        V Lead(23,0,0),Trailing(-34,0,-8),Crest(-12,52.*H,18),Point(-50.,H<0?-78.:97.,30.);
        B.Triangle(Lead,Crest,Trailing,Main,1.14f);
        B.Triangle(Trailing,Crest,Point,Under);
        B.Triangle(Lead,Crest,Point,Slip,.91f);
        B.Triangle(Trailing,Point,Trailing+V(-15,14.*H,0),Under,.94f);
        B.Finish(S,Key(Tag,TEXT("Leaf"),H+1),Body,{0,15.*H,5});
    }
}
void Cards(AShiftScenery& S,Edition& Paper)
{
    Edition B;
    // Bent cardboard with a return stub. Letter crease, punched hole and
    // handwritten correction are separate layers in world space.
    for(int Id=0;Id<2;Id++)
    {
        double W=Id?133.:214.,H=Id?178.:106.;
        auto Bent=[&](double T,double Z)
        {
            double X=Id?-4.6*FMath::Pow((T-.43)*2.,2.):5.1*FMath::Sin(T*6.1)+1.2*T;
            return V(X,W*(T-.5),H*Z);
        };
        for(int I=0;I<28;I++)
        {
            double L=I/28.,R=(I+1)/28.;
            V A=Bent(L,.5),E=Bent(R,.5),C=Bent(R,-.5),D=Bent(L,-.5);
            Paper.LabelFace(A,E,C,D,Id,L,R,1.17f);
            V T(1.33,0,0);
            Paper.Face(A+T,E+T,C+T,D+T,0x875c4b,0,1,0,{0.,.97},{.03,.997});
            Paper.Face(A,E,E+T,A+T,0xfcd9a4,0,1,0,{0.,.96},{.03,.99});
            Paper.Face(D,C,C+T,D+T,0xd09c7a,0,1,0,{0.,.96},{.03,.99});
        }
        Paper.PlateBatch(S,Id?"ArrivalLetter":"SeaPass");
    }
    B.Tube({-2.1,-11,0},{-2.1,19,2.3},.51,.93,Berry,0,7);
    B.Tube({-1.84,-11,-.13},{-2.22,23,-1.74},.71,.36,Berry,0,7);
    B.Finish(S,"Unname");
    B.Pen({-74,61,76},{},4.1,0x873348);
    B.Finish(S,"MorningPen");
}
void Scattered(AShiftScenery& S)
{
    for(int J=0;J<7;++J)
    {
        FName Name=K(TEXT("JourneyBird"),J);
        Bird(S,Name,J==0?0xffb11c:J==1?0x2587ad:Salt,J%2?0x13507c:0xef653b);
    }
    for(int J=0;J<9;++J)
    {
        Edition B;
        for(int I=0;I<9;I++)
        {
            const int K0=I+9*J;
            V P(2037.+442.*I+103*Wave(K0*.31f),1030*Wave(1.78f*K0),363*Wave(.53f*K0)+447);
            B.Local(P,Rot(39*Wave(K0*3.78),K0*37,11*I));
            B.Sheet({},81+J*4.,57+J*2.,25+K0%5,6.,J%3?Cotton:0xffe6b9,4);
        }
        B.Finish(S,K(TEXT("IntakePaper"),J));
    }
}
void Assemble(AShiftScenery& S)
{
    S.FoldSet();S.SceneKey=SetNumber;
    S.Times.Add("TideAA",S.GetWorld()->bIsCameraMoveableWhenPaused?1:0);
    S.GetWorld()->bIsCameraMoveableWhenPaused=true;
    S.EchoRoot=MountActor(S.GetWorld(),"MorningEdition",S.Studio);
    S.ChangeRoot(S.EchoRoot);
    StartInk(S);
    auto* M=LoadObject<UMaterialInterface>(nullptr,TEXT("/Game/NightShift/Press/M_Departures.M_Departures"));
    if(!M)return;
    S.Paints.Add("StationImporter",UMaterialInstanceDynamic::Create(M,S.EchoRoot));
    Edition Paper;
    Water(S);Bridge(S,Paper);EastPier(S,Paper);StationGate(S,Paper);Carriage(S,Paper);
    Paper.PlateBatch(S);
    Cards(S,Paper);
    BuildHandset(S);
    Scattered(S);
    S.ChangeRoot(&S);
    S.Times.Add("MorningClock",0);S.Times.Add("DialLast",0);
}
void AnimateTrain(AShiftScenery& S,float T,float Run,float Turn)
{
    const double Lead=-305+1640.*Run+889.*Turn+23.*T;
    for(int J=0;J<5;++J)
    {
        const double X=Lead-J*269.;
        S.Pose(K(TEXT("MorningRail"),J),Track(X),Lay(X));
    }
    S.Pose("DepartSecond",V::ZeroVector,Rot(0,0,-6.*FMath::FloorToFloat(T)));
    S.Pose("MorningPunch",AtZ(-285.*Bell(Frac(T*.34f),.78f,.118f)));
    for(int J=0;J<9;++J)
    {
        const double U=Wave(T*.52+J*.63);
        S.Pose(K(TEXT("IntakePaper"),J),V(-419+U*312,81*J-356.,148*Wave(T*.92+J)),Rot(U*3,9*Wave(T*.27-J),U*15));
    }
    for(int J=0;J<7;++J)
    {
        FName Tag=K(TEXT("JourneyBird"),J);
        double W=T*(J>1?3.5:3.9)+J*1.23;
        double Flap=FMath::Sin(W);
        V P=J==0?V(-711+904*Run+1642*Turn,-201+352*Run-184*Turn,367+105*Run+11*Flap):
            J==1?V(-574+1091*Run+2283*Turn,38+171*Run-94*Turn,432+59*Run+24*Flap-101*Turn):
            V(562.+411*J+414*Wave(T*.27+J),-244+771*Wave(T*.23+J*2.87),704+181*Wave(T*.54+J*.68));
        if(J<2)P+=V(33*Wave(T*.61+J),42*Wave(T*.44+J),24*Wave(T*.86+J));
        S.Pose(Tag,P,Rot(6*Wave(W*.5),J<2?4.+15*Wave(W*.29):38*Wave(W*.51),8*Wave(W*.37)),Same(J>1?.54:.78));
        for(int H:{-1,1})
            S.Pose(Key(Tag,TEXT("Leaf"),H+1),V::ZeroVector,Rot(3*Flap,2*Flap,H*(11.+Flap*22)));
    }
}
}

void Prelude(AShiftDirector& G,float Dt)
{
    auto& S=*G.Set;
    auto& R=G.R;
    int Step=R.Part;
    float Elapsed=R.Time;
    if(S.SceneKey!=SetNumber)Assemble(S);
    if(!S.InkPass||!S.Paints.Contains("StationImporter"))return;
    const float T=(S.Times.FindOrAdd("MorningClock")+=Dt);
    const float Rise=Blend(T,0,5.7f);
    // The player can acknowledge a document before a dolly ends. Continue
    // its motion beneath the next cue rather than snapping to an endpoint.
    auto Passage=[&](FName Tag,int Index,float Length)
    {
        if(Step<Index)return 0.f;
        const float Begin=S.Times.FindOrAdd(Tag,T-(Step==Index?Elapsed:Length));
        return float(Blend(T-Begin,0,Length));
    };
    const float Run=Passage("StationDeparture",1,3.42f);
    const float Turn=Passage("StationTurn",2,3.91f);
    const float Signed=Step<3?0:Blend(Elapsed,.18f,.82f);
    const double Drifting=G.Settings->Gentle?0.:1.;
    V Lens0(-1791+690*Rise,-873-251*Rise,806-233*Rise);
    V Look(252,-221+52*Rise,439-71*Rise);
    Lens0=FMath::Lerp(Lens0,V(-162,-578,633),Run);
    Look=FMath::Lerp(Look,V(846,113,448),Run);
    Lens0=FMath::Lerp(Lens0,V(1362,-63,470),Turn);
    Look=FMath::Lerp(Look,V(2962,-266,685),Turn);
    Lens0+=V(27*Wave(T*.38f),9*Wave(T*.62f),11*Wave(T*.52f))*Drifting;
    const double Fov=67-6.*Run+5.*Turn;
    Rot Aim=(Look-Lens0).Rotation();
    V Sun=V(1,.37-.16*Run,.189+.06*Rise).GetSafeNormal();
    const float Hour=.31f-.19f*Run+.211f*Turn;
    Grade(S,Lens0,Hour,193,Sun,.98f);
    auto* Print=S.Paints.FindRef("StationImporter").Get();
    Print->SetScalarParameterValue("Hour",Hour);
    Print->SetScalarParameterValue("Lift",T);
    Print->SetScalarParameterValue("Density",.93f);
    Print->SetVectorParameterValue("Sunward",FLinearColor(Sun.X,Sun.Y,Sun.Z));
    AnimateTrain(S,T,Rise*.61f+Run*.39f,Turn);
    // Bind the cards to the photographic frustum rather than a fixed world
    // plane. The pages stay legible even on tall editor viewports.
    const double Aspect=G.Panel.X/FMath::Max(1.,G.Panel.Y);
    const double Width=493.*FMath::Max(1.,Aspect/1.82);
    const double Distance=.5*Width/FMath::Tan(.5*FMath::DegreesToRadians(Fov));
    const double Idle=Wave(T*.85f)*Drifting;
    auto Hand=[&](FName Id,FVector Local0,Rot Rotate,double Scale)
    {
        auto Orient=(Aim.Quaternion()*Rotate.Quaternion()).Rotator();
        S.Pose(Id,Lens0+Aim.RotateVector(Local0),Orient,Same(Scale));
    };
    HoldHandset(S,Step,Elapsed,T,Lens0,Aim,Distance,Width,G.Settings->Gentle);
    bool Ticket=Step==1 || (Step==2&&Elapsed<.72f);
    bool Letter=Step>=2;
    S.Hide("SeaPass",!Ticket);S.Hide("ArrivalLetter",!Letter);S.Hide("Unname",Step<3);S.Hide("MorningPen",Step<3);
    if(Ticket)
    {
        const float LiftStart=S.Times.FindRef("StationDeparture");
        const double Lift=1.-Blend(T-LiftStart-(Step==2?Elapsed:0.f),.57f,1.51f);
        double Move=Step==1?Lift:FMath::Lerp(Lift,1.,double(Blend(Elapsed,0,.714f)));
        Hand("SeaPass",{Distance,Width*.179+Move*92,-42+1.61*Idle-Move*295},Rot(-11,7+Move*26,6+Idle*1.61+Move*21),1.);
    }
    if(Letter)
    {
        const float Start2=S.Times.FindOrAdd("LetterTime",T-(Step==2?Elapsed:2.4f));
        const double Move=(1.-Blend(T-Start2,1.24f,2.39f))*(Step==3?1.-Blend(Elapsed,0,.215f):1.);
        const double Near=Step==3?Blend(Elapsed,.91f,1.216f):0.;
        const V P(Distance-.66*Near*Distance,Width*(.233-.224*Near)+Move*92,-12+Idle*1.42-Move*337);
        Rot Angle(-7.8,10.-Move*20,-5.7+Idle*1.71-Move*41);
        Hand("ArrivalLetter",P,Angle,1.04);
        if(Step>=3)
        {
            double Travel=Signed<.53?Signed/.53:1-(Signed-.53)/.47;
            double Lower=Blend(Elapsed,.02f,.177f)*(1-Blend(Elapsed,.81f,1.18f));
            Hand("MorningPen",P+Angle.RotateVector(V(-3.4-29*(1.-Lower),-11.+34*Travel+119*(1.-Lower),-18.+4*Travel-4*Signed+44*(1.-Lower))),Angle,1.);
            Hand("Unname",P+Angle.RotateVector(V(-1.,0,-19.6)),Angle,FMath::Max(.001f,Blend(Elapsed,.205f,.55f)));
        }
    }
    G.SetCam(S.Studio+Lens0,Aim,Fov);
    // The office (including the original Level Sequence) waits at frame zero.
    // Only update this view. Never enable movement ticks while the game is paused.
    if(G.PC->PlayerCameraManager)G.PC->PlayerCameraManager->UpdateCamera(0.f);
}
void LeaveStation(AShiftDirector& G)
{
    if(G.Set && G.Set->SceneKey==SetNumber)
    {
        G.GetWorld()->bIsCameraMoveableWhenPaused=G.Set->Times.FindRef("TideAA")>.5;
        G.Set->Paints.Remove("StationImporter");
        G.Set->FoldSet();
        if(G.SavedCamera)G.PC->SetViewTarget(G.SavedCamera);
        else G.ReturnView();
    }
}
}
