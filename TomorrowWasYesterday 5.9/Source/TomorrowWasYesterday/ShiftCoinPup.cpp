#include "ShiftCoinCraft.h"
namespace Notebook::Late
{
namespace
{
constexpr uint32 Coat=0xf8ac47, Honey=0xe98a32, Blaze=0xffd67c, Milk0=0xffebb3, Nose=0x372634, Curl=0xc66027;
void Puppy(Book& B)
{
    Craft b;auto& S=B.S;
    USceneComponent* Root=S.Root("Butter",V::ZeroVector);
    USceneComponent* Rib=S.Root("Withers",{},Rot::ZeroRotator,Root);
    USceneComponent* Skull=S.Root("Quince",{26,0,54},Rot::ZeroRotator,Rib);
    // Small golden retriever. A longer barrel than a terrier, heavy hanging
    // ears, black lid rims and nose, fine cream feathering on chest and tail.
    b.Ellipse({-4.,0,38.},{77,43,43},Coat,Silk,22,12);
    b.Ellipse({17,0,39},{44,49,55},Blaze,Silk,18,10);
    b.Ellipse({24,0,38},{41,41,43},Milk0,Silk,17,10);
    b.Ellipse({-24,0,39.8},{44,45,42},Coat,Silk,18,10);
    for(int k=0;k<5;k++)
    {
        b.Tube({32.,7.*(k-2),41.},{34.,9.*(k-2),18.+3.*FMath::Abs(k-2.)},7.,.6,Milk0,Silk,9);
    }
    b.Local({20.,0,51},Rot(-14,0,0));
    b.Loop({},22.,3.8,0x237778,24,Linen);
    b.Ellipse({24.,0,-5.},{7.,11.,11.},0xec9f3c,BrassEdge,14,8);
    b.Finish(S,"ButterCoat",Rib);
    b.Ellipse({4,0,13.6},{61,61,55},Coat,Silk,28,16);
    b.Ellipse({8,0,7},{54,60,42},Blaze,Silk,22,14);
    b.Ellipse({24,0,6},{41,41,27},Milk0,Silk,20,11);
    b.Ellipse({35,0,5},{26,31,20},Milk0,Silk,16,10);
    b.Ellipse({44,0,11.},{12,18,11.5},Nose,Pupil,18,8);
    b.Ellipse({46,-3.7,13.8},{5,6,3},0xb0a8a3,Pupil,9,6);
    for(int i=0;i<3;i++)
    {
        b.Cable({2.,-6.+i*6,37.},{4.,-5.+i*6,43.},{14.,-2.+i*6.,44.},{16.,-2.+i*6,40.},2.35,Blaze,7,Silk);
    }
    for(int s:{-1,1})
    {
        b.Ellipse({30.,s*9.,5.2},{30,20,17},0xffe6a7,Silk,18,9);
        b.Ellipse({14.,s*20.,5},{26,18,21},0xffcc69,Silk);
        b.Cable({26.,s*13.,25.},{25.,s*15.,29.},{23.,s*19.,29.},{20.,s*22.,25.},1.91,0xffda8c,6,Silk);
        for(int j=0;j<3;j++)b.Ellipse({36.+3.4*Wave(j*1.34),s*(16.-j*.75),4.+1.7*j},V(1.47),0xb86c36,Pupil,7,4);
        b.Cable({44,0,3.4},{46,4.*s,0},{34.,18.*s,-5.5},{26.,s*19.,2.},.99,0x623135,11,Pupil);
    }
    b.Finish(S,"ButterFace",Skull);
    for(int s:{-1,1})
    {
        b.Ellipse({23.,s*16.9,.1},{13.,13.,15.},0x56292a,Pupil,14,9);
        b.Ellipse({25.9,s*17.45,.55},{9.5,11.5,13.1},0x211421,Pupil,14,8);
        b.Ellipse({29.94,s*18.6,3.86},V(3.77),0xffefd9,LightSheet,10,5);
        b.Ellipse({29.5,s*20.5,-1.07},V(1.55),Pure,Pupil,8,5);
    }
    b.Finish(S,"ButterEyes",Skull,{0,0,15.5});
    b.Ellipse({25,0,0},{33,30,9.7},0x6b363a,Pupil);
    b.Ellipse({26,0,-2.8},{33,29,8.},Blaze,Silk);
    b.Ellipse({36,0,-2.4},{14.,14.,10.},0xeb7862,Silk);
    b.Finish(S,"Snout",Skull,{1.,0.,-2.6});
    for(int s:{-1,1})
    {
        b.Local({},Rot(-24.,s*11.,s*5.));
        b.Ellipse({-2.,s*4.,-15.},{32.,16.,52.},Honey,Silk,19,12);
        b.Ellipse({-1.,s*7.,-19.},{29.,11.,44.},0xe3832c,Silk,16,10);
        for(int j=0;j<4;j++)
        {
            b.Tube({-11.+j*6,s*8.,-24.},{-18.+j*8,s*9.,-35.-4*Wave(j*.81)},4.,.4,0xe08437,Silk,7);
        }
        b.Cable({-5.,s*9.,2.},{8.,s*14.,-3.},{11.,s*12.,-17.},{8.,s*12.,-26.},1.8,0xf4a047,7,Silk);
        b.Finish(S,Id(TEXT("PuppyEar"),s+1),Skull,{-5,s*23.,28.});
    }
    b.Tube({0,0,0},{-28,0,4},7,9,Coat,Silk);
    b.Tube({-28,0,4},{-50,0,15},9,4,Blaze,Silk);
    b.Cable({-33,0,7},{-52,0,9},{-55,0,19},{-56,0,22},4.7,Blaze,10,Silk);
    for(int j=0;j<5;j++)b.Tube({-16.-j*6,0,3.+j*2},{-29.-j*6,0,-11.+3.*j},4.4,.3,Blaze,Silk,7);
    b.Finish(S,"FlagTail",Rib,{-36,0,46});
    for(int i=0;i<4;i++)
    {
        bool front=i<2;
        auto fur=front?Blaze:Coat;
        b.Ellipse({0,0,-6},{front?19.:24.,19,36},fur,Silk,15,10);
        b.Tube({0,0,-14},{-2.,0,-30},8.1,6.8,fur,Silk);
        b.Ellipse({1,0,-31},{21,15,12},front?Milk0:Blaze,Silk,15,9);
        for(int j=-1;j<=1;++j)
            b.Ellipse({8.6-1.4*j*j,4.6*j,-32.8},V(9.8,6.1,8.4),front?Milk0:Blaze,Silk,10,7);
        b.Finish(S,Id(TEXT("PuppyStep"),i),Root,{front?19.:-23.,i%2?14.:-14.,37.});
    }
}
struct CuePoint
{
    V P;
    double Heading;
    bool Attention;
    bool Leap;
    bool Inside;
};
CuePoint Playmate(Book& B)
{
    const auto& M=B.N.Mark;const auto& L=B.N.Slider;
    double f=L[DogTime];
    V Mark0(889.,360.,1080.);
    if(M[Portal]==ComingOut)
    {
        double u=Inter(L[PortalTime],0.,.846);
        return {Quad(GlassAt(.23,.623,26),{2415,3750,2176},MouseAt+V(104,-106,-9),u),-91,false,true,false};
    }
    if(M[Portal]==Reading)return {{},0,false,false,true};
    if(M[Portal]==Across)
    {
        const V paw(3570.,127.,3062.),car(4487.,244.,3050.),wharf(4791.,568.,3560.);
        if(M[Ferry])
        {
            double t=ArcTime(L[Sail]),p=Inter(t,.85,1.),board=Inter(L[Fold],.0,.71);
            auto R=Rot(0,BoatHeading(t),Roll(t));
            V seat=Course(t)+R.RotateVector(V(142,-47,0));
            V arrival=Envelope+V(114.,38.,5.);
            V A=FMath::Lerp(wharf,seat,board)+Zed(129.*BlendAt(board));
            return {FMath::Lerp(A,arrival,p)+Zed(233.*BlendAt(p)),179.,board>.92&&(p<.05||p>.98),board<.96||(p>.03&&p<.99),false};
        }
        if(B.T.CheckDeck>=25 || (M[Clasp]&&L[Hoist]>0))
        {
            double u=LiftOut(B.N);
            double a=Inter(L[Hoist],.655,.978);
            V deck=car+Zed(510.*u);
            return {FMath::Lerp(deck,wharf,a)+Zed(127.*BlendAt(a)),65.,a>.96||a<.05,a>.05&&a<.96,false};
        }
        if(M[Clasp])
        {
            double u=Ease(L[Playhead]);
            V A=paw-Zed(6.*Inter(L[Gate],0.,.12));
            V P=Curve(A,V(3746,277,3050),V(4229,243,3050),car,u);
            double jump=Inter(u,0.,.32);
            return {P+Zed(124.*BlendAt(jump)),u>=.95?153.:7.,u>=.95||u<.024,jump>.01&&jump<.95,false};
        }
        if(M[Air]==2)
        {
            // Two independent bounds. The girl can stop halfway up the
            // ladder without freezing the puppy halfway through a leap.
            const double a=Inter(L[DogBeat],.04,.54);
            const double c=Inter(L[DogBeat],.76,1.74);
            V P=FMath::Lerp(V(3172,756,2540),V(3096,413,2600),a)+Zed(92.*BlendAt(a));
            P=FMath::Lerp(P,paw,c)+Zed(221.*BlendAt(c));
            bool flying=(a>.01&&a<.98)||(c>.01&&c<.98);
            return {P,c>.98?133.:-70.,!flying,flying,false};
        }
        if(M[Air]==1)
        {
            double u=Inter(L[WindTime],.12,1.76);
            return {Quad(V(2963,1687,1930),V(3317,1130,2904),V(3172,756,2540),u),-97.,u>.96,u>.01&&u<.97,false};
        }
        double m=Inter(L[ToCup],0.,.91);
        double n=Inter(L[ToCup],.96,1.86);
        double o=Inter(L[ToCup],1.905,2.85);
        V P=FMath::Lerp(MouseAt+V(104,-106,-9),V(2993,3190,1624),m)+Zed(164.*BlendAt(m));
        P=FMath::Lerp(P,V(2905,2445,1603),n)+Zed(126.*BlendAt(n));
        P=FMath::Lerp(P,V(2963,1687,1930),o)+Zed(347.*BlendAt(o));
        return {P,m<.8?5.:o>.93?97.:-92.,(m>.96&&n<.02)||(n>.98&&o<.02)||o>.91,(m>.04&&m<.94)||(n>.04&&n<.94)||(o>.01&&o<.94),false};
    }
    if(M[Dog]==2||M[Dog]==3)
    {
        if(f>3.61||M[Dog]==3)return {{},0,false,false,true};
        double t=FMath::Clamp((f-.012)/2.27,.0,1.);
        V P=Quad(Control+V(8,93,-20.),V(1250,2875,1507),Enter+V(56,24,0),t);
        P.Z+=205.*FMath::Abs(Wave(3.*UE_PI*t));
        double j=Inter(f,2.92,3.61);
        P=Quad(P,V(1606,3986,2080),GlassAt(.11,.76,4.),j);
        return {P,t>.96?59.:87.,t>.96&&f<2.61,j>.01||(t>.025&&t<.98),false};
    }
    V Wee(1321,1176,1188);
    if(M[Dog]==1)
    {
        double t=Inter(f,0.,.7);
        V Landing=Control+V(8,93,-20.*t);
        return {FMath::Lerp(Wee,Landing,t)+Zed(125.*BlendAt(t)),LerpD(91.,177.,Inter(f,.51,.97)),t>.88,t<.95,false};
    }
    double t=Inter(L[ToKeys],.091,1.0),u=Inter(L[ToKeys],1.057,1.73);
    V A=FMath::Lerp(Mark0,V(1063,872,1112),t)+Zed(15*BlendAt(t));
    A=FMath::Lerp(A,Wee,u)+Zed(136.*BlendAt(u));
    return {A,LerpD(-111.,-284.,Inter(L[ToKeys],0.,.24)),t<.005||(t>.99&&u<.01)||u>.95,u>.09&&u<.97,false};
}
}
void CastPup(Book& B,bool Build)
{
    auto& S=B.S;const auto& N=B.N;
    if(Build)Puppy(B);
    auto pose=Playmate(B);
    double now=B.Seconds(),dt=ReadTime(S,"PupTime",now,Build);
    bool Ghost=!S.Times.FindRef("Arrival")||pose.Inside;
    S.Hide("Butter",Ghost);
    if(Ghost){Param(S.InkPass,"Puppy",V(-9999.));S.Times.Remove("PupTime");return;}
    auto Aim=pose.P;
    V old(S.Times.FindRef("Pprev0"),S.Times.FindRef("Pprev1"),S.Times.FindRef("Pprev2"));
    double v=dt<.00001?0.:FMath::Min(550.,V::Dist(Aim,old)/dt);
    double pace=FMath::Clamp(v/229.,0.,1.);
    auto& walk=S.Times.FindOrAdd("PStride");
    walk+=dt*FMath::Clamp(v*.066,2.,23.);
    Trace(S,TEXT("Pprev"),Aim,true,1.);
    auto& yaw=S.Times.FindOrAdd("NoseYaw",float(pose.Heading));
    double h=pose.Heading;
    if(pose.Attention&&Gap(B.T.Place,Aim)<1190.)h=(B.T.Place-Aim).Rotation().Yaw;
    if(pace>.08&&B.T.Ground!=26&&!pose.Attention)h=(Aim-old).Rotation().Yaw;
    yaw=dt<=.0001?h:FMath::FixedTurn(yaw,float(h),dt*385.f);
    auto look=FMath::Clamp(DeltaAngle(yaw,h),-33.,33.);
    double t=walk;
    double rising=pose.Leap?FMath::Clamp((Aim.Z-old.Z)*.032/FMath::Max(.004,dt),-17.,22.):.0;
    S.Pose("Butter",Aim,Rot(rising,yaw,0),V(.973));
    S.Pose("Withers",Zed(Wave(4.1*now)*.64+pace*(1.3+1.97*Wave(t*2))),Rot(pace*3.*Wave(t*2.),0,0));
    S.Pose("FlagTail",{},Rot(-9.-8.*Wave(7.*now),32.*Wave((pose.Attention?12.:9.)*now),0));
    auto bark=N.Mark[Dog]==2&&N.Slider[DogTime]>2.46&&N.Slider[DogTime]<2.82;
    double face=pose.Attention?FMath::Clamp(36.-Gap(B.T.Place,Aim)*.056,5.,28.):-1.;
    S.Pose("Quince",Zed(pace*Wave(t*2.-1.)*1.38),Rot(face+Wave(4.48*now)*1.9+bark*13,look+3.*Wave(2.*now),pose.Attention?7.*Wave(now*2.3):0.));
    S.Pose("Snout",{},Rot(-6.2-1.8*Wave(14.*now)-bark*8.,0,0));
    double blink=FMath::Fmod(now+.23,3.31);
    S.Pose("ButterEyes",{},Rot::ZeroRotator,{1.,1.,1.-.977*BlendAt(blink/.17)});
    for(int s:{-1,1})S.Pose(Id(TEXT("PuppyEar"),s+1),{},Rot(-8.+pace*17.*Wave(t*2.-.74),0,
               s*(4.+pace*(14.+8.*Wave(t*2-.3))+(pose.Leap?23.:0.))));
    for(int i=0;i<4;i++)
    {
        double q=t+((i==1||i==2)?UE_PI:0.);
        double lift=FMath::Max(0.,double(Wave(q)));
        double pitch=pose.Leap?(i<2?42.:-31.):pace*24.*FMath::Cos(q);
        S.Pose(Id(TEXT("PuppyStep"),i),Zed(lift*pace*10.+(pose.Leap?0.:-30.*(1.-FMath::Cos(FMath::DegreesToRadians(pitch))))),Rot(pitch,0.,0.));
    }
    Param(S.InkPass,"Puppy",Aim);
}
}
