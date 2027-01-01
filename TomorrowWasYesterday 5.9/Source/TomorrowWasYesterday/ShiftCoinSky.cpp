#include "ShiftCoinCraft.h"
namespace Notebook::Late
{
namespace
{
constexpr uint32 Violet=0x6f75a4, BlueMist=0x829ac8, Lilac=0xc9c1df, Parchment=0xffdfbd;
// Long jambs frame the close silhouettes and the curved paper viaducts.
// No centre mullion through the farthest destination.
void GrandWindow(Craft& a,double r,double spring,int Bars,bool Centre)
{
    const double low=-2430.;
    auto Edge=[&](double Y,double X,double z,double w,double half,uint32 tone,float gain)
    {
        a.Block(V(X,Y,(low+z)/2),V(2.*w,2.*half,z-low),tone,0,0,gain);
    };
    auto Arch=[&](double X,double R,double deep,double thick,uint32 hue,int segments)
    {
        for(int i=0;i<segments;++i)
        {
            auto P=[&](double t,double size,double xx)
            {
                double theta=t*UE_PI/segments;
                return V(X+xx,size*FMath::Cos(theta),spring+size*FMath::Sin(theta));
            };
            a.Face(P(i,R,-deep),P(i+1,R,-deep),P(i+1,R+thick,-deep),P(i,R+thick,-deep),hue);
            a.Face(P(i,R,deep),P(i+1,R,deep),P(i+1,R,-deep),P(i,R,-deep),hue,0,.82f);
            a.Face(P(i,R+thick,-deep),P(i+1,R+thick,-deep),P(i+1,R+thick,deep),P(i,R+thick,deep),hue,0,1.11f);
        }
    };
    double R=r-100.;
    for(double s:{-1.,1.})
    {
        Edge(s*(r-31.),0,spring+70.,113,70,0x374666,.89f);
        Edge(s*R,-18,spring+57.,143,21,0x94a1ba,1.f);
        Edge(s*(R+5.),-158.,spring+60.,17,13,0xd8af82,1.f);
        for(int j=0;j<4;j++)a.Block({-30,s*(r-39),spring-139.+46.*j},{324.,207.+j*9.,27.},j==2?0xd1ad7a:0x4b567e);
    }
    Arch(0,R,126,131,0x344466,42);Arch(-124.,R,28,22,0xb89e81,42);
    Arch(7.,R-240,28.,29,0x6e7da6,39);
    for(int i=1;i<Bars;++i)
    {
        double r0=UE_PI*i/Bars;
        a.Line(V(7,(R-233.)*FMath::Cos(r0),spring+(R-232.)*FMath::Sin(r0)),
               V(7,R*FMath::Cos(r0),spring+R*FMath::Sin(r0)),13.,0x46557e,Skyline);
        if(!Centre)
        {
            double Y=-R+2*R*i/Bars;
            double Z=spring+FMath::Sqrt(R*R-Y*Y);
            Edge(Y,18.,Z,13,i%4==0?16.:7.,0x596891,.94f);
        }
    }
    for(double z=low+500;z<spring+R-245.;z+=945.)
    {
        if(Centre&&z>-640)continue;
        double W=z>spring?FMath::Sqrt(R*R-FMath::Square(z-spring)):R;
        a.Block({9,0,z},{41.,W*2,21.},0x546281);
    }
}
void WindowSet(Book& B)
{
    auto& S=B.S;Craft a;
    a.Family=Skyline;
    a.Local({8650,2280,0});
    GrandWindow(a,3050,3610,15,true);
    for(int s:{-1,1})
    {
        a.Local({8650,2280.+4575*s,0});
        GrandWindow(a,1525,4310,8,false);
        for(int i=0;i<4;i++)
        {
            a.Local({7125.-3050*i,2280.+6100*s,0},Rot(0,90.*s,0));
            GrandWindow(a,1525,4310,8,false);
        }
        a.Local({});
        for(int j=0;j<4;j++)
        {
            double X=8650.-j*3050.;
            for(int i=0;i<28;i++)
            {
                double a0=i*UE_HALF_PI/28,a1=(i+1)*UE_HALF_PI/28;
                V A=V(X,2280.+6065.*FMath::Cos(a0)*s,4320.+3140.*FMath::Sin(a0));
                V C=V(X,2280.+6065.*FMath::Cos(a1)*s,4320.+3140.*FMath::Sin(a1));
                a.Tube(A,C,58,58,0x34455b,Skyline,8,false);
            }
        }
    }
    a.AirFinish(S,"JadeConservatory");
}
void Crossing(Craft& a,double r,int count,double thick,uint32 hue)
{
    V N=U(thick*.5),H=Zed(r+144.);
    for(int i=0;i<count;i++)
    {
        auto O=Side(i*(2.*r+108.));
        a.Block(O+H+Zed(12),{thick+85.,2*r+150.,46},0xdcd6df);
        a.Block(O+H-Zed(44),{thick+46.,2*r+108.,65},hue);
        a.Block(O-Side(r+54)-Zed(1600.),{thick,112,3400},hue);
        if(i==count-1)a.Block(O+Side(r+54)-Zed(1600.),{thick,112,3400},hue);
        for(int k=0;k<15;k++)
        {
            auto b=UE_PI*k/15.,c=UE_PI*(k+1)/15.;
            V A=O+V(0,r*FMath::Cos(b),r*FMath::Sin(b)),D=O+V(0,r*FMath::Cos(c),r*FMath::Sin(c));
            for(double s:{-1.,1.})a.Face(A+N*s,D+N*s,V(D.X,D.Y,H.Z)+N*s,V(A.X,A.Y,H.Z)+N*s,hue);
            a.Face(A-N,D-N,D+N,A+N,hue,0,.73f);
        }
    }
}
void Lantern(Craft& a,double r,double high,uint32 tint,bool Details)
{
    a.Spin({},{{r*1.27,-6530.},{r*1.03,high*.43},{r,high*.81},{r*1.08,high*.83},
               {r*1.08,high*.86},{r*.78,high*.87},{r*.85,high*.96},{r*.96,high*.97},{r*.96,high}},
               tint,Skyline,8);
    a.Spin(Zed(high),{{.99*r,0.},{.8*r,r*.85},{.39*r,r*1.42},{.18*r,2.13*r},{.0,2.59*r}},Mix(tint,0x44396f,.28f),Skyline,8);
    a.Tube(Zed(high+r*2.42),Zed(high+3.72*r),.066*r,1.,0xf8d6b0,Skyline,7);
    if(!Details)return;
    for(int i=0;i<8;++i)
    {
        auto C=Radial(i*UE_TWO_PI/8.);
        a.Tube(C*r*1.04+Zed(high*.21),C*r*.99+Zed(high*.81),.07*r,.063*r,BlueMist,Skyline,6);
        auto E=Radial((i+.5)*UE_TWO_PI/8.)*r*.768;
        a.Tube(E+Zed(high*.874),E+Zed(high*.96),r*.16,r*.149,Parchment,Skyline,6,false);
    }
}
}
void SkylineSet(Book& B)
{
    auto& S=B.S;Craft a;
    WindowSet(B);
    FRandomStream seed(72119);
    auto Range=[&](double x,double y){return seed.FRandRange(float(x),float(y));};
    a.Family=Skyline;
    V Hill(20700,4080,0);
    for(int j=0;j<29;j++)
    {
        auto P=Hill+About(j*1.71,Range(200.,4310.),0.);
        double h=1930.+2960*(1.-Gap(P,Hill)/4920.)+Range(80,670);
        a.Local(P,Rot(0,Range(-15,15),0));
        Lantern(a,Range(140,417),h,Mix(0x536296,Lilac,Range(.02,.63)),j%4==0);
    }
    a.Local(Hill);Lantern(a,525,5460,0x868dbc,true);
    for(int n=0;n<3;n++)
    {
        a.Local({12200.+4510*n,-15700.+n*874,450.+693*n},Rot(0,-10.+n*14,0));
        Crossing(a,1050.+n*175,13,384.,n==0?0x656fa2:0x9897c2);
    }
    a.AirFinish(S,"FilingSky");
    for(int row=0;row<3;++row)
    {
        a.Family=Skyline;
        double radius=8120.+3520.*row;
        int n=62+row*15;
        for(int i=0;i<n;++i)
        {
            double theta=i*UE_TWO_PI/n+.06*row;
            V P=V(2600,2200,0)+Radial(theta)*(radius+Range(-980,570));
            double h=-1306.+row*768.+Range(-1337.,1560.);
            double r=Range(259,471);
            a.Local(P,Rot(0,FMath::RadiansToDegrees(theta)+Wave(i*.73)*9.,0));
            uint32 c=Mix(0x174355,row?0x9b9bc7:0x6080ab,Range(.21,.98));
            if(i%8==1&&row>0)
            {
                Lantern(a,r*.79,2600+Range(0,1600),c,false);
                continue;
            }
            if(i%9==3&&FMath::Abs(P.Y-2640.)>3510.)h+=1650.;
            a.Round({0,0,h-3120.},V(2.*r,1.85*r,6240.),.17*r,c,21.,Skyline,2);
            a.Round({0,0,h},V(1.98*r,1.8*r,r*.137),.17*r,0xbcbdd2,15.,Skyline,2);
            a.Block({-r*.999,0,h-202.},{13.,r*1.48,64.},0xd6bba2);
            if(i%3==1)for(int k=0;k<3;++k)a.Block({-r*.999,0,h-528.-k*178.},{18.,r*.93,61.},k==0?0xe5caad:Violet);
            if(row==0&&i%2)
            {
                for(int j=0;j<4;++j)
                {
                    V O=About(j*3.723,r*Range(.12,.58),120.+h);
                    a.Ellipse(O,V(r*.77,r*.93,r*.96),Mix(0x27727c,0x82acca,Range(.13,.73)),Skyline,7,4);
                }
            }
        }
        a.AirFinish(S,Id(TEXT("Underfelt"),row));
    }
    // The visible edge below the desk reads as streets and archways
    // crossing a cloud bank, with thinner rows of spines behind it.
    a.Family=Skyline;
    for(int j=0;j<2;j++)
    {
        a.Local({7180.+1220*j,-11150.,-2131.+963*j},Rot(0,3.1-j*11.,0));
        Crossing(a,796.+112.*j,16,267.,j?0x7484ae:0x48648c);
    }
    for(int j=0;j<46;++j)
    {
        double phi=j*UE_TWO_PI/46.;
        V P=Radial(phi)*Range(4300,5170)+V(2470,2170,-2200);
        if(P.X<1200.)continue;
        double tall=1218.+Range(-550.,1147.);
        a.Local(P,Rot(0,Range(-18.,17.),0));
        double h=Range(272.,460.);
        uint32 c=Mix(0x214966,0x739ba6,Range(.12,.78));
        a.Round({0,0,tall-2700.},{h*2.2,h*1.9,5400},61.,c,28.,Skyline,4);
        a.Round({0,0,tall},{h*2.15,h*1.83,51},58.,0xbcc2cf,9.,Skyline,3);
        for(double k:{184.,247.,814.})
            a.Block({-h*1.1,0,tall-k},{27,h*1.67,28.},0xe2b67b);
        if(j%4==0)for(int i=0;i<6;i++)
            a.Ellipse({h*Wave(i*8.1)*.65,h*Wave(i*4.)*.57,tall+28.},V(h*1.1,h*.89,h*.626),0x347976,Skyline,9,5);
    }
    a.AirFinish(S,"CityBelow");
    // Above the cornice only distant sky remains. Avoid closed ellipsoids
    // cutting the glass and interrupting the real line of the viaducts.
    a.Glow(S,"NorthWindow",{12340,-8500,7510},{16600,13700},0xffcd80,2.72f,.44f);
    S.Pose("NorthWindow",{},Rot(24,-49,0));
    a.Glow(S,"BrightBank",{15400,413,2026},{23800,7300},0xffcfcd,1.53f,.49f);
    for(int s:{-1,1})
    {
        a.Vine({605,2200.+s*5250,6130},{1640.,2200.+s*2850,4130},
            {3375.,2200.+s*3230,4550},{4920.,2200.+s*2630,5740},24.,14,ShadeLeaf,2.5);
        a.Vine({1200,2200.+s*3600.,4670},{1000.,2200.+s*3760,3800.},
               {921.,2200.+s*3230,3043.},{1480.,2200.+s*3180,2670.},11.,11,ShadeLeaf,1.59);
    }
    a.AirFinish(S,"StainedLeaves");
    // Overhanging crowns at the near end of the winter garden. They sit
    // behind every controllable camera and only frame wide views.
    a.Cable({-2981,-3590,4671},{-2557,761,6129},{-2638,3843,4562},{-3201,7175,4861},38.,0x225e57,42,Veins);
    for(int side:{-1,1})
    {
        const double Y=3074.+side*1477.;
        V H(-3070,Y,4925);
        a.Vine(H+V(68.,side*1148.,196.),H+V(-355.,side*402.,91.),H+V(22.,172.*side,-101.),H-V(0.,435.*side,69.),19.,12.,ShadeLeaf,1.14);
        for(int j=0;j<8;j++)
        {
            auto O=H+V(Wave(j*5.28)*180.,(474.-97*j)*side,61.+76.*Wave(j*2.17));
            const double sz=437.+89.*Wave(j*2.989);
            V link=O+V(-112.,-87.*side,-37.);
            a.Cable(H,H+V(-185,side*97.,83.),O,link,13,0x39674b,9,Veins);
            a.Blade(link,link+V(-216+62.*Wave(j*1.7),-206.*side,-sz-138.*Wave(1.7*j)),sz*.734,46.,
                Mix(0x154b3f,0x64913c,.22f+.17f*Wave(j)),13.*side+23.*Wave(j*2.37),14,true);
        }
    }
    a.AirFinish(S,"WestLeaves");
}
}
