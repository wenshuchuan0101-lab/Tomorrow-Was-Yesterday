#include "ShiftHarbor.h"
#include "ShiftStationery.h"

namespace OfficePress {void SheetFinish(AShiftScenery&,bool);}

namespace Breakwater
{
using namespace OfficePress;
namespace
{
constexpr uint32 MidnightInk=0x29335b, Coast=0x40668e, Garnet=0x752d51, Biscuit=0xffe4ad, Foam=0xc7f3e9;
constexpr uint32 InkPot=0x233355,Cobalt=0x1a62ba,Teal=0x05868e;
constexpr int SlipCount=17,HighClouds=9;
constexpr double Datum=-1675.;
struct Harbor : Batch
{
    FRandomStream Dice;
    Harbor():Dice(417){}
    float Range(float A,float B){return Dice.FRandRange(A,B);}
    void Glass(V Mid,V Span,uint32 Color,float Bright=1.)
    {
        Family=11;
        Block(Mid,Span,Color,0,0,Bright);
        Family=0;
    }
    void Wind(V From,V To,float R,uint32 Tone)
    {
        V Across=(To-From).GetSafeNormal();
        V Q=V::CrossProduct(Across,V::UpVector)*R;
        for(int i=0;i<6;i++)
        {
            auto P=[&](int j){float a=j/6.f;return FMath::Lerp(From,To,a)+Q*Wave(a*UE_PI)+AtZ(Wave(a*UE_PI*2)*R*.61);};
            Tube(P(i),P(i+1),R*.071,R*.071,Tone,4,5,false);
        }
    }
    // Viewed first at arm's length, then as the middle drawer in the entire
    // facade. Each cubicle has the shape, loop handle and index of a card tray.
    void Window(int K0,int L,double X,double Y,double Z)
    {
        Local(V(X,Y,Z));
        bool Center=!K0&&!L;
        int File=(K0+8+17*(L+9))%12;
        uint32 Dye=Cover(File);
        uint32 Walls[]={0x283058,0x6b476a,0x424a78,0x704965,0x262e56};
        bool Light=Center||Dice.FRand()>.62f;
        uint32 Pane=Center?Biscuit:Light?0xf49054:Walls[Dice.RandRange(0,4)];
        if(Light) {Family=2;Block({-124,0,0},{8,152,126},Pane,0,0,Center?1.34f:.82f);Family=0;}
        else Glass({-124,0,0},{8,152,126},Pane);
        for(int I:{-1,1})
        {
            Block({-69.,I*78.,0},{121.,6,127},MidnightInk);
            Block({-19,I*75.,0},{15.,4.,126},0xb07371);
            Block({-58.,0,I*64.},{135.,160.,5},I>0?InkPot:0xd58369);
        }
        Block({-16.,0,-80.},{34,161,27},Light?0xa94d4b:0x4b4a76);
        Block({2.2,0,-74.},{3.1,44,13},InkPot);
        Block({4.3,0,-74.},{1.4,38,8},Light?Biscuit:0xd49870);
        for(int W:{-1,1})Line({2.,W*15.,-86.},{9.,W*15.,-86.},1.63,Gold,4);
        Line({9.,-15.,-86.},{9.,15.,-86.},1.63,Gold,4);
        if(FMath::Abs(K0)>3||FMath::Abs(L)>2)
        {
            if(!Light)Glass({-21.,0,0},{6,142,123},Pane);
            else
            {
                Block({-57,0,-26},{8,148,4},Garnet);
                Block({-56,12,-11},{5,61,31},MidnightInk);
            }
            Local({});return;
        }
        if(!Center)
        {
            Block({-86,0,48},{5,59,5},Light?Milk:0x435b84);
            const int Count=Dice.RandRange(1,7);
            for(int i=0;i<Count;i++)Block({-32,0,54.-i*7.},{6,146,4.5},Light?0xe57d54:0x435b84);
            Line({-32,61,57},{-32,61,-2},.81,Marine);
            Tube({-32,61,-1},{-32,61,-5},1.,2.,Dye);
        }
        Block({-49,0,-38},{43,145,7},Center?0xf0974b:MidnightInk);
        if(!Center)
        {
            for(int a=-1;a<=1;a+=2)
            {
                double Desk=a*35.;
                if(K0*a%2==0||L==1)
                {
                    Block({-67,Desk,-26},{9,5,19},Marine);
                    Block({-66,Desk,-12},{6,37,24},Marine);
                    Glass({-62,Desk,-12},{2,34,20},Light?0xc88d75:0x224471);
                    Block({-33.,Desk,-33},{10,34,3},0xe4bac1);
                }
                else
                {
                    const int Depth=Dice.RandRange(3,7);
                    for(int j=0;j<Depth;j++)
                    {
                        Block({-43,Desk+j%2*1.5,-32.5+4*j},{24,39,3},j%3==1?Dye:0xe8ad81);
                        Block({-31.4,Desk+j%2*1.5,-32.+4*j},{2,37,2.2},0xffefce);
                    }
                }
            }
            if(Dice.FRand()>.45f)Glass({-21,0,-.5},{1.7,142,118},Pane,.84f);
            else Block({-16,8,0},{7,5,121},MidnightInk);
        }
        else
        {
            // The desk is now unoccupied. A file clip and two cups remain.
            for(int a:{-1,1})
            {
                V Seat(-57,a*41.,-30);
                Tube(Seat,Seat+AtZ(14.),7.,8.,a<0?Teal:0xef6a35);
                Loop(Seat+AtZ(14.),7.35,1.,Milk,20);
                Block({-41.,a*44.,-32.},{31,32.,4},Milk);
                Block({-56.,a*41.,11.},{8,39.,18.},0xb88459);
                Block({-51.,a*41.,10.},{3,32.,12.},0xffd888);
            }
            Block({-57.,5.,-32.},{23,30.,5},Garnet);
        }
        Local({});
    }
    void Home(int Band)
    {
        if(Band==0)Block({-816,0,-606},{1336,2762,3749},0x202548);
        for(int L=-9+Band*3;L<-6+Band*3;L++)
        {
            const double Z=191.*L+174;
            for(int k=-8;k<=8;k++)Window(k,L,-66.,k*162.,Z);
            Block({-101,0,Z+77.},{177,2784,16},0x84445c);
            Block({-9,0,Z+69.},{11,2769,4},0xfe9160);
            Block({-15,0,Z+92.},{16,2770,18},InkPot);
        }
        if(Band<4)return;
        for(int i:{-1,1})
        {
            Block({-762,1386.*i,-327},{1452,61,3713},0x283952);
            Block({-23,1386.*i,-308},{33,38,3691},0xae5763);
            for(int j=-12;j<=8;j++)
                Glass({-756,i*1422.,j*175.},{1350,4,118},j%2==0?MidnightInk:0x614566);
        }
        Block({-733.,0,1272},{1512,2916,63},0x542f51);
        for(int k=0;k<6;k++)
        {
            int i=k%2?1:-1;
            Block({-587.+k*12,i*(1100.-k*45),1366},{301,171,174},MidnightInk);
            Line({-579.+k*12,i*(1100.-k*45),1420},{-579.+k*12,i*(1100.-k*45),1883.-k*38},8,Biscuit);
        }
        Local({});
    }

