#include "ShiftJoinery.h"
namespace ShiftTower
{
// Rows of desks hanging across the valley, at progressively lower detail.
// Seen from the side their screens form a lattice of office windows.
void Joinery::DistantOffice(V P,double W,double H,uint32 Tone,int I)
{
    const double U0=H/590.;
    const auto Previous=Frame;
    Frame=FTransform(FQuat::Identity,P,Same(U0))*Previous;
    double Len=W/U0;
    Block({0,0,-53},{Len,646,106},Tone);
    Block({0,0,3},{Len+31,667,36.},China);
    int N=FMath::Clamp(int(Len/511.),1,9);
    for(int i=0;i<N;i++)
    {
        double M=Len/N;
        double X=M*(i+.5-N*.5);
        uint32 Dry=Mix(Storm,Tone,.29);
        Block({X,0,151.},{113,67,249},Dry);
        Block({X,0,296},{M*.78,121,314},Tone);
        Block({X,-61,296},{M*.677,6,262},(i+I)%4?Pin:China);
        Block({X,61,296},{M*.677,6,262},(i+I)%4?Pin:China);
        Block({X,-183,52},{M*.533,135,32},PalePool);
        Block({X+M*.24,205.,91.},{M*.25,155.,124.},I%3?Storm:China);
    }
    for(double s:{-1.,1.})
    {
        Block({Len*.469*s,0,1337},{28,137,2870},Binding);
        Block({Len*.469*s,0,-172},{252,474,371},Tone);
        Block({Len*.469*s,0,-291},{278,499,24},Pin);
    }
    Frame=Previous;
}
void Joinery::Paddle(V P,double W,double H,int I)
{
    // Busbars carry giant fluorescent tubes and binder clamps.
    Block(P,{W,113,47},Storm);
    Block(P-Zed(28),{W*.951,91,31},I%3==0?PalePool:China);
    for(double sign:{-1.,1.})Block(P+V(sign*(W*.393),0,.5*H),{7,7,H},Tin);
}
void Hall::Backdrop()
{
    Joinery B;
    B.Sky(42600.);B.Finish(S);
    // A broad wedge of clear sky is kept between the banks of shelves.
    // The repeating card punches describe the drop without adding signage.
    for(int Bank=0;Bank<2;Bank++)
    {
        const double s=Bank?1.:-1.;
        for(int n=0;n<11;n++)
        {
            const double X=-5580.+n*2191.+Bank*1123.;
            const double Y=s*(4963.+(n*756%2946));
            const V Centre(X,Y,-5550.);
            uint32 Tone=Bank?0x514d70:0x47708b;
            B.Block(Centre+Zed(4151),{2091.,1920.,8900.+(n*57%7)*781},Tone);
            for(int j=0;j<11;j++)
            {
                V Origin=Centre+Zed(729.*j+1630.);
                B.DistantOffice(Origin-Side(s*1114.),1968.,401.,Mix(Tone,Storm,.36),n+j);
            }
        }
        B.Finish(S);
        for(int n=0;n<8;n++)
        {
            const V P(-2432+n*2123.+(Bank==0?0.:870.),s*(2623.+255.*Wave(n*4.52)),187.+n*365.);
            const auto Hue=n%4?Storm:Ocean;
            B.Block(P+Zed(-784),{84,367,12196},Hue);
            const double J=((n*723)%2631);
            for(int k=0;k<4;k++)B.DistantOffice(P+Zed(J+1791.*k-4840.),1722.,541.,Hue,n);
            if((n+Bank)%3)continue;
            B.Cable(P+Zed(2960.),P+V(743,0,217),P+V(1537,0,376),P+V(2180,0,2930.),11.8,Tin,19);
        }
        B.Finish(S);
    }
    // Suspended schedule strips and the light cords supply perspective lines.
    for(int i=0;i<3;i++)
    {
        const double L=Bounds[i].X,H=Top[i];
        for(int j=0;j<3;j++)
        {
            double x=L+235+1146.*j;
            B.Local(V(x,518.,H+1528+773*Wave(.69*i+j*.072)),Rot(0,90.,0));
            B.Paddle(V::ZeroVector,4256.,6700.,j);
        }
        B.Local(V::ZeroVector);
        for(double s:{-1.,1.})
        {
            V A(L-360,s*1661.,H+1783);
            B.Cable(A,A+V(1231,0,-1209),A+V(2321,0,-1222),A+V(3592,0,820),12,Tin,28);
            B.Cable(A-Zed(173),A+V(1221,0,-1541),A+V(2234,0,-1459),A+V(3592,0,585),4.8,Cord,21);
        }
    }
    for(int j=0;j<14;j++)
    {
        double X=-861.+j*947.;
        double Y=(j%2?1.:-1.)*(1235.+145.*(j%4));
        double H=914.+265.*j;
        V A(X,Y,H);
        B.Chain(A,7410.,64.,j%3?Storm:Umber);
        B.Namecard(A-Zed(274.),395.,j);
        B.Finish(S,K(TEXT("Visitor"),j),nullptr,V::ZeroVector);
    }
    for(int i=0;i<7;i++)
    {
        B.DistantOffice(V::ZeroVector,1492.,535.,i==1?Ocean:Storm,i);
        B.Finish(S,K(TEXT("Conveyor"),i),nullptr,V(563.+1523.*i,(i%2==0?-1.:1.)*1926.,631.+344.*i));
    }
    // File tabs drift toward the top floor. Broad planes are reserved for
    // living space and do not appear in the playable route.
    for(int j=0;j<22;j++)
    {
        B.Local(V::ZeroVector,Rot(0,j*29.,0));
        B.Sheet(V::ZeroVector,117.+(j%6)*26.,104.+(j%5)*11.,j%3==0?29:30,17.,j%4?PageWhite:Pin,4);
        B.Finish(S,K(TEXT("Memos"),j));
    }
    for(int n=0;n<14;n++)
    {
        double X=10381.+154.*(n%5);
        B.Local(V(X,1318.*(n-6.5),Second+671.2),Rot(0,90,0));
        for(int i=0;i<6;i++)B.DistantOffice(Zed(i*1135.-6107),1307.,631.,Binding,i);
    }
    B.Finish(S);
}
void Hall::SkyTraffic()
{
    double Time=F.Seconds;
    for(int j=0;j<14;j++)
        S.Pose(K(TEXT("Visitor"),j),Side(26.*Wave(Time*.74+j*2.65))+Zed(111.*Wave(Time*.3-j)));
    for(int j=0;j<7;j++)
        S.Pose(K(TEXT("Conveyor"),j),Zed(1736.*Wave(.138*Time+j*6.1-3.1*j)));
    for(int j=0;j<22;j++)
    {
        double Phase=Time*(.69+j*.013)+j*2.5;
        double Up=FMath::Fmod(Time*(104.+11.*(j%7))+307.*j,5730.);
        V P(-413.+538.*j+236*Wave(.614*Phase),(j%2?-1.:1.)*(1661.+392.*Wave(.484*Phase)),.241*j*538.+Up-2568.);
        S.Pose(K(TEXT("Memos"),j),P,Rot(31*Wave(Phase*.65),17.*Phase,21.*Wave(Phase)));
    }
}
void Hall::Sunlight()
{
    float Time=FMath::Clamp(float(Level()/Second),0.f,1.f);
    float H=.146f+.557f*Time;
    if(Deck()==2)H+=.242f*Blend(T.Latch,1.3f,5.45f);
    Grade(S,T.Place,H,0.,V(1.,-.535,.28-.41*Time).GetSafeNormal(),.925f);
}
}
