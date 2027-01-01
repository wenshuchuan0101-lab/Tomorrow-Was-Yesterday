#include "ShiftStationery.h"
#include "Camera/PlayerCameraManager.h"

// 08:59. The little desk that is also the terminal of the morning commute.
// Geometry belongs only to the paused title. No widget advances office time.
namespace OfficeSet
{
namespace Jacket
{
using namespace OfficePress;
constexpr int Number=716;
constexpr uint32 Rail=0x104358, Indigo=0x183152, Night=0x292542, Oat=0xffeed2, Brass=0xffb33e,
    Vermilion=0xf2412b, Scarlet=0xc63047, Blue=0x1559a3, Green=0x0b8e91, Linen=0xf6ce95, Coal=0x30213c;
const V ClockAt(3298,1068,-233);
const Rot Head(0,16,0);
V Corner(double Angle,double Dist,double X=0)
{
    return V(X,FMath::Cos(Angle)*Dist,FMath::Sin(Angle)*Dist);
}
// Title-only bindings. Keep the same curved paper and the city silhouettes.
// Use unprinted fabric and stock here, leaving the shared journal atlas untouched.
FColor Swatch(uint32 Hex)
{
    return FColor(uint8(Hex>>16),uint8(Hex>>8),uint8(Hex),255);
}
void AirOnEdge(Batch& B,int32 First,float Base,float Fall)
{
    // Per-vertex bounce from the cool buildings, restricted to the lower prop tiers.
    // The skyline, sky, two birds, centre of the desk and the clock never go through this.
    for(int32 K0=First;K0<B.Vert.Num();++K0)
    {
        const V& P=B.Vert[K0];
        float Fringe=FMath::Max(Blend(FMath::Abs(P.Y-35),234.,674.),Blend(-P.X,196.,603.));
        float Under=Blend(-P.Z,25.,540.);
        float W=FMath::Clamp(Base+Fall*(.48f*Fringe+.77f*Under),0.f,.68f);
        FColor& C=B.Tones[K0];
        const FColor Cool=Swatch(P.Z<-157.?0x8098b8:0x6e88a6);
        C.R=uint8(FMath::Lerp(float(C.R),float(Cool.R),W)+.5f);
        C.G=uint8(FMath::Lerp(float(C.G),float(Cool.G),W)+.5f);
        C.B=uint8(FMath::Lerp(float(C.B),float(Cool.B),W)+.5f);
    }
}
void Unprinted(Batch& B,V Size,int Design,int Detail,double Curve,uint32 Dye=0)
{
    int32 First=B.Vert.Num();
    B.Volume({},Size,Design,Detail,Curve);
    const FColor Base0=Swatch(Cover(Design));
    const FColor Welt=Swatch(Mix(Cover(Design),Cotton,.17f));
    for(int32 K0=First;K0<B.Vert.Num();++K0)
    {
        // Atlas cell 30 is the edge of a ream, with no lettering.
        const V2& Tex=B.Print[K0];
        const int Cell=FMath::FloorToInt(Tex.Y*8.)*8+FMath::FloorToInt(Tex.X*8.);
        if(Cell!=0 && Cell!=30)
        {
            B.Print[K0]=V2(.0625,.0625);
            B.Surface[K0].X=0;
        }
        if(Dye)
        {
            FColor& C=B.Tones[K0];
            if(C==Base0)C=Swatch(Dye);
            else if(C==Welt)C=Swatch(Mix(Dye,Cotton,.083f));
        }
    }
}
// A recessed luminous face and three solid enamel numerals in desk coordinates.
// Digit strokes respect the camera parallax in the animated cover.
void Terminal(Batch& B)
{
    B.Block({17,-12,263},{7,132,99},0x326374);
    B.Slate({12,-12,263},119,86,0,0xffe9bd);
    const uint32 Mark=0x112f42;
    const double X=10.;
    auto RoundZero=[&](double Y)
    {
        auto Point=[&](double A,double R)
        {
            const double U=FMath::Cos(A),W=FMath::Sin(A);
            auto Arc=[](double T){ return FMath::Sign(T)*FMath::Pow(FMath::Abs(T),.72); };
            return V(X,Y+(14.-R)*Arc(U),263.+(23.-R)*Arc(W));
        };
        for(int i=0;i<36;++i)
        {
            const double A=UE_TWO_PI*i/36.,D=UE_TWO_PI*(i+1)/36.;
            B.Face(Point(A,0),Point(D,0),Point(D,6.9),Point(A,6.9),Mark,0,1,7);
        }
    };
    RoundZero(-46.);RoundZero(-11.);
    B.Face({X,10,286},{X,39,286},{X,39,279},{X,10,279},Mark,0,1,7);
    B.Face({X,31,279},{X,39,279},{X,22,240},{X,14,240},Mark,0,1,7);
}
void BurgundySeal(Batch& B)
{
    B.Local({186,-177,4},Rot::ZeroRotator,Same(1.75));
    B.Tube({},AtZ(7),58,58,0x472237,0,40);
    B.Tube(AtZ(7),AtZ(21),64,62,0x773145,0,40);
    B.Tube(AtZ(21),AtZ(32),56,50,0x352539,0,36);
    B.Tube(AtZ(32),AtZ(68),34,15,0x812e43,0,36);
    B.Tube(AtZ(67),AtZ(102),15,18,0x6d293f,0,36);
    B.Loop(AtZ(86),16,1.8,0xbf8d64,36,4);
    B.Ellipse(AtZ(117),{61,61,69},0x84354a,0,32,20);
    B.Local({});
}
void Alarm(AShiftScenery& S)
{
    Batch B;
    B.Family=10;
    B.Tube({22,0,0},{18,0,0},559,559,0xffdf92,10,96);
    B.Tube({18,0,0},{10,0,0},544,538,0xffeca1,10,96);
    B.Tube({11,0,0},{7,0,0},437,430,0xffeeb8,10,88);
    for(int i=0;i<120;i++)
    {
        double A=i*UE_TWO_PI/120;
        V R=Corner(A,1.);
        if(i%2==0)
        {
            V Q=Corner(A+UE_HALF_PI,i%10==0?3.86:1.54);
            B.Face(-Q+Corner(A,521),Q+Corner(A,521),Q+Corner(A,i%10==0?457:493),-Q+Corner(A,i%10==0?457:493),0xdd682d,0,1,11);
        }
        if(i%3==0)B.Triangle(R*567,R*583,Corner(A+.024,567),0xffdd67,1.14f,11);
        if(i%4==0)
        {
            V Q=Corner(A+UE_HALF_PI,1.01);
            double L=i%12?640.:712.;
            B.Face(-Q+R*598,Q+R*598,Q+R*L,-Q+R*L,0xffd46b,0,1,11);
        }
    }
    B.Tube({-39,0,0},{5,0,0},32,32,0xb04c38,11);
    B.Tube({-39,0,0},{-54,0,0},16,16,0xffdd64,10);
    for(int i=0;i<2;i++)
    {
        double U=i?UE_HALF_PI+.094:UE_PI+.08;
        V P=Corner(U,i?401:275,-21.);
        B.Line({-21,0,0},P,i?7.2:11.2,0x97393b,11);
        B.Tube(P,P+Corner(U,46),i?8.4:12.3,0,0xb84231,11,6);
    }
    B.Finish(S,"FirstBell",nullptr,ClockAt,Head);
    B.Tube({-31,0,-107},{-31,0,428},4.8,2.9,0x9a3845,11);
    B.Tube({-33,0,-98},{-38,0,-98},15,14,0x9a3845,11);
    B.Finish(S,"LastMinute");
}
void District(AShiftScenery& S)
{
    Batch B;
    B.Sky();B.Finish(S,"FilingSky");
    FRandomStream Die(40606);
    // A printed city. Upper-floor windows are lights behind black tab dividers.
    for(int j=0;j<189;j++)
    {
        double X=Die.FRandRange(4900,15800);
        double Y=Die.FRandRange(-9910,10420);
        double Height=Die.FRandRange(-1710,420)+FMath::Abs(Y)*.092;
        double D=Die.FRandRange(256,718);
        double W=Die.FRandRange(212,711);
        if(FMath::Abs(Y/X-.28)<.17)Height-=860;
        bool Slim=j%3==0;
        uint32 Cover0=Slim?Rail:j%4==2?Vermilion:j%3==1?Indigo:Green;
        B.Local({X,Y,Height},Rot(0,Die.FRandRange(-34,39),0));
        B.Block({0,0,-2280},{D,W,4551},Cover0);
        B.Block({0,0,0},{D+9,W+9,41},0xeeb197);
        B.Block({0,0,21},{D*.94,W*.82,25},Cover0);
        B.Block({0,0,79},{D*.34,W*.43,123},Cover0);
        B.Block({0,0,206},{9.,10.,245},0x2c2644);
        B.Block({0,0,327},{15,15,18},Ruby);
        B.Family=2;
        for(int i=0;i<22;i++)
        {
            if(!Die.RandRange(0,5))continue;
            V Light(-D*.5-4,W*.156*(Die.RandRange(0,4)-2),-100.-i*99);
            B.Block(Light,{17,W*.145*Die.RandRange(1,3),47},i%2?0xffcb7d:0x8cdde1);
        }
        B.Family=0;
        if(j%53==52)B.Finish(S);
    }
    B.Finish(S);
    for(int i=0;i<37;i++)
    {
        double X=Die.FRandRange(810,8411),Y=Die.FRandRange(-3311,6660);
        if(i<5)
        {
            const V Spot[]={{1090.,-998,0},{1200,1562,0},{2362,74,0},{2270,2011,0},{589,-428,0}};
            X=Spot[i].X;Y=Spot[i].Y;
        }
        double Z=Die.FRandRange(-1304,420);
        if(FMath::Abs((Y+340)/(1780+X)-.28)<.161)Z=-1060-180*Wave(i);
        if(i==0)Z=122;if(i==1)Z=271;if(i==2)Z=-560;if(i==3)Z=-125;if(i==4)Z=-1420;
        double W=Die.FRandRange(355.,652.),D=W*1.41;
        float Orientation=Die.FRandRange(-33,36);
        for(int j=0;j<18;++j)
        {
            V Top(X+93*Wave(Orientation-.184*j),Y+39*Wave(i*.52+j*.192),Z-j*119.);
            B.Local(Top,Rot(0,Orientation+j*11.9,0));
            Unprinted(B,{D,W,119},i+j*5,(j<4&&i<=3)?1:0,.018);
            if(j==0 && i<22 && i!=2 && FMath::Abs((Y+340)/(1780+X)-.28)>.119)
            {
                double H=Die.FRandRange(445.,978.);
                V Foot(-43,21,3),Tip=Foot+V(i%2?67:-39,35,H);
                B.Pen(Tip,Foot,21.6,Cover(i+1),i%2);
            }
            if(j==3&&i<16)
            {
                B.Pen({31,-W*.89,-23},{45,W*.8,37},28.8,Cover(i),1);
            }
        }
        B.Finish(S);
    }
}

V LoopPoint(double U)
{
    return {64+708.*FMath::Cos(U),34+823.*FMath::Sin(U),15.-66.*FMath::Cos(U)+23.*FMath::Sin(2*U)};
}
Rot CarriageAngle(double U)
{
    return (LoopPoint(U-.001)-LoopPoint(U+.001)).Rotation();
}
void Viaduct(AShiftScenery& S)
{
    Batch B;
    auto Track=[](double U,double Side,double Up){return LoopPoint(U)+CarriageAngle(U).RotateVector(V(0,Side,Up));};
    for(int j=0;j<134;j++)
    {
        double U=UE_TWO_PI*j/134.,V1=UE_TWO_PI*(j+1)/134.;
        for(double Side:{-21.,21.})
        {
            B.Line(Track(U,Side,0),Track(V1,Side,0),1.85,0xcf9f69,4);
            B.Line(Track(U,Side,-6.6),Track(V1,Side,-6.6),3.32,0x4b6178);
        }
        B.Local(LoopPoint(U),CarriageAngle(U));
        B.Block({0,0,-4.55},{6.1,55,4.5},0x816563);
        if(j%6==1)
        {
            double Bottom=-211.-238.*(1+Wave(.47f*j));
            B.Block({0.,0.,Bottom-17},{23,28,FMath::Abs(Bottom*2)},0x435775);
            B.Block({0,0,-13},{32,59,10},0x986354);
            B.Block({0.,0.,Bottom},{27,32,3.8},0xab866a);
            B.Block({0,0,-19},{30,48,2},0xb79678);
            for(int side:{-1,1})B.Line({0,24.*side,-18},{0,10.*side,-63},2.85,0x48536a);
        }
        B.Local({});
    }
    AirOnEdge(B,0,.09f,.42f);
    B.Finish(S);
    // A second line hundreds of storeys below the tower.
    for(int j=0;j<120;++j)
    {
        auto Track2=[](int k,int side){return V(1682.+325*Wave(k*.071f)+36*side,k*55.-2267,-575-74*Wave(k*.063f));};
        for(int side:{-1,1})B.Line(Track2(j,side),Track2(j+1,side),3.65,0x4a5370);
        B.Line(Track2(j,-1),Track2(j,1),2.24,0x445974);
        if(j%7==0)B.Block(Track2(j,0)-AtZ(1730.),{53,42,3460.},0x415573);
    }
    AirOnEdge(B,0,.12f,.47f);
    B.Finish(S);
}
void Commuters(AShiftScenery& S)
{
    Batch B;
    for(int I=0;I<6;I++)
    {
        bool Loco=I==0||I==5;
        B.Block({0,0,19},{148,55,25},I%2?0xb46858:0xc47a60);
        B.Block({0,0,27},{148,55.6,6},0xcb9a63);
        B.Block({0,0,44},{146,55,32},0xe9dbbe);
        B.Block({0,0,57},{147,53,8},0xc5b498);
        B.Block({0,0,64},{118,40,9},0x78788b);
        B.Block({0,0,69},{50,37,3},0xded1ba);
        B.Block({0,0,8},{147,49,6},0x3d3d56);
        for(int D:{-1,1})
        {
            if((D==1&&I!=0)||(D==-1&&I!=5))
            {
                B.Block({D*78.8,0,16},{18,12,8},0x344960);
                B.Block({D*76.,0,34},{10.2,18,36},0x425672);
                for(int k=0;k<2;k++)B.Block({D*(77.+k*3.),0,34},{1.1,21,38},0x665067);
            }
            B.Block({D*74.,0,41},{2,44,23},0x344960);
            B.Block({D*75.,0,54},{2,21,5},0xd6af70);
            B.Block({0,28.*D,26},{149,1.23,1.7},0x6b3338);
            for(int j=0;j<6;j++)
            {
                V A(j*21.-53,D*28.,43);
                if(j==1||j==4)
                {
                    B.Block(A-AtZ(9),{20,2.14,44},0x964e4b);
                    B.Block(A,{15,3,17},0x344960);
                    B.Block(A-AtZ(9),{1.,4.,44},0xded1ba);continue;
                }
                B.Block(A,{18,2,19},0x425672);
                B.Block(A+AtZ(3),{14,2.7,8},0xf0d9b1,0,0,.93f);
                B.Block(A+V(2,0,-2),{5,3,8},0x3e4a60);
            }
            B.Tube({D*49.,-23.,7},{D*49.,23.,7},7,7,0x32304a,4);
            if(Loco)
                B.Ellipse({I==0?75.:-75.,15.*D,23.},{5,8,8},0xded1ba,5,12,6);
        }
        AirOnEdge(B,0,.093f,.26f);
        B.Finish(S,K(TEXT("CoverTrain"),I));
    }
}

void Tabletop(AShiftScenery& S)
{
    Batch B;
    FRandomStream Angle(40417);
    // A darker eucalyptus notebook, lighter toward the central task light.
    const uint32 Cloth[]={0x345a48,0x526584,0x927064,0x5e7890,0x887677,0x4e687a,0x6f6981};
    for(int J=0;J<=19;++J)
    {
        double Tilt=12.-J*9.3+Angle.FRandRange(-4,4);
        B.Local({23+18*Wave(J*.9),39+31*Wave(J*4.),-J*112.},Rot(0,Tilt,0));
        int32 Start=B.Vert.Num();
        Unprinted(B,{839,718,112.6},J==0?3:5*J+3,J<7?2:0,J?.021:.009,Cloth[J==0?0:1+(J-1)%6]);
        if(J==2||J==4||J==9)
        {
            double Y=412.*(J==2?1:-1.);
            B.Label({-25,Y,-54},749,198,0,0xddd7ca);
            B.Pen({-617,Y,-26},{553,Y+11,-26},23,0x5e7289,1);
        }
        AirOnEdge(B,Start,J?.12f:0.f,J?.38f:.24f);
    }
    B.Finish(S);
    // The nib and both barrels rest on the upper side of the sheets.
    // The foreground pencil clears the stack and no longer runs through the seal.
    B.Local({-124,296,5.2},Rot(0,-11,0));B.Sheet({},249,113,0,.50,0xfff0d8);
    B.Local({-298,-68,4.1},Rot(0,17,0));B.Sheet({},161,137,0,.6,0xffefd6);
    B.Local({-119,-157,54},Rot(0,-12,0));Unprinted(B,{195,166,51},1,2,.014,0xd0904d);
    B.Local({-107,-169,84},Rot(0,12,0));Unprinted(B,{202,166,29},2,2,.013,0x98435a);
    B.Local({-123,-167,110},Rot(0,-10,0));Unprinted(B,{174,146,25},7,2,.012,0xb8574e);
    B.Label({-2,17,2},88,101,0,0xfac552);
    B.Local({});
    B.Pen({-130,-18,19.8},{-375,57,19.8},13.9,0xfbbf45,1);
    B.Pen({210,325,21.4},{-222,325,25.37},16.7,0xcf502f,0);
    BurgundySeal(B);
    // One warm birch cabinet, with three matching drawer fronts and brass pulls.
    B.Local({50,97,14},Rot(0,-14,0));
    B.Block({0,0,157},{162,345,16},0xffcb75);
    B.Block({0,0,147},{154,334,11},0x976341);
    B.Block({59,0,99},{10,320,83},0x94623e);
    for(double Y:{-148.,148.})for(double X:{-65.,65.})
    {
        B.Line({X,Y,0},{X,Y,149},6,Rail);
        B.Line({X,Y,1},{X,Y,19},8.4,Indigo);
    }
    B.Block({0,-106,66},{161,79,121},0x8b6548);
    for(int j=0;j<3;j++)
    {
        B.Block({-84,-106,32+38.*j},{9,72,34},0xd29e66);
        B.Line({-93,-122,39+38.*j},{-93,-90,39.+38*j},2.17,0xffdb8c,4);
    }
    B.Block({22,-12,171},{59,85,11},Indigo);
    B.Block({31,-12,219},{25,21,101},Rail);
    B.Block({29,-12,263},{22,145,113},Night);
    Terminal(B);
    B.Block({-48,-12,173},{39,122,12},0x243450);
    for(int r=0;r<4;r++)for(int j=0;j<12;j++)
        B.Block({-60.+8.*r,-62.+9.*j,182},{6.67,7.1,6.1},(r==0&&j==0)?Gold:r%3?0x92d6cd:Linen);
    B.Sheet({-11,96,166},74,58,0,.27,0xffeed7);
    B.Pen({7,120,169.2},{-44,76,169.2},2.33,0xb44935,1);
    B.Tube({-41,-109,169},{-41,-109,201},13,14,0xe76b22,4,27);
    B.Tube({-41,-109,201},{-41,-109,202},12,12,Coal);
    B.Tube({42,135,163},{42,135,174},21,20,Indigo);
    B.Tube({42,135,174},{61,154,302},3,3,Rail);
    B.Tube({61,154,302},{42,82,347},3,3,Indigo);
    B.Ellipse({61,154,302},{15,15,15},Gold);
    B.Line({42,82,347},{36,80,339},4.3,Indigo);
    B.Tube({25,69,310},{40,82,341},39,15,Gold,4,24);
    B.Ellipse({25,70,311},{40,42,26},0xffe397,10,18,10);
    B.Local({-153,143,15},Rot(0,-33,0));
    B.Tube({},{0,0,96},7,8,0x41596d);
    B.Tube({0,0,3},{0,0,61},10,11,Indigo);
    for(int i=0;i<5;i++)
    {
        V Toe=Radial(i*UE_TWO_PI/5.)*63;
        B.Line({0,0,21},Toe+AtZ(8),4.67,Indigo);
        B.Ellipse(Toe+AtZ(2),{22,22,22},Night);
    }
    B.Ellipse({0,0,98},{122,117,34},0xd34332);
    B.Block({-56,0,146},{17,19,120},Indigo);
    B.Ellipse({-57,0,189},{29,123,134},Vermilion);
    for(double Y:{-53.,53.})
    {
        B.Line({-5,Y,87},{-5,Y,137},4.77,Rail);
        B.Block({-5,Y,139},{62,14,7},Night);
    }
    B.Local({});
    B.Finish(S);
}
void Crane(AShiftScenery& S,FName Id,uint32 Body,uint32 Wing)
{
    Batch B;
    B.Family=3;
    V Neck(26,0,19),Head0(40,0,57),Root(-11,0,20),Tail(-57,0,50);
    auto* Bird=S.Root(Id,{});
    for(int i:{-1,1})
    {
        V Joint(-7,i*16,28),Chest(9,i*11,2);
        B.Triangle({-34,0,0},Chest,Joint,Body);
        B.Triangle({-34,0,0},Chest,{5,0,0},Wing);
        B.Triangle({-34,0,0},Tail,Joint,Wing);
        B.Triangle(Joint,Tail,Root,Body);
        B.Triangle(Joint,Root,Head0,Body);
        B.Triangle(Head0,Chest,Joint,Wing);
        B.Triangle(Chest,Head0,Neck,Oat);
        B.Triangle(Neck,Chest,{7,0,0},Body);
        B.Triangle(Head0,{38,6.*i,48},{64,0,42},Vermilion);
        B.Ellipse({38,5.*i,51},{4,4,4},Night,4,7,5);
    }
    B.Finish(S,NAME_None,Bird);
    for(int i:{-1,1})
    {
        double L=(i<0&&Id=="RedLetter")?64:87;
        V A(20,0,0),U(-23,0,-7),H(1,32*i,11),Point(-48,L*i,23);
        B.Triangle(H,A,Point,Oat,.98f,3);
        B.Triangle(A,U,H,Wing);
        B.Triangle(U,H,Point,Body);
        B.Finish(S,Key(Id,TEXT("InkWing"),i+1),Bird,{-4,14.*i,20});
    }
}
void Letters(AShiftScenery& S)
{
    Crane(S,"RedLetter",0xffae22,0xfc5621);
    Crane(S,"BlueLetter",0x59d7cd,0x1767a2);
    for(int j=0;j<29;j++)
    {
        Batch B;
        B.Sheet({},141+(j%4)*18,111.+14*(j%5),0,6.+j%12,0xffefd9);
        B.Finish(S,K(TEXT("Application"),j));
    }
}
void Embark(AShiftScenery& S)
{
    S.FoldSet();S.SceneKey=Number;
    S.Times.Add("CoverAA",S.GetWorld()->bIsCameraMoveableWhenPaused?1:0);
    S.GetWorld()->bIsCameraMoveableWhenPaused=true;
    S.EchoRoot=MountActor(S.GetWorld(),"Frontispiece",S.Studio);
    S.ChangeRoot(S.EchoRoot);
    StartInk(S);
    District(S);Alarm(S);Tabletop(S);Viaduct(S);Commuters(S);Letters(S);
    S.ChangeRoot(&S);
    auto& D=*S.Dir;
    D.PC->PlayerCameraManager->UnlockFOV();
}
void TickCover(AShiftDirector& G,float Dt)
{
    auto& S=*G.Set;
    if(S.SceneKey!=Number)Embark(S);
    if(!S.InkPass)return;
    bool Calm=G.Settings->Gentle;
    float Strength=Calm?.0f:1.f;
    float& T=S.Times.FindOrAdd("Overture");
    T+=Dt*(Calm?.45f:1.f);
    for(int i=0;i<6;i++)
    {
        double Angle=4.35+(.197*i)-T*.276;
        S.Pose(K(TEXT("CoverTrain"),i),LoopPoint(Angle),CarriageAngle(Angle));
    }
    float Tail=FMath::FloorToFloat(T);
    float Swing=Blend(Frac(T),.0f,.11f);
    S.Pose("LastMinute",ClockAt,Rot(0,16,(Tail+Swing)*6-6.));
    for(int j=0;j<2;j++)
    {
        FName Tag=j?"BlueLetter":"RedLetter";
        // Two different book marks, one full circuit. Lift vertically while
        // the desk is close. Acceleration, the bank, and the return heading
        // all close on the first tangent, including across the phase wrap.
        float Phase=T*4.12f+j*1.72f;
        float Arc=Frac((T+(j?11.1f:5.f))/17.5f);
        float Elevation=InOut(Arc,.22f,.385f,.793f,.987f);
        float Flight=InOut(Arc,.314f,.427f,.776f,.877f);
        double Lap=Blend(Arc,.327f,.868f);
        double H=FMath::Sin(Phase);
        V Rest=j?V(-116,-166,115.):V(-303,144,4.);
        double Depart=j?3.58:2.68;
        double Az=Depart+Lap*UE_TWO_PI;
        V Air(258.+625.*FMath::Cos(Az),50.+492.*FMath::Sin(Az),j?479.:544.);
        V P=FMath::Lerp(Rest,Air,double(Flight));
        P.Z=FMath::Lerp(Rest.Z,Air.Z+19.*H+43.*Wave(Az),double(Elevation));
        double Aim=FMath::RadiansToDegrees(Az)+90.;
        double Turn=5.3*FMath::Sin(Phase*.325)*Elevation;
        double Flutter=InOut(Arc,.196f,.33f,.875f,.995f);
        double Bank=Flight*(9.+5.*Wave(Az));
        S.Pose(Tag,P,Rot(3.5*H*Flutter+6.*(Elevation-Flight),Aim+Turn,-Bank),Same(j?1.21:1.38));
        for(int Side:{-1,1})
        {
            double Raise=28.*Flutter*H+26.*(1-Flutter)+6;
            S.Pose(Key(Tag,TEXT("InkWing"),Side+1),{},Rot(0,0,-Side*Raise));
        }
    }
    for(int j=0;j<29;j++)
    {
        double A=Frac(1.3711*j-T*(.032+.0042*(j%4)));
        V P(460.+float((j*493)%2300),-814.+j%7*429+189.*FMath::Cos(T*.41+2*j),A*2260.-1700.);
        double Size=.43+(j%5)*.11;
        S.Pose(K(TEXT("Application"),j),P,Rot(69*Wave(T*.87+j*3),T*8+j*55.,T*13+21*j),Same(Size*InOut(A,0,.12f,.89f,1)));
    }
    double AR=G.Panel.X/FMath::Max(1.,G.Panel.Y);
    float& MouseX=S.Times.FindOrAdd("SlotViewerX");
    float& MouseY=S.Times.FindOrAdd("SlotViewerY");
    float X=FMath::Clamp(float((G.Pointer.X-800)/800.),-1.f,1.f);
    float Y=FMath::Clamp(float((G.Pointer.Y-450)/450.),-1.f,1.f);
    MouseX=FMath::FInterpTo(MouseX,X,Dt,2.07f);
    MouseY=FMath::FInterpTo(MouseY,Y,Dt,2.07f);
    float Open=1-Blend(T,0,3.41f);
    V Where(-1780.+Strength*(23*Wave(T*.33f)-Open*59),-367.+Strength*(-47*MouseX+49*Wave(.21*T)),800.+Strength*(26*MouseY+18*Wave(.33*T)));
    V Look(0,-347+Strength*17*MouseX,158-Strength*13*MouseY);
    double Fov=FMath::RadiansToDegrees(2*FMath::Atan(FMath::Tan(.5*FMath::DegreesToRadians(58.))*FMath::Max(1.,AR/1.82)));
    V Sun=(ClockAt-Where).GetSafeNormal();
    Grade(S,V(80,34,193),.151f,T,Sun,.97f);
    G.SetCam(S.Studio+Where,(Look-Where).Rotation(),Fov);
    G.PC->PlayerCameraManager->UpdateCamera(0);
}
}
void JacketView(AShiftDirector& G,float Dt)
{
    if(!G.Set)return;
    if(G.Page==EPage::Main||G.Set->SceneKey==Jacket::Number)
        Jacket::TickCover(G,Dt);
}
void LeaveJacket(AShiftDirector& G)
{
    if(!G.Set||G.Set->SceneKey!=Jacket::Number)return;
    G.GetWorld()->bIsCameraMoveableWhenPaused=G.Set->Times.FindRef("CoverAA")>.5f;
    G.Set->FoldSet();
    if(G.SavedCamera)G.PC->SetViewTarget(G.SavedCamera);
    else G.ReturnView();
}
}