    // A skyline assembled from three families of office tools. The straight
    // side of each binder takes the light, and the spine is in perspective.
    void Tower(V P,int Row,int Index,int Kind)
    {
        const double H=P.Z-Datum+74;
        double X=Range(501,732),Y=Range(418,773);
        bool Near=Row==0;
        uint32 Tiles[]={0x285279,0x564775,0x21768d,0x80466a,0x28406e};
        uint32 Base=Tiles[(Index+Row*3)%5],Dye=Cover(Index+2*Row);
        double Yaw=Range(-6,6)+(P.Y<0?90:-90);
        Local(P,Rot(0,Yaw,0));
        if(Kind==0)
        {
            int High=FMath::Clamp(FMath::RoundToInt(H/210.),4,14);
            float Height=H/High;
            for(int j=0;j<High;j++)
            {
                double Offset=Range(-58,58);
                uint32 Tone=j%3==2?Dye:Base;
                Local(P+V(Offset,0,-Height*j),Rot(0,Yaw+Range(-12,12),0));
                double Scale=Range(.945f,1.076f);
                V D(X*Scale,Y*Scale,Height);
                Block({0,0,-Height*.50},V(.96*D.X,.94*D.Y,Height*.84),j%3==2?0xffc89a:0x8e92ac,0,30,.77f);
                Block({0,0,-Height*.064},V(D.X,D.Y,Height*.122),Tone,1+(j+Index)%12);
                Block({0,0,-Height*.947},V(D.X,D.Y,Height*.101),Tone);
                Block({-D.X*.484,0,-Height*.5},{D.X*.072,D.Y,Height*.95},Tone,0,13+(j+Index)%12);
                if(Near&&j<4)
                {
                    V A1(D.X*.49,D.Y*.23,-Height*.66);
                    Block(A1+V(12,0,0),V(72,102,12),Cover(j+4));
                    if(j==1)Pen({-9.,-D.Y*.833,51.},{43.,D.Y*.89,51.},35,Dye,0);
                }
            }
        }
        else
        {
            Block({0,0,-H*.506},{X,Y,H*1.01},Base);
            int High=FMath::Clamp(FMath::RoundToInt(H/153.),5,20);
            double W=H/High;
            for(int n=0;n<High;n++)
            {
                V P0(0.,0.,-W*(n+.49));
                if(Kind==1)
                {
                    Block(P0+V(X*.506,0,0),{23,Y*.96,W*.91},Base);
                    Block(P0+V(X*.52,0,0),{26,156,41},InkPot);
                    Block(P0+V(X*.55,0,0),{21,129,18},n%5==1?Milk:0xf77848);
                    Block(P0+V(X*.54,-Y*.37,0),{26,63,71},n%2==0?Dye:MidnightInk);
                    Glass(P0,{X*1.006,Y*1.007,W*.74},0x313764);
                }
                else
                {
                    if(n%4==0||n==1)Glass(P0,{X*1.04,Y*1.03,W*.67},0x39436b);
                    else
                    {
                        Family=2;
                        Block(P0,{X*1.041,Y*1.033,W*.65},n%3?0xf88248:0xfbdb7b,0,0,(n%3)?.68:1.);
                        Family=0;
                    }
                }
            }
            // All visible faces have reveals. This matters when the camera
            // arcs through the canyon and looks back at the building's side.
            for(int FaceNo=0;FaceNo<4;FaceNo++)
            {
                bool EndWall=(FaceNo&1)==0;
                if(FaceNo==0&&Kind==1)continue;
                double Across=EndWall?Y:X,Depth=EndWall?X:Y;
                Local(P,Rot(0,Yaw+FaceNo*90.,0));
                int Grid=Kind==1?5:3;
                for(int j=0;j<Grid;j++)
                {
                    double Port=Across*((j+.5)/Grid-.5);
                    Block({Depth*.536,Port,-H*.5},{14,6,H},MidnightInk);
                    if(Kind==1)
                    {
                        for(int n0=0;n0<High;n0++)
                        {
                            V W0(Depth*.534,Port,-W*(n0+.5));
                            bool On=Dice.FRand()<.31f;
                            if(On)
                            {
                                Family=2;Block(W0,{11,Across*.149,W*.55},n0%4==3?0xffbf79:0xe27762,0,0,.81f);
                                Family=0;
                            }
                            else Glass(W0,{11,Across*.149,W*.55},0x293758);
                            if(Near)
                            {
                                Block(W0+V(12,0,-.31*W),{21,Across*.175,11},0x70546a);
                                Block(W0+V(4,0,.13*W),{9,Across*.143,7},On?0xd57b56:0x344977);
                            }
                        }
                    }
                }
                if(Kind==1)
                {
                    for(int k:{-1,1})Line({Depth*.52,Across*.481*k,0},{Depth*.52,Across*.481*k,-H},13,0xb26454);
                    if(Near&&FaceNo==1)
                    {
                        Block({Depth*.577,0,-.182*H},{34,Across*.389,H*.334},Dye);
                        Face({Depth*.613,Across*.175,-H*.04},{Depth*.613,-Across*.175,-H*.04},
                             {Depth*.613,-Across*.175,-H*.322},{Depth*.613,Across*.175,-H*.322},Dye,5+Index%5);
                    }
                }
                for(int n0=0;n0<High;n0+=2)Block({Depth*.536,0,-n0*W},{23,Across*1.043,16},Dye);
            }
            Local(P,Rot(0,Yaw,0));
            if(Kind==2)
            {
                Block({0,0,16},{X*1.132,Y*1.128,61},Dye);
                const int Slices=Near?8:5;
                for(int j=0;j<=Slices;j++)
                {
                    double A=j/double(Slices)-.5;
                    Block({0,Y*1.034*A,-H*.5},{X*1.072,23,H},Base);
                    Block({X*1.052*A,0,-H*.5},{21,Y*1.043,H},Base);
                }
                Block({-142,62,86},{179,139,213},Base);
                Line({-133,74,163},{-133,74,401},7.3,Biscuit);
                Line({-211,106,163},{-211,106,297},5.3,Gold);
            }
            if(Kind==1&&Near)
            {
                Block({0,0,7},{X*1.04,Y*1.04,31},Dye);
                Clip({-6,3,14},186.,Range(0,1)>.5?Rose:Gold);
                Local(P+V(X*.19,0,4),Rot(0,Yaw-19,0));
                Clip({-3,1,14},152.,0xffdda1);
            }
        }
        Local({});
    }
    void Isle(V Base,double W,double H,bool Beacon)
    {
        // Islands are folded out of the same paper. Wind tugs on the lighthouse
        // pennant. The position of the pier echoes the sisters' hand-drawn map.
        Local(Base,Rot(0,Range(-22,23),0));
        int Sides=25;
        auto Mark=[&](int i,int v0)
        {
            float A=UE_TWO_PI*i/Sides;
            double Scale[]={1.,.87,.71,.56,.27,.06};
            double Crest[]={-.15,.24,.43,.69,.82,.92};
            float Lobe=Wave(A*4)+.52*Wave(A*8.4);
            double R=Scale[v0]*(1.+.071*Lobe)*W;
            return V(R*FMath::Cos(A)-H*.35*v0*.25,R*.63*Wave(A),H*Crest[v0]*((1.+.142*Wave(A*3+.3)+.083*Lobe)));
        };
        uint32 CoastLine[]={0xfabd7f,0x6b91ad,0x256780,0x329699,0x68aca4};
        for(int i=0;i<Sides;i++)
        {
            for(int j=0;j<5;j++)
                Face(Mark(i,j),Mark(i+1,j),Mark(i+1,j+1),Mark(i,j+1),CoastLine[j],0,.83f,j>0?12:5);
            Triangle(Mark(i,5),Mark(i+1,5),V(-.35*H,0,H*.99),Foam);
        }
        // Thin curls of sea foam along the shore, with a second broken wake.
        for(int i=0;i<Sides;i++)
        {
            auto Ring=[&](int j,double Ratio){V Q=Mark(j,0)*Ratio; Q.Z=33.+3.27*Wave(j*4.51f);return Q;};
            Face(Ring(i,1.034),Ring(i+1,1.034),Ring(i+1,.973),Ring(i,.973),Foam,0,1.1f,2);
            if(i%4>0)Face(Ring(i,1.132),Ring(i+1,1.132),Ring(i+1,1.111),Ring(i,1.111),Foam,0,1.2f,2);
        }
        // The island silhouette has a narrow beach, a wooded saddle and an
        // inhabited side. Alternating colour layers hold up in the long shot.
        constexpr uint32 LeafColors[]={0x006963,0x308262,0x6b9c52,0x085c68,0xb1a943};
        for(int i=0;i<37;i++)
        {
            double A=i*2.3999632;
            double Rad=(.26+.27*Wave(i*1.397f))*W;
            double Y=Rad*Wave(A)*.77;
            V Hollow(Rad*FMath::Cos(A)-H*.11,Y,H*(.8-.34*FMath::Abs(Rad)/W));
            if(Beacon&&FMath::Abs(Hollow.Y)<237&&Hollow.X>-H*.6)continue;
            double R0=H*Range(.14f,.38f);
            V Crown=Hollow+AtZ(H*Range(.074f,.18f));
            uint32 Paint=LeafColors[Dice.RandRange(0,4)];
            Ellipse(Crown,{R0*1.32,R0*1.39,R0*1.37},Paint,0,7,5);
            if(i%3==0)Tube(Crown-AtZ(H*.19),Crown+AtZ(.91*R0),R0*.43,R0*.03,Teal,0,8);
        }
        for(int j=0;j<19;j++)
        {
            double A=Range(-2.97f,3.f);
            double R0=H*Range(.11f,.27f);
            V Boulder(FMath::Cos(A)*W*1.08,W*.718*Wave(A),R0*.165);
            Ellipse(Boulder,{R0*1.82,R0*1.34,R0},j%2?Coast:MidnightInk,12,9,5);
        }
        if(Beacon)
        {
            // The pier and the two white benches finally exist outside the
            // missing person's timetable. Planks lead diagonally to the lamp.
            for(int j=0;j<12;j++)
            {
                V Plank(-.008*W-j*33.,-W*.48-j*68.,72.+(j<5?(5-j)*38.:0));
                Block(Plank,{163,74,19},j%2?0xbc7851:0xe59559);
                if(j%3==2)
                {
                    for(int a:{-1,1})
                    {
                        V Post=Plank+V(a*77,0,0);
                        Line(Post-AtZ(164.),Post+AtZ(61.),16,MidnightInk);
                        Tube(Post+AtZ(61.),Post+AtZ(93.),15.,15.,0xfecd71,2,8);
                    }
                }
                if(j==9||j==11)Block(Plank+V(16,-15,26),{69,21,34},Milk);
            }
        }
        if(Beacon)
        {
            V S(-H*.389,0,H*.8);
            for(int j=0;j<5;j++)
                Tube(S+AtZ(j*98),S+AtZ(j*98+98),111-8*j,103-8*j,j%2?Ruby:Biscuit,0,18);
            Tube(S+AtZ(490),S+AtZ(511),99,99,MidnightInk,0,18);
            Tube(S+AtZ(511),S+AtZ(603),61,59,0xffd074,3,18);
            for(int i=0;i<6;i++)
            {
                V F=S+About(i*1.0472,58,511);
                Line(F,F+AtZ(92),6,MidnightInk);
            }
            Tube(S+AtZ(603),S+AtZ(671),99,21,Ruby,0,18);
            Line(S+AtZ(633),S+AtZ(747),6,MidnightInk);
            Triangle(S+AtZ(732),S+V(-14,147,705),S+AtZ(686),Ruby);
            for(int i=-1;i<=1;i++)
            {
                double Y0=i*227.;
                Block(S+V(161,Y0,3),{189,202,212},Biscuit);
                Block(S+V(161,Y0,115),{229,226,46},Ruby);
                Block(S+V(68,Y0,42),{14,56,87},MidnightInk);
            }
        }
        Local({});
    }
    // Sculpted masses in front of the painted cloud sea. The upper edge
    // catches direct sunlight while the lower lip stays lilac.
    void Cumulus(int J)
    {
        float R=Range(612,1593);
        int Sides=16;
        Local({},Rot(0,Range(-21,21),0));
        for(int i=-3;i<=3;i++)
        {
            float Q=1.-.168*FMath::Abs(i);
            float Rad=Q*Range(.66f,1.32f)*R;
            uint32 Colors[]={0xffd491,0xffbd8e,0xffe4b8,0xffaa7d};
            V P(i%2?.47*R:-.23*R,R*.77*i,Rad*.234);
            Ellipse(P,{1.93*Rad,2.16*Rad,Rad},Colors[(i+3+J)%4],10,Sides,9);
            Ellipse(P+V(-.61*R,.24*R,-.212*Rad),{1.81*Rad,1.46*Rad,Rad*.644},0xffc99c,10,14,7);
        }
        Ellipse({0,0,-.172*R},{1.42*R,6.13*R,.191*R},0xed98a1,10,20,5);
        Local({});
    }
    void Invoices(int I)
    {
        // The last seventeen obsolete copies take flight in the birds' wake.
        double C=I%2?-1.:1.;
        uint32 CoverInk=(I%4==1)?0xffba48:C>0?0xffe9ce:0xfffeec;
        Family=5;
        for(int j=0;j<6;j++)
        {
            auto Curl=[&](int k,int s)
            {
                double t=k/6.;
                return V(53*(t-.5),17.*s,6.*Wave(5.32*t+.25)+2.*s*Wave(t*3.11));
            };
            Face(Curl(j,1),Curl(j,-1),Curl(j+1,-1),Curl(j+1,1),CoverInk,25+I%4,1,5,{0,j/6.},{1,(j+1)/6.});
        }
    }
};
}

void Raise(AShiftScenery& S)
{
    UMaterialInterface* Sun=LoadObject<UMaterialInterface>(nullptr,TEXT("/Game/NightShift/Press/M_Daybreak.M_Daybreak"));
    if(!ensure(Sun))return;
#if WITH_EDITOR
    if(Sun->IsCompiling())Sun->EnsureIsComplete();
#endif
    S.InkPass=UMaterialInstanceDynamic::Create(Sun,S.EchoRoot);
    S.InkPass->SetVectorParameterValue("Stand",FLinearColor(S.Studio.X,S.Studio.Y,S.Studio.Z));
    Harbor H;
    H.Face({0,-1256,1733},{0,1256,1733},{0,1256,-1133},{0,-1256,-1133},Pure,0,1,8);
    H.Finish(S,"DawnAtSill",nullptr,V(-1470,215,0)-S.Studio);
    auto* Morning=UMaterialInstanceDynamic::Create(Sun,S.EchoRoot);
    Morning->SetScalarParameterValue("Room",19.14f);
    if(auto* Fresco=Cast<UProceduralMeshComponent>(S.Parts.FindRef("DawnAtSill")))Fresco->SetMaterial(0,Morning);
    H.Sky(64000.);
    H.Finish(S,"AfterSky");
    // One broad ocean, right under the city. The ripples stay registered in
    // world space. The five physical banks separate it into the harbour mouth.
    H.Face({-61800,-61600,Datum},{61400,-61600,Datum},{61400,61300,Datum},{-61800,61300,Datum},Pure,0,1,9);
    H.Finish(S,"UnbrokenSea");
    // Only the view behind the actual window is on camera at this point.
    // Keep the same pseudo-random stream and the same authored placements as
    // the single-pass city, and finish the skyline while the paper unfolds.
    S.HarborStrip=0;
    S.HarborPattern=H.Dice;
}
void BringUpCity(AShiftScenery& S,bool VisibleNow)
{
    if(S.HarborStrip<0||!S.EchoRoot||!S.InkPass)return;
    auto* Previous=S.Scope.Get();
    S.ChangeRoot(S.EchoRoot);
    Harbor H;
    H.Dice=S.HarborPattern;
    do
    {
        int Slice=S.HarborStrip++;
        if(Slice<5)
        {
            H.Home(Slice);
            H.Finish(S,K(TEXT("TheFilingCabinet"),Slice));
        }
        else if(Slice<11)
        {
            int i=Slice<8?-1:1;
            int j=(Slice-5)%3;
            for(int k=0;k<11;k++)
            {
                double X=-8302.+1094.*k+H.Range(-92,92)+301*j;
                double Y=i*(1870.+j*1468.+H.Range(-261,327)+891.*Blend(X,1200,4114));
                double Z=H.Range(-580,711)+j*137-647.*Blend(X,900,3988);
                H.Tower({X,Y,Z},j,k,i==1?(k+j)%3:(j*2+k+1)%3);
            }
            H.Finish(S,K(TEXT("BorrowedTime"),3+i*(1+j)));
        }
        else if(Slice<14)
        {
            int Row=Slice-11;
            for(int k=Row*12;k<FMath::Min(34,(Row+1)*12);k++)
            {
                V Place(-9000.-(k%2)*3010+H.Range(-678,367),892.*(k-17),H.Range(-610,2260));
                H.Tower(Place,2,k,2);
            }
            H.Finish(S,K(TEXT("TheLastDistrict"),Row));
        }
        else if(Slice==14)
        {
            H.Isle({7970,-3810,Datum},1594,520,false);
            H.Isle({6040,4180,Datum},1988,1143,false);
            H.Isle({13100,-1779,Datum},1449,769,true);
            H.Isle({18360,4796,Datum},2048,647,false);
            H.Isle({22350,-7740,Datum},3481,1305,false);
            for(int i=0;i<8;i++)
            {
                int Sign=i%2?1:-1;
                H.Isle({7732.+2183*(i/2),Sign*H.Range(8106,12383),Datum},H.Range(1804,2817),H.Range(812,1419),false);
            }
            H.Finish(S,"EastPierReturned");
        }
        else if(Slice==15)
        {
            for(int j=0;j<HighClouds;j++)
            {
                float A=UE_TWO_PI*j/HighClouds+.394f;
                float Dist=H.Range(11927,18824);
                V Position=About(A,Dist,H.Range(435,2839))+V(4200,0,662);
                if(j==0)Position=V(18630,9353,1757);
                if(j==HighClouds-1)Position=V(16574,-5846,2417);
                H.Cumulus(j);
                H.Finish(S,K(TEXT("Orchard"),j),nullptr,Position,Rot(0,A*57.29578,0));
            }
        }
        else
        {
            for(int i=0;i<SlipCount;i++)
            {
                H.Invoices(i);
                H.Finish(S,K(TEXT("LastForm"),i));
            }
            for(int i=0;i<151;i++)
            {
                const double X=H.Range(11200,24328);
                double Y=H.Range(-2875,3023);
                Y=.091*X+(Y*FMath::Abs(Y))/4683;
                const double W=H.Range(34,390);
                H.Family=13;
                H.Ellipse({X,Y,Datum+H.Range(7,17)},{18.,W,9.},i%4==0?0xffefc2:0xffb047,13,7,3);
            }
            H.Finish(S,"SunDust");
            OfficePress::Grade(S,V::ZeroVector,0,0,{1,.090,.117});
            S.HarborStrip=-1;
        }
    }
    while(VisibleNow&&S.HarborStrip>=0);
    S.HarborPattern=H.Dice;
    S.ChangeRoot(Previous);
}
void Breathe(AShiftScenery& S,float U)
{
    if(!S.InkPass)return;
    if(!S.Times.Contains("AtMouth"))
    {
        S.Times.Add("AtMouth",1.f);
        S.Hide("DawnAtSill",true);OfficePress::SheetFinish(S,true);
    }
    S.InkPass->SetScalarParameterValue("Tide",U);
    // The painted window glass is slightly below the true outside horizon.
    // Hold the sun on the same pixel before letting the lens rise above it.
    const float RiseOut=Blend(U,0,1.92f);
    S.InkPass->SetVectorParameterValue("Sunward",FLinearColor(1.f,
        FMath::Lerp(.043f,.09f,RiseOut),FMath::Lerp(.113f,.064f,RiseOut)+.048f*Blend(U,0,29)));
    for(int i=0;i<HighClouds;i++)
    {
        // Clouds roll above the islands as the near painted clouds recede.
        float Form=Blend(U,.03f,2.47f);
        S.Pose(K(TEXT("Orchard"),i),V(-4.1*U,U*(i%2?13:24),8*Wave(U*.31+i*.74f)-370.f*(1-Form)),
               Rot::ZeroRotator,Same(.003+.997*Form));
    }
    // One wave of papers out of the windows. It slows, catches up with the
    // siblings in profile, then drops behind when they reach the water.
    for(int i=0;i<SlipCount;i++)
    {
        float Sign=i%2?1.f:-1.f;
        float Age=U-i*.16f;
        float Along=FMath::Max(0.f,Age);
        float Spin=Age*(1.47f+.38f*Wave(i*.27f))+i*.69f;
        float Lift=Blend(Age,0.f,2.63f);
        float Height=184.f+(i%3-1)*93.f;
        float Offset=Sign*FMath::Lerp(54.f+(i%6)*155.f,316.f+117.f*Wave(i*.886f+Age*.68f),Lift);
        V Fly(-31+Along*(224.+i*7.51)+57*Wave(Spin)*Lift,Offset,
            Height+Lift*(92+38*Age+118*Wave(Spin*.31f)+46*Wave(Spin))+(i%5-2)*Age*6.2);
        Rot Tilt(37*Wave(Spin),Spin*49+i*54.,38*Wave(Spin*.77f));
        S.Pose(K(TEXT("LastForm"),i),Fly,Tilt,Same(.001+InOut(Age,0,.79f,9.9f,15.7f)*(.82+.35*Wave(i*5.2f))));
    }
}
}
