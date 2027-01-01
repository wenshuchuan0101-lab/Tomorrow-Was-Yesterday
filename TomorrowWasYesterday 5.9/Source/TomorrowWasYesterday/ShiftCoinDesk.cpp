#include "ShiftCoinCraft.h"
namespace Notebook::Late
{
// AN_Rungs has an 80 cm stride. The upper tangent of each 3.77 cm
// radius rod is a multiple of 40 cm below the lip, on both climbs.
// Above the lip split the last three grips so the body can pass between.
static void ExitHandles(Craft& b,V Lip,bool Vine)
{
    const double radius=3.77;
    const double half=Vine?46.:50.;
    const double surface=Vine?Veins:BrassEdge;
    const uint32 base=Vine?0x719537:Petrol;
    const uint32 band=Vine?0xbac555:Brass;
    for(double s:{-1.,1.})
    {
        const V root=Lip+Side(half*s);
        const V right=root+Zed(119.);
        b.Tube(root,right,7.5,6.,base,Vine?Veins:Silk,12);
        b.Cable(right,right+V(39.,6.*s,4),right+V(49.,9.*s,-95),root+V(128.,0.,-9.),6.,band,14,surface);
        for(int n=1;n<=3;++n)
        {
            V edge=Lip+Zed(40.*n-radius);
            b.Tube(edge+Side(s*26.),edge+Side(s*half),radius,radius,band,surface,12);
            b.Ellipse(edge+Side(s*26.5),{9,8,9},band,surface,10,5);
            b.Tube(edge+Side(s*32.5),edge+Side(s*38.),4.78,4.78,base,surface,12);
        }
    }
}
void Handholds(Craft& b,V Lip,double Rise,bool Vine)
{
    const double radius=3.77;
    const double half=Vine?46.:50.;
    const double surface=Vine?Veins:BrassEdge;
    const uint32 base=Vine?0x719537:Petrol;
    const uint32 band=Vine?0xbac555:Brass;
    if(Vine)ExitHandles(b,Lip,Vine);
    for(double s:{-1.,1.})
    {
        const V end=Lip+Side(half*s);
        b.Tube(end-Zed(Rise),end,7.5,7.5,base,Vine?Veins:Silk,12);
    }
    const int Count=FMath::FloorToInt((Rise-6.)/40.);
    for(int n=0;n<=Count;++n)
    {
        V C=Lip-Zed(n*40.+radius);
        b.Tube(C-Side(half),C+Side(half),radius,radius,Vine?0xadbc52:n%4==2?Star:0xe1b778,surface,12);
        for(double s:{-1.,1.})
        {
            const V end=C+Side(half*s);
            b.Tube(end-Zed(5.),end+Zed(5.),8.6,8.4,band,surface,10);
            if(!Vine && n%2==0)b.Tube(end,end+U(71),5.,5.,0x9b673f,BrassEdge,10);
        }
        if(Vine)
        {
            double s=n%2?1.:-1.;
            b.Blade(C+Side((half-1.)*s),C+V(-31.,s*151.,-76),69.,33.,n%3?0x578b36:0x83ac49,11*s,6,false);
        }
    }
}
namespace
{
void Carving(Craft& b,V O,bool Detail)
{
    b.Spin(O,{{0,0},{205,0},{209,22},{186,41},{178,93},{169,119},{149,185},{155,493},{162,693},{172,740},{190,808},{197,868}},0x613936,Wood,40);
    for(double z:{21,87,137,721,778})
    {
        double r=z<50?206:z<107?178:z<160?163:z<740?171:186;
        b.Loop(O+Zed(z),r,10,Brass,38,BrassEdge);
    }
    if(!Detail)return;
    for(int i=0;i<19;i++)
    {
        auto n=Radial(i*UE_TWO_PI/19.);
        b.Tube(O+n*153.+Zed(163),O+n*159.+Zed(676),11,11,0x844734,Wood,8);
    }
    // Braided power cord wrapped around the leg is fastened to the wood.
    for(int j=0;j<92;j++)
    {
        auto P=[&](int i){return O+About(i*UE_PI*.065-UE_PI*1.45,191,112.+i*7.76);};
        b.Tube(P(j),P(j+1),19.,19.,0x2e5167,Silk,10,false);
        if(j%9==3)b.Tube(P(j),FMath::Lerp(P(j),P(j+1),.422),24,24,Brass,BrassEdge,12,true);
    }
    Handholds(b,V(339.,0.,1080.),1080.,false);
}
void FloorBoards(Craft& b)
{
    for(int i=-8;i<=12;i++)
    {
        double y=399.*i;
        V O(1410.,y,-48.);
        b.Round(O,{6490.,398.5,96.},2, Mix(0x774a48,0xbd8055,.4f+.3f*Wave(i*7.558f)),2.,Wood,1);
        double x=((((i+11)*7)%17)-7)*192.+940.;
        b.Block({x,y,-1.},{5.,397.,2.7},0x563d41);
        for(int j:{-1,1})b.Tube({x+16,y+j*152.,0.},{x+16,y+j*152.,1.9},5.,5.,0x554846,Alloy,8,true);
    }
}
void DeskShell(Book& B)
{
    auto& S=B.S;Craft b;
    // A single worktable. The shadow gap around the welt and the rebated
    // lower rail keep the desk legible across the entire 33x scale change.
    const V Center(2915,2250,968),D(5042,6090,0);
    b.Round(Center-Zed(89),D+Zed(150),304,0x623734,19,Wood,10);
    b.Round(Center-Zed(16),D+V(23,23,32),318,0x965847,11,Wood,10);
    b.Round(Center-Zed(179),D+V(-78,-78,46),271,0x493336,12,Wood,9);
    b.Trim(Center-Zed(43.),D+V(2,2,0),303,8.,0xdba05c);
    b.Trim(Center-Zed(147.),D+V(2,2,0),303,6.,Brass);
    b.Trim(Center+Zed(.8),D-V(54,54,0),271,3.,0xffca78);
    b.Round(Center+V(-8,20,6),D+V(-133,-132,12),247,0x15616b,4.,Linen,11);
    b.Trim(Center+V(-8,20,11),D-V(175,174,0),224,2.75,0xb7b487,Linen);
    b.Trim(Center+V(-8,20,11),D-V(212,211,0),209,1.25,0xe2c083,Linen);
    b.Finish(S,"DrawingBoard");
    Carving(b,{551,0,0},true);
    Carving(b,{780,4930,0},false);Carving(b,{5010,4900,0},false);Carving(b,{5030,-408,0},false);
    b.Finish(S,"TeaWood");
    ExitHandles(b,V::ZeroVector,false);
    b.Finish(S,"BookHinges",nullptr,V(339.,0.,1080.));
    FloorBoards(b); b.Finish(S,"NarrowBoards");
    // The parquet pulls into a series of tall piers on waking. Only the
    // pier actually reached from the floor has room for a starting step.
    for(V P:{V(255,0,0),V(780,4930,0),V(5010,4900,0),V(5030,-408,0)})
    {
        bool step=P.X<300.;
        const double w=step?1312.:829.,h=step?1075.:825.;
        b.Round(P-Zed(59),{w,h,118},step?221.:354.,0x85544a,21.,Wood,12);
        b.Trim(P-Zed(69),{w+3,h+3,0},step?221.:354.,9.,Brass);
        b.Trim(P+Zed(.3),{w-67,h-67,0},step?221.:354.,4.,0xd29d67);
        b.Spin(P,{{310,-12310},{322,-814},{326,-625},{363,-601},{366,-564},{358,-509},
               {360,-477},{373,-349},{405,-277},{430,-210},{446,-186},{454,-120},{458,-112}},
               0x335d68,Wood,36);
        for(double z:{-612.,-513.,-213.,-138.})
        {
            const double r=z<-250.?367.:z<-180.?433.:457.;
            b.Loop(P+Zed(z),r,11.,Brass,40,BrassEdge);
        }
    }
    b.Finish(S,"LegClouds");
}
void FirstPages(Book& B)
{
    auto& S=B.S;Craft b;
    // The cable under the first page resurfaces at the corner of the keyboard.
    b.Round({886,149,993},{977,802,24},29,Brick,7,Linen);
    b.Round({889,149,1038},{947,754,68},17,0xecd2a1,3,Pulp);
    b.Round({889,149,1076},{952,762,8},9,Pearl,2,Pulp);
    for(int i=0;i<5;++i)
        b.Round({886,149,1018.+10*i},{949.+5.*Wave(i),760.,2.4},12,0xffedc7,1,Pulp,2);
    for(int i=0;i<13;i++)
    {
        V P(476.+68*i,-203,1069.);
        b.Local(P,Rot(0,0,90));
        b.Loop({},58.,5.4,Brass,19,BrassEdge);
    }
    b.Local({});
    for(int i=0;i<9;i++)
    {
        double x=582.+76*i;
        b.Block({x,104,1080.6},{1.72,432.,.82},0xdebba2);
    }
    b.Block({875.,-71,1080.6},{685,3.,1},0xd49772);
    b.Cable({345,0,1040},{367,0,1130},{513,0,1073},{612,0,1072},14.,0x254b65,19,Silk);
    // Cut the bridge from the top leaf. The central 255 cm is the
    // 7.13 degree ramp of deck 2. The unweighted selvages bow in the sun.
    auto Leaf=[](double t,double h,int layer)
    {
        double w=Wave(UE_PI*t);
        double lip=Inter(FMath::Abs(h),.53,1.);
        double x=998.+h*(181.+51.*w+layer*11.)+w*w*layer*18.;
        double y=480.+t*(319.-14.*layer)+w*h*17.;
        double z=1096.+.125*(y-643.)+1.21-1.9*(1.-Inter(t,.03,.34));
        z+=lip*w*(62.+12.*h+12.*Wave(t*UE_TWO_PI-.71)-(28.+6.*h)*layer);
        z+=.74*w-layer*(4.4+w*9.);
        return V(x,y,z);
    };
    for(int layer:{1,0})
    {
        for(int i=0;i<29;i++)
        {
            double l=double(i)/29,h=(i+1.)/29;
            for(int j=0;j<22;j++)
            {
                double f=(j-11)/11.,g=(j-10)/11.;
                auto Pt=[&](double u,double v){return Leaf(u,v,layer);};
                int at=b.Vert.Num();
                uint32 k=layer?0xf5d9a3:j==0||j==21?0xffe7b5:0xfff2d3;
                b.Face(Pt(l,f),Pt(l,g),Pt(h,g),Pt(h,f),k,0,1,Pulp);
                auto normal=[&](double u,double v)
                {
                    return ((Pt(u,v+.005)-Pt(u,v-.005))^(Pt(u+.005,v)-Pt(u-.005,v))).GetSafeNormal();
                };
                b.Norm[at]=normal(l,f); b.Norm[at+1]=normal(l,g);
                b.Norm[at+2]=normal(h,g); b.Norm[at+3]=normal(h,f);
            }
            for(double s:{-1.,1.})
            {
                auto p=Leaf(l,s,layer),q=Leaf(h,s,layer);
                b.Face(p,q,q-Zed(3.8),p-Zed(3.8),0xc69462,0,1,Pulp);
                if(!layer)
                    b.Face(Leaf(l,s*.831,0)+Zed(.84),Leaf(l,s*.852,0)+Zed(.84),
                           Leaf(h,s*.852,0)+Zed(.84),Leaf(h,s*.831,0)+Zed(.84),0xe5ba77,0,1,Pulp);
            }
        }
    }
    // One folded corner caught in the binding, opposite the approach.
    // Two page layers turn below the free edge of the book.
    for(int k:{0,1})
    {
        auto Tip=[&](double t,double u)
        {
            double r=t*t*(1.-u*u);
            return V(1281.+u*75.-r*(38.+k*19.),203.+(284.+k*20.)*t-48.*t*u-(k+1)*r*14.,
                     1078.5+r*(27.+k*23.));
        };
        for(int i=0;i<17;i++)for(int h=0;h<14;h++)
        {
            const double u=i/17.,v=(i+1.)/17.,a=h/7.-1.,q=(h+1.)/7.-1.;
            b.Face(Tip(u,a),Tip(u,q),Tip(v,q),Tip(v,a),k?0xffefca:0xe4bf90,0,1,Pulp);
        }
    }
    // The silk bookmark is caught under the binding. Its swallowtail
    // points down the side of the desk and echoes the child's scarf.
    auto Thread=[](double t,double s)
    {
        const double drop=t-(1.-FMath::Abs(s))*.047*Inter(t,.92,1.);
        V arc=drop<.54?Curve(V(642.,286.,1021.),V(347.,304.,1017.),V(299.,359.,1012.),V(321.,371.,847.),drop/.54):
            Curve(V(321.,371.,847.),V(336.,380.,718.),V(302.,308.,585.),V(166.,362.,572.),(drop-.54)/.46);
        return arc+Side(s*42.)+U(s*Wave(t*5.)*11.)+Zed(4.2*s*s+4.3*s*Wave(t*6.));
    };
    for(int i=0;i<34;++i)
    {
        double u=i/34.,v=(i+1)/34.;
        constexpr double seams[]={-1.,-.87,-.81,0.,.81,.87,1.};
        for(int j=0;j<6;++j)
        {
            const double a=seams[j],q=seams[j+1];
            b.Face(Thread(u,a),Thread(v,a),Thread(v,q),Thread(u,q),j==1||j==4?0xffbd69:0xbc5545,0,1,Silk);
        }
    }
    b.Finish(S,"FirstLeaf");
}
}
void BuildDesk(Book& B)
{
    DeskShell(B);FirstPages(B);
    WriteKeys(B);SecondShore(B);Pencils(B);
    PressSet(B);Canal(B);
}
void Clockwork(Book& B,bool Build)
{
    // The brass ladder becomes a pair of flat page grips while the
    // sister thumbs through the book in front of the lens.
    const double shut=Inter(B.N.Slider[PageTime],.74,1.4);
    B.S.Pose("BookHinges",V(339.,0.,1080.-3.*shut),Rot(-90.*shut,0.,0.));
    KeysTick(B);Bindings(B,Build);SailClock(B);
}
void Wind(Book& B,bool Build)
{
    PaperSky(B,Build);WakeCloud(B,Build);
}
}
