#include "ShiftCoinCraft.h"
namespace Notebook::Late
{
namespace
{
void Tray(Craft& b,V P,V D,int index)
{
    b.Local(P);
    const double a=.5*D.X,c=.5*D.Y;
    // Folded brass lips, open centres and small diagonal wire gussets
    // let the underside read as an in-tray when seen from the keycaps.
    b.Round({0,0,-16},{D.X,D.Y,32},21.,0x5b5345,10,Alloy,5);
    b.Trim({0,0,-1},D,21.,10.,0xe1a251);
    for(double y:{-c,c})
    {
        b.Cable({-a,y,-6.},{-a+39.,y,93.},{-a+123.,y,165.},{-a+186.,y,165.},9.,Brass,14,BrassEdge);
        b.Tube({-a+186.,y,165},{a,y,165},9,9,Brass,BrassEdge);
        for(int i=0;i<5;i++)
        {
            double u=-a+200+(D.X-210.)*i/5.;
            b.Tube({u,y,0},{u+(D.X-210.)/10.,y,164},5.3,5.3,0xbd853b,BrassEdge,6);
            b.Tube({u+(D.X-210.)/10.,y,164},{u+(D.X-210.)/5.,y,0},5.3,5.3,0xbd853b,BrassEdge,6);
        }
    }
    for(double y:{-c,c})b.Tube({a,y,0},{a,y,165},11,11,Brass,BrassEdge);
    b.Tube({a,c,165},{a,-c,165},8,8,Brass,BrassEdge);
    for(int i=0;i<6;++i)
        b.Tube({-a+74+64.*i,c-9,-30},{-a+74+64.*i,-c+9,-30},5.,5.,Brass,BrassEdge,6);
    if(index>0)
    {
        for(int k=0;k<4;k++)
        {
            auto H=FTransform(Rot(0,4*Wave(index*3.33+k*2.4),0),V(19+28*Wave(index+k),0,44.+k*42.))*b.Frame;
            b.Frame=H;
            b.File({},{D.X-121.,D.Y-163.,36.},k%2?0xcb9b5e:0x518380,true);
            b.Local(P);
        }
    }
    b.Local({});
}
void Cabinet(Book& B)
{
    auto& S=B.S;Craft b;
    // Wire rack. The faces align to the leaf ladder. There is no forward
    // brace at the head of the ladder, and no upper tray over the exit.
    for(int side:{-1,1})
    {
        double y=355+side*416.;
        for(int s:{-1,1})
        {
            V Foot(3823.+621*s,y,980),C(3902.+464*s,y,2875.),A(3897.+428*s,y,3490.);
            b.Spin(Foot,{{0,0},{83,0},{84,17},{70,33},{47,36},{30,63},{28,104}},Brass,BrassEdge,18);
            b.Tube(Foot+Zed(58.),C,31.,25.,0xce903e,BrassEdge,14);
            b.Tube(C,A,25.,23.,0xae743e,BrassEdge,14);
            b.Ellipse(A,{71,71,71},0xf0ba55,BrassEdge,14,8);
            for(int j=0;j<3;++j)
            {
                double z=1163.+584.*j;
                auto P=FMath::Lerp(Foot,C,(z-Foot.Z)/(C.Z-Foot.Z));
                b.Tube(P-Zed(24.),P+Zed(24.),37,37,0x624239,Alloy);
            }
        }
        b.Tube({3405,y,3453},{4357,y,3453},14,14,Brass,BrassEdge);
        for(int j=0;j<3;j++)
        {
            double z=1341.+j*553.;
            b.Tube({3241.+j*52,y,z},{4390.-j*47,y,z},15,15,Brass,BrassEdge);
            b.Tube({3400.+j*28,y,z},{4375.-j*47,y,z+369.},10,10,Brass,BrassEdge);
        }
    }
    for(int i=0;i<3;++i)Tray(b,{3817.,355.,1346.+553*i},{1182.-i*78,813,0},i+1);
    b.Finish(S,"BrassInbox");
    b.Round({3530,355,2988},{581,758,45},27,0x654438,8,Alloy);
    b.Trim({3530,355,3006},{571,749,0},27,12,0xecba66);
    b.File({3526,355,3047},{517,683,40},Pearl);
    for(double s:{-1.,1.})
    {
        double y=355+247*s;
        b.Tube({3757,y-77,3033},{3757,y+77,3033},22,22,Brass,BrassEdge);
        b.Tube({4291,y-33,3004},{4291,y+33,3004},18,18,Brass,BrassEdge);
        b.Line({3737,y,2992},{3871,y,2872},12,Petrol,Alloy);
        b.Line({3871,y,2872},{4285,y,2997},12,Brass,Alloy);
    }
    b.Round({3570.,127.,3051.},{140,128,4},42,Petrol,2,Keys,8);
    b.Trim({3570.,127.,3053.},{131,117,0},39,2.2,Brass);
    b.Finish(S,"HighTray");
    b.Round({},{119,104,13},37.,0xb96442,5.,Keys,7);
    b.Ellipse({0,0,6.},{35,41,3},0xfbd481,Alloy,13,6);
    for(int i=0;i<3;i++)b.Ellipse({18.+7*Wave(i*1.57),20.*(i-1),6.},V(14.,13.,3.),0xfee09c,Alloy,10,6);
    b.Finish(S,"PawRelease",nullptr,{3570,127,3060});
    // The scarlet divider opens like a tongue. The crease is its real pivot.
    b.Round({251,0,-13.5},{503,334,27},9,Brick,4,Linen);
    b.Round({253,0,-.6},{472,296,2},2,0xf5dbac,.7,Pulp);
    b.Trim({251,0,.67},{444,274,0},13,1.8,0xc59654);
    for(int j=0;j<3;++j)b.Block({72.+68*j,21,1.1},{2.4,152,1.},0xdebc91);
    b.Finish(S,"RedFolder",nullptr,FolderPivot);
    // The two handles sit either side of the walkway when the jaws spread.
    for(int s:{-1,1})
    {
        double y=355.+194.*s;
        b.Round({0,0,4},{156,51,76},17.,0x1b4251,12,Alloy);
        b.Tube({-67,-22,43},{67,-22,43},13,13,Brass,BrassEdge);
        b.Finish(S,Id(TEXT("PaperPin"),s+1),nullptr,{3776,y,3054});
        for(int d:{-1,1})
        {
            V P(55.*d,0,0);
            b.Cable(P,P+V(0,0,71),V(38.*d,0,139),V(51.*d,0,209),7.5,0xfacd85,13,Alloy);
            b.Cable({51.*d,0,209},{61.*d,0,253},{26.*d,0,273},{0,0,273},7.5,0xfacd85,8,Alloy);
        }
        b.Finish(S,Id(TEXT("PinWing"),s+1),nullptr,{3776,y,3097});
    }
}
void RibbonOfPages(Book& B)
{
    // The topographical strip folds down the outside of the file rack,
    // like a roll of accounts which got too long for the clerk's desk.
    Craft b;
    // Return the tape into its own journal roll, leaving daylight
    // under it. There is only one continuous bridge at keyboard height.
    const V O(3560,-117,2751),P(3204,-633,2370),Q(3642,-405,1882);
    const V A(3213,-345,1550);
    auto Centerline=[&](double u)
    {
        if(u<1.)return Curve(O,V(3508,-446,2775),V(3137,-619,2611),P,u);
        if(u<2.)return Curve(P,2.*P-V(3137,-619,2611),V(3727,-560,2054),Q,u-1.);
        if(u<3.)return Curve(Q,2.*Q-V(3727,-560,2054),V(3437,-342,1550),A,u-2.);
        double a=(u-3.)*6.44,r=117.-44.*(u-3.);
        return A+V(-r*Wave(a),0.,-117.+r*FMath::Cos(a));
    };
    const auto Point=[&](double u,double side)
    {
        V along=(Centerline(u+.001)-Centerline(u-.001)).GetSafeNormal();
        V axle=Rot(0,LerpD(26.*u+24.*Wave(u*3.4),90.,Inter(u,2.17,2.89)),0).Vector();
        V cross=(axle-along*along.Dot(axle)).GetSafeNormal();
        V face=(along^cross).GetSafeNormal();
        double shape=(7.+5.*Wave(5.*u))*side*side;
        return Centerline(u)+cross*(side*(141.-22.*Inter(u,1.8,2.9)))+face*shape;
    };
    b.Tube(O-U(210.),O+U(210.),49.,49.,0xa5815b,BrassEdge,20);
    b.Tube(O-U(169.),O+U(169.),56.,56.,0xe4d0a3,Pulp,25);
    for(double s:{-1.,1.})
    {
        V spindle=O+U(192.*s);
        b.Tube(spindle,spindle+Side(60.),22.,21.,Brass,Alloy,10);
        b.Tube(spindle,spindle+V(-58.*s,62,211),8.7,8.7,Brass,BrassEdge);
        b.Ellipse(spindle,{52,60,60},0xeeb960,BrassEdge,15,8);
    }
    constexpr int N=152;
    for(int i=0;i<N;++i)
    {
        double u=4.*i/N,v=4.*(i+1.)/N;
        constexpr double marks[]={-1.,-.948,-.92,-.885,-.832,-.804,-.711,-.702,-.323,.11,.77,.851,.88,1.};
        for(int j=0;j<13;j++)
        {
            if((j==2||j==11)&&i%2==0)continue;
            auto l=marks[j],r=marks[j+1];
            auto a=Point(u,l),c=Point(v,l),e=Point(v,r),d=Point(u,r);
            uint32 hue=j==5?0xdeb18b:j==1||j==12?0xf2d69e:0xffecc5;
            b.Face(a,c,e,d,hue,0,1,Pulp);
            if(i%3==2&&j>=6&&j<=9)b.Tube(a,d,.79,.79,0xb2ae90,Pulp,5,false);
            if(j==0||j==12)
            {
                V back=((c-a)^(d-a)).GetSafeNormal()*2.6;
                V h=j?d:a,k=j?e:c;
                b.Face(h,k,k-back,h-back,0xa57855,0,1,Pulp);
            }
        }
    }
    b.Finish(B.S,"RollingStrip");
}
void Upstroke(Book& B)
{
    Craft b; auto& S=B.S;
    for(int s:{-1,1})
    {
        double y=355.+232.*s;
        V A(4433,y,3750);
        b.Line({4442,y,984},A,17.,Petrol,Alloy);
        b.Tube(A-U(26),A+U(26),69.,69.,0x996935,BrassEdge,30);
        b.Tube(A-U(33),A+U(34),51.,51.,Petrol,Alloy,30);
        b.Tube(A-U(47),A+U(46),17.,17.,0xe9be78,BrassEdge);
        b.Tube({4498,y,984},A+U(65),5.,5.,Brass,BrassEdge,9);
        b.Line({4433,y,3524},{4610,y,3524},17.,0xc29253,BrassEdge);

    }
    b.Finish(S,"PulleyFrame");
    for(int s:{-1,1})
    {
        b.Line({0,232.*s,0},{0,232.*s,1},6.,0xc18b51,BrassEdge);
    }
    b.Finish(S,"Hanger");
    b.Round({0,0,-23},{327,375,46},33,0x255e69,9,Keys);
    b.Round({0,0,-1},{305,352,4},21,Pearl,1,Pulp);
    b.Trim({0,0,-3},{331,374,0},26,6.2,0xd4a153);
    for(double s:{-1.,1.})b.Line({-66,s*148,-24},{-66,s*233,-24},13,Brass,BrassEdge);
    b.Finish(S,"FoldLift");
    b.Round({4804,415,3525},{456,647,61},27,Petrol,10,Linen);
    b.Round({4804,415,3556},{450,642,8},16,Pearl,3,Pulp);
    b.Trim({4804,415,3549},{454,646,0},28,5.,Brass);
    for(int s:{-1,1})
    {
        double y=415.+s*264;
        b.Tube({5094,y,1000},{4985,y,3520},49.,34.,Petrol,BrassEdge,14);
        b.Tube({5003,y,2940},{4617,y,3515},29.,17.,Brass,BrassEdge);
        b.Tube({4644,y,1930},{5054,y,2230},13.,13.,Brass,BrassEdge);
        b.Tube({5094,y,982},{5094,y,1111},98,57,Brass,Alloy);
    }
    b.Finish(S,"HighDock");
}
}
void PressSet(Book& B)
{
    Cabinet(B);RibbonOfPages(B);Upstroke(B);
    Craft b;
    b.Vine({3506,-69,2957},{3317,-326,2861},{3067,25,2294},{3390,-282,2031},13.,13,ShadeLeaf,1.36);
    b.Vine({3388,773,2910},{3577,1235,3048},{3312,2359,2770},{3715,1539,1698},11.,11,ShadeLeaf,1.43);
    b.Finish(B.S,"AcrossTrays");
}
void Bindings(Book& B,bool Build)
{
    auto& S=B.S;
    const double q=Ease(B.N.Slider[Gate]),r=LiftOut(B.N);
    S.Pose("OnePencil",{},Rot(Spring(B.N),-90,0));
    S.Pose("PawRelease",-Zed(6.*Inter(B.N.Slider[Gate],0.,.12)));
    S.Pose("RedFolder",{},Rot(72.*(1.-q),0,0));
    for(int s:{-1,1})
    {
        S.Pose(Id(TEXT("PinWing"),s+1),{},Rot(0,0,s*(-39.+104.*Inter(q,0.,.66))));
        S.Pose(Id(TEXT("PaperPin"),s+1),Side(s*11.*q),Rot(0,0,s*7.*q));
    }
    V Ground=V(4433,355,3050+510.*r);
    S.Pose("FoldLift",Ground);
    S.Pose("Hanger",Ground+V(-66,0,-24),Rot::ZeroRotator,{1.,1.,3750-Ground.Z+24});
}
}
