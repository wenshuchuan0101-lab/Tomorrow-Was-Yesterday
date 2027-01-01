#include "ShiftCoinCraft.h"
namespace Notebook::Late
{
namespace
{
void Money(Book& B)
{
    auto& S=B.S;Craft q;
    auto* A=S.Root("Mint",{});
    q.Local({},Rot(90,0,0));
    q.Spin({},{{0,-6.1},{35.,-6.1},{39.,-7.5},{42.,-7.2},{44.,-6.},{44.,6.},{42.,7.2},{39.,7.5},{35.,6.1},{0.,6.1}},0xe88c19,Minted,42);
    for(int s:{-1,1})
    {
        q.Loop(Zed(s*7.5),40.3,1.58,0xffdc76,38,Minted);
        q.Loop(Zed(s*6.8),33.8,.87,0xaf5a11,38,BrassEdge);
        for(int i=0;i<23;i++)
        {
            auto C=Radial(i*UE_TWO_PI/23.);
            q.Tube(C*29.7+Zed(6.*s),C*29.7+Zed(8.*s),1.5,1.25,0xffc738,Minted,6);
            q.Tube(C*43.7-Zed(5.),C*43.7+Zed(5.),1.6,1.6,0xffca52,BrassEdge,6);
        }
        auto Mark=[&](double x,double y){return V(y,x,s*7.6);};
        auto Stroke=[&](V x,V y){q.Capsule(x,y,2.93,0xffd876,Minted);};
        Stroke(Mark(-13,15),Mark(0,3));Stroke(Mark(13,15),Mark(0,3));
        Stroke(Mark(-13,1),Mark(13,1));Stroke(Mark(-11,-7),Mark(11,-7));Stroke(Mark(0,3),Mark(0,-18));
    }
    q.Finish(S,"SisterPay",A);
    for(int i=0;i<4;i++)
    {
        V P=V(0,Wave(UE_HALF_PI*i),FMath::Cos(UE_HALF_PI*i));
        V T=V(0,-P.Z,P.Y);
        q.Triangle({},P*39.,T*6.4,Pearl,1,GoldGlow);
        q.Triangle({},-T*6.4,P*39.,Pearl,1,GoldGlow);
    }
    q.AirFinish(S,"HotSpot");
    q.Glow(S,"Aura",{},V2(289.,289.),0xffb021,2.54f,.52f);
    for(int i=0;i<6;i++)
    {
        q.Ellipse({},V(8.),Lemon,GoldGlow,7,4);
        q.AirFinish(S,Id(TEXT("Cents"),i));
    }
}
}
V Reward(const Book& B)
{
    const auto& N=B.N;const auto& M=N.Mark;const auto& L=N.Slider;
    const auto& T=B.T;
    int goal=GoalId(B);
    if(!M[Prologue])return {903,491,1143};
    if(M[Paid])return Envelope+Zed(52.);
    if(M[Ferry]||T.Ground==27)
    {
        if(L[Sail]<.93)
        {
            double a=Inter(L[Sail],.0,.91);
            return FMath::Lerp(Course(FMath::Min(1.,.216+ArcTime(L[Sail]))),Envelope,Inter(a,.92,1.))+Zed(103.+32.*Wave(B.Seconds()*4.));
        }
        return Envelope+Zed(54.);
    }
    if(M[Portal]==Reading||M[Portal]==ComingOut)return MouseAt+V(-63,-51,61);
    if(M[Portal]==Diving)return FMath::Lerp(GlassAt(.215,.687,77),MouseAt+V(-63,-51,61),Inter(L[PortalTime],0.,.72));
    if(goal==2)return V(933,598,1153);
    if(goal==11)return GlassAt(.231,.81,87);
    if(goal==21&&T.Ground==21)return V(3145,477,2750.);
    if(goal==25&&L[Hoist]<.94)return V(4617,342,3627);
    if(goal==7&&L[PasteTime]<.94)return V(1086,2701,1569.);
    if(goal==12)return V(2860,2271,1648.);
    if(goal==18&&M[Air]==1)
    {
        double w=Inter(L[WindTime],0.,1.64);
        return FMath::Lerp(Mug,V(2900,1051,2480),w)+Zed(139.);
    }
    if(auto* P=B.Deck(goal))return P->At+Zed(62);
    return T.Place+V(160.,112.,90.);
}
void CoinShot(Book& B,bool Build)
{
    auto& S=B.S;auto& N=B.N;auto& T=B.T;
    if(Build)Money(B);
    double now=B.Seconds();
    double dt=ReadTime(S,"MintTick",now,Build);
    bool Dream=S.Times.FindRef("Arrival")>.5;
    bool Paid=N.Mark[Late::Paid]>0;
    double endT=Paid?N.Slider[PaidTime]:0.;
    V Dest=Reward(B);
    bool Snap=Build||dt<=.00001||T.Pause>0||!Dream;
    int goal=GoalId(B);auto& prior=S.Times.FindOrAdd("CoinPin",goal);
    if(prior!=goal)
    {
        S.Times.Add("CoinT",now);prior=goal;
    }
    const double hop=Inter(now-S.Times.FindRef("CoinT"),0.,.66);
    auto p=Trace(S,TEXT("Copper"),Dest,Snap,1.-FMath::Exp(-6.73*dt));
    p.Z+=86.*BlendAt(hop)+.5+5.9*Wave(now*5.21);
    double c=Inter(endT,.355,1.44);
    if(Paid)
    {
        V Hand=T.Place+Rot(0,T.Yaw,0).RotateVector({39.,0.,38.});
        if(auto* actor=S.Performers.FindRef("LittleSister").Get())
        {
            if(actor->GetBoneIndex("hand_L")>=0&&actor->GetBoneIndex("hand_R")>=0)
                {
                    V centre=(actor->GetSocketTransform("hand_L",RTS_Component).GetLocation()+actor->GetSocketTransform("hand_R",RTS_Component).GetLocation())*.5;
                    V grip=V(8.,0.,LerpD(4.,10.5,Inter(endT,1.64,2.74)));
                    Hand=actor->GetRelativeTransform().TransformPosition(centre+grip);
                }
        }
        p=Quad(Envelope+Zed(57.),FMath::Lerp(Hand,Envelope,.49)+Zed(53.),Hand,c);
    }
    V view0=(p-T.Track).GetSafeNormal();
    Rot Look=view0.Rotation();
    const double scale=LerpD(.925,.241,c);
    double turn=23.*Wave(now*3.)+360.*hop;
    if(N.Mark[Ferry]||Paid)turn=(1.-c)*34.*Wave(now*2.)+360.*c;
    S.Pose("Mint",p,Rot(14.*Wave(now*2.+.36),Look.Yaw+turn,12.*Wave(now*3.1)),V(scale));
    S.Hide("Mint",!Dream||endT>3.89);
    double blink=BlendAt(FMath::Fmod(now*1.29,.97)/.471);
    S.Pose("HotSpot",p+Look.RotateVector(V(-18.,18.,34.)*scale),Look+Rot(0.,0.,13.+16.*Wave(now)),
        V(FMath::Max(.011,scale*(.23+.49*blink)+.44*BlendAt(c))));
    S.Hide("HotSpot",!Dream||endT>1.13);
    S.Pose("Aura",p-view0*(34.*scale),Look,V((1.24+.14*blink)*scale+BlendAt(c)*.29));
    S.Hide("Aura",!Dream||endT>3.89);
    for(int i=0;i<6;i++)
    {
        double t=FMath::Fmod(now*1.33+i*.17,1.);
        V r=p+About(now*1.61+UE_TWO_PI*i/6.,(1.-t)*47.+31.,t*88.-36.);
        if(Paid)r=p+Radial(i*UE_TWO_PI/6.)*98.*c+Zed(c*(77.+23.*Wave(i*2.)));
        auto k=Id(TEXT("Cents"),i);
        S.Pose(k,r,Rot::ZeroRotator,V(.682*BlendAt(t)+.011+1.12*BlendAt(c)));
        S.Hide(k,!Dream||endT>1.45);
    }
}
}
