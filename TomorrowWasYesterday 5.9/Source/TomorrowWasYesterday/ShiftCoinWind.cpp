#include "ShiftCoinCraft.h"
namespace Notebook::Late
{
namespace
{
void Glider(Book& B)
{
    auto& S=B.S;Craft b;
    for(int s:{-1,1})
    {
        V A(196,0,8),C(-127,s*102.,13),D(-89,0,-45),E(-106,s*14.,0),F(-113,s*11.,-27);
        b.Triangle(A,E,C,s==1?Pearl:0xfff6d8,1,LightSheet);
        b.Triangle(A,D,E,s==1?0xf3d7a7:0xffe4cb,1,Pulp);
        b.Triangle(F,E,D,0xe99861,1,Pulp);
        b.Triangle(A,C,{C.X,C.Y-s*13.,C.Z+24},0xfff0d2,1,LightSheet);
        b.Triangle({-72.,s*48.,8.},{-109.,s*37.,6.},{19.,s*22.,4.},0xffcf7a,1,Pulp);
    }
    b.Finish(S,"Gull");
    auto* R=S.Root("CraneRise",{});
    V A(69.,0,7.),D(-64,0,11),F(-11,0,61),K(-3.,0,-32.);
    for(int s:{-1,1})
    {
        V O(-11.,s*37.,-4.);
        b.Triangle(A,O,K,0xe66035,1,Pulp);
        b.Triangle(O,F,A,0xf5913c,1,Pulp);
        b.Triangle(O,D,K,0xcd4732,1,Pulp);
        b.Triangle(F,D,O,0xf7923f,1,Pulp);
        b.Triangle({22.,s*24.,15.},A,{111.,0.,111.},0xe4543a,1,Pulp);
        b.Triangle({88.,s*5.,80.},{111.,0.,111.},{157.,0.,81.},0xbc3641,1,Pulp);
        b.Triangle(D,{-22.,s*29.,15.},{-149.,0.,85.},0xffc35c,1,Pulp);
    }
    b.Finish(S,"PaperPlume",R);
    for(int s:{-1,1})
    {
        V P(-38.,s*177.,43.);
        b.Triangle(A-U(14.),D,P,s==1?0xe65f33:0xf6973f,1,Pulp);
        b.Triangle(A-U(14.),{46.,s*66.,7.},P,0xffbe4c,1,Pulp);
        b.Triangle(D,{-76.,s*61.,1.},P,0xf58236,1,Pulp);
        b.Triangle({31.,s*66.,8.},{-17.,s*80.,14.},P,0xfcbc49,1,Pulp);
        b.Finish(S,Id(TEXT("PaperWing"),s+1),R,Side(s*18.));
    }
    for(int i=0;i<9;i++)
    {
        double h=22.+i*3.4;
        for(int j=0;j<7;j++)
        {
            auto P=[&](double k,double d){return V(h*(k/3.5-1),h*.582*d,Wave(k*.89)*h*.148);};
            b.Face(P(j,-1),P(j+1,-1),P(j+1,1),P(j,1),i==3?0xffbc69:Pearl,0,1,Pulp);
        }
        b.Finish(S,Id(TEXT("FlyLeaf"),i));
    }
}
void Vapors(Book& B)
{
    auto& S=B.S;Craft b;
    for(int j=0;j<5;j++)
    {
        auto P=[&](double u,double k)
        {
            double z=757.*u;
            double a=j*2.319+u*(6+j*.86);
            return V(79.*Wave(a*.87),78.*Wave(a)+k*(40.+28.*Wave(3.*u)),z)+V(16.*u,-153.*u*u,0);
        };
        for(int i=0;i<31;i++)
        {
            double u=i/31.,v=(i+1.)/31.;
            b.Glass(P(v,-1),P(v,1),P(u,1),P(u,-1),0.,1.-v,1.,1.-u);
        }
        if(auto* I=b.Glaze(S,Id(TEXT("Vapor"),j),Mug,Rot::ZeroRotator,false))
        {
            I->SetVectorParameterValue("Tone",Linear(0xffefd4));
            I->SetScalarParameterValue("Strength",1.98f);I->SetScalarParameterValue("Opacity",j==2?.53f:.34f);
            I->SetScalarParameterValue("Style",0.f);
        }
    }
    for(int j=0;j<14;j++)
    {
        b.Ellipse({},V(j%4==0?11.:5.),0xffefd9,LightSheet,8,5);
        b.AirFinish(S,Id(TEXT("Bubble"),j));
    }
    // Subtle scattering only on the left window. No post-process bloom.
    for(int j=0;j<4;j++)
    {
        double spread=376.+152.*j;
        V O=V(7260.-134*j,-3474.+j*1771.,7210.),L=O+V(-5281,6982.,-7950.);
        V E=V(0.74,.66,0.)*spread;
        b.Glass(O-E,O+E,L+E*1.64,L-E*1.64);
        if(auto* I=b.Glaze(S,Id(TEXT("WindowShaft"),j),{},Rot::ZeroRotator,false))
        {
            I->SetVectorParameterValue("Tone",Linear(0xffe6ac));
            I->SetScalarParameterValue("Strength",1.56f);I->SetScalarParameterValue("Opacity",.086f);
            I->SetScalarParameterValue("Style",3.f);
        }
    }
}
}
void PaperSky(Book& B,bool Build)
{
    auto& S=B.S;const auto& M=B.N.Mark;const auto& L=B.N.Slider;
    if(Build)Glider(B);
    const double now=B.Seconds(),t=L[PageTime];
    const bool Opening=M[Prologue]&&t>2.28&&t<6.07;
    const bool CloseOut=M[Ferry]&&L[Sail]>.343&&L[Sail]<.782;
    S.Hide("Gull",!Opening&&!CloseOut);
    if(Opening||CloseOut)
    {
        double u=Opening?Inter(t,2.365,5.49):Inter(L[Sail],.343,.782);
        auto P=[&](double v)
        {
            return Opening?Curve({628.,-1685,1508.},{326.,192.,1232},{1351.,785.,1695.},{155.,4918.,2110.},v):
            Curve({6452,4542,4170},{5251,3741,3977},{4985,1741,4085},{4537,80,4195},v);
        };
        auto R=(P(u+.001)-P(u)).Rotation();
        R.Roll=Wave(u*9)*24.;
        S.Pose("Gull",P(u),R,V(Opening?.81:.44));
    }
    const bool Rise=M[Air]==1;
    bool AcrossStream=M[Ferry]&&L[Sail]>.05&&L[Sail]<.8;
    bool Here=M[Dog]==2&&L[DogTime]>.04&&L[DogTime]<2.29&&M[Portal]<Reading;
    S.Hide("CraneRise",!Rise&&!Here&&!AcrossStream);
    if(Rise||Here||AcrossStream)
    {
        double u=Rise?Inter(L[WindTime],0.,2.15):Here?Inter(L[DogTime],.04,2.28):Inter(L[Sail],.05,.8);
        auto P=[&](double v)
        {
            if(Rise)return Curve({3046.,2385.,2122.},{2924.,1430.,2385.},{2973.,753.,2615.},{2749.,-420.,3521.},v);
            if(Here)return Curve({2075,1631,1640},{2096,3742,1374},{1736,2960,1760},{848,4645,2682},v);
            return Curve({5205,801,4070},{5110,1843,3940},{5552,3228,4384},{7077,5682,5276},v);
        };
        const auto bank=(P(u+.001)-P(u)).Rotation()+Rot(0,0,Wave(7.8*u)*17.);
        S.Pose("CraneRise",P(u),bank,V((Rise?.66:Here?.8:1.)*(.64+.18*BlendAt(u))*Inter(u,0.,.07)*(1.-Inter(u,.94,.999))));
        for(int s:{-1,1})S.Pose(Id(TEXT("PaperWing"),s+1),{},Rot(0,0,s*(19.*Wave(now*9.1)-9.)));
    }
    for(int j=0;j<9;j++)
    {
        bool FirstPass=j<5;
        bool Visible=FirstPass?(Opening&&t>=2.46+.29*j&&t<4.88+.29*j):Rise;
        auto k=Id(TEXT("FlyLeaf"),j);S.Hide(k,!Visible);
        if(!Visible)continue;
        double u=FirstPass?Inter(t,2.46+j*.29,4.88+j*.29):Inter(L[WindTime],0.,2.15);
        V A=FirstPass?V(176.+j*117.,-378.,1210.):Mug+About(j*2.3,147.,17.);
        V P=FirstPass?A+V(u*1905.,1265.*u+j*88.,u*970.+146.*Wave(j+u*7.)):
            A+V(105.+86*Wave(j+u*9.),-346.*u+(j%2?145.:-129.),791.*u+33.*j);
        S.Pose(k,P,Rot(21*Wave(j+u*8),u*262,14.+67.*Wave(j+13*u)),V(.07+1.4*BlendAt(u)));
    }
}
void WakeCloud(Book& B,bool Build)
{
    if(Build)Vapors(B);
    auto& S=B.S;double t=B.Seconds();
    for(int j=0;j<5;j++)
    {
        auto k=Id(TEXT("Vapor"),j);
        double part=B.N.Mark[Air]==1?BlendAt(B.N.Slider[WindTime]/2.15):0.;
        if(auto* I=DyeOf(S,k))
        {
            I->SetScalarParameterValue("TimeInk",t+j*.14);
            I->SetScalarParameterValue("Opacity",(j==2?.53f:.34f)*(1.-.51*part));
        }
        S.Pose(k,V(24*Wave(t*.93+j*5.98)+59.*part,28*Wave(t*.86+j*1.6)+(j%2?64.:-59.)*part,2),
            Rot(0,21.*Wave(t*1.3+j),0),V(1,1,.91+.116*Wave(1.9*t+j)));
    }
    for(int j=0;j<14;j++)
    {
        auto k=Id(TEXT("Bubble"),j);
        double a=j*2.236,b=FMath::Fmod(t*(.46+.06*Wave(j))+j*.322,1.);
        S.Pose(k,Mug+About(a+4*b,114+42*Wave(a),616.*b)+Side(-210.*b*b),Rot::ZeroRotator,V(BlendAt(b)+.01));
    }
}
}
