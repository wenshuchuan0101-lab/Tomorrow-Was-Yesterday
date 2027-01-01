#include "ShiftCoinCraft.h"
namespace Notebook::Late
{
void Craft::Ellipse(V O,V D,uint32 Hue,float Material,int Pieces,int Rows)
{
    // An ellipsoid has a known normal even on its polar cap. Smooth fur
    // and glazed ceramic without rounding any of the paper creases.
    int i=Vert.Num();
    Joinery::Ellipse(O,D,Hue,Material,Pieces,Rows);
    if(Material==Skyline||Material==GoldGlow)return;
    const V Div(1./FMath::Max(.001,D.X*D.X),1./FMath::Max(.001,D.Y*D.Y),1./FMath::Max(.001,D.Z*D.Z));
    for(;i<Vert.Num();++i)
    {
        V normal=(Frame.InverseTransformPosition(Vert[i])-O)*Div;
        Norm[i]=Frame.TransformVectorNoScale(normal.GetSafeNormal(.0000000000001,V::UpVector));
    }
}
void Craft::Trim(V O,V D,double K,double R,uint32 Hue,float Material)
{
    const double a=D.X*.5,b=D.Y*.5;
    K=FMath::Clamp(K,.01,FMath::Min(a,b));
    V Last=V::ZeroVector,FirstEdge=V::ZeroVector;
    for(int i=0;i<4;i++)
    {
        auto P=O+V((i==0||i==3)?a-K:K-a,i<2?b-K:K-b,0);
        for(int j=0;j<=6;++j)
        {
            auto Point=P+Radial(UE_HALF_PI*(i+j/6.))*K;
            if(i||j)Tube(Last,Point,R,R,Hue,Material,7,false);else FirstEdge=Point;
            Last=Point;
        }
    }
    Tube(Last,FirstEdge,R,R,Hue,Material,7,false);
}
void Craft::Spin(V O,std::initializer_list<V2> Sec,uint32 Hue,float Material,int Count)
{
    if(Sec.size()<2)return;
    for(size_t j=1;j<Sec.size();++j)
    {
        const V2& A=Sec.begin()[j-1];const V2& B=Sec.begin()[j];
        auto Smooth=[&](size_t k)
        {
            V2 v=(B-A).GetSafeNormal();
            if(k==0||k+1==Sec.size())return v;
            V2 p=(Sec.begin()[k]-Sec.begin()[k-1]).GetSafeNormal();
            V2 n=(Sec.begin()[k+1]-Sec.begin()[k]).GetSafeNormal();
            return p.Dot(n)>.54?(p+n).GetSafeNormal():v;
        };
        auto na=Smooth(j-1),nb=Smooth(j);
        auto Normal=[&](V2 s,V P){return Frame.TransformVectorNoScale(P*s.Y-Zed(s.X));};
        for(int i=0;i<Count;i++)
        {
            V p=Radial(UE_TWO_PI*i/Count),n=Radial(UE_TWO_PI*(i+1)/Count);
            const int I=Vert.Num();
            Face(O+p*A.X+Zed(A.Y),O+n*A.X+Zed(A.Y),O+n*B.X+Zed(B.Y),O+p*B.X+Zed(B.Y),Hue,0,1,Material);
            Norm[I]=Normal(na,p);Norm[I+1]=Normal(na,n);Norm[I+2]=Normal(nb,n);Norm[I+3]=Normal(nb,p);
        }
    }
}
void Craft::Capsule(V A,V B,double R,uint32 Tone,float Material)
{
    Tube(A,B,R,R,Tone,Material);
    Ellipse(A,V(R*2.),Tone,Material,10,6);
    Ellipse(B,V(R*2.),Tone,Material,10,6);
}
void Craft::Daisy(V P,double R,uint32 Tone)
{
    auto Old=Frame;
    for(int i=0;i<7;++i)
    {
        double t=i*UE_TWO_PI/7.;
        Frame=FTransform(Rot(6,i*(360./7),0),P+Radial(t)*R*.59)*Old;
        Ellipse({},V(1.02,.46,.129)*R,Tone,Ceramic,12,6);
    }
    Frame=Old;
    Ellipse(P+Zed(.082*R),V(.54,.54,.28)*R,Star,BrassEdge);
}
void Craft::Blade(V A,V Z,double Width,double Arch,uint32 Tone,double Tilt,int Steps,bool Lines)
{
    V unit=(Z-A).GetSafeNormal(.001,V::ForwardVector);
    V left=(V::UpVector^unit).GetSafeNormal(.001,V::RightVector).RotateAngleAxis(Tilt,unit);
    V normal=(unit^left).GetSafeNormal();
    auto Point=[&](double t,double f)
    {
        const double rad=FMath::Max(.0001,double(Wave(t*UE_PI)));
        double w=FMath::Pow(rad,.637)*Width*(1.342-.69*t)*.516;
        const double tip=Width*(1.-Inter(t,.04,.407))*FMath::Pow(FMath::Abs(f),1.57)*rad*.47;
        return FMath::Lerp(A,Z,t)+Zed(rad*Arch)+left*(w*(f+.05*Wave(t*4.2)))-unit*tip+
            normal*(w*(FMath::Abs(f)*.067-f*f*.218+.048*Wave(t*10.+.6*f)*f));
    };
    for(int i=0;i<Steps;i++)
    {
        const double u=double(i)/Steps,v=double(i+1)/Steps;
        for(int j=0;j<6;++j)
        {
            double l=j/3.-1.,r=(j+1)/3.-1.;
            uint32 hue=Mix(Tone,0xd2df4a,.05f+.095f*float(u)+.10f*float(j<3));
            int c=Vert.Num();
            Face(Point(u,l),Point(v,l),Point(v,r),Point(u,r),hue,0,1,Veins);
            auto N=[&](double t,double d)
            {
                t=FMath::Clamp(t,.015,.985);
                V length=Point(t+.008,d)-Point(t-.008,d);
                V breadth0=Point(t,d+.04)-Point(t,d-.04);
                return Frame.TransformVectorNoScale((length^breadth0).GetSafeNormal(.00001,normal));
            };
            Norm[c]=N(u,l);Norm[c+1]=N(v,l);Norm[c+2]=N(v,r);Norm[c+3]=N(u,r);
        }
        if(!Lines)continue;
        const double radius=Width*.014;
        Tube(Point(u,0),Point(v,0),radius*(1.-u),radius*(1.-v),0xbad85b,Veins,6,false);
        if((i%2)==0&&v<.91&&u>.03)
            for(double s:{-1.,1.})
            {
                V A0=Point(u,0),B=Point(u+.093,.43*s),C=Point(u+.161,.85*s);
                Tube(A0,B,radius*.45,radius*.34,0xa1c34f,Veins,5,false);
                Tube(B,C,radius*.34,.04,0xa1c34f,Veins,5,false);
            }
    }
}
void Craft::Vine(V A,V B,V C,V D,double R,int Count,uint32 Hue,double Scale0)
{
    Cable(A,B,C,D,R,Hue,FMath::Max(14,Count*3),Veins);
    for(int i=0;i<Count;++i)
    {
        double u=(i+.64)/(Count+.06);
        auto origin=Curve(A,B,C,D,u);
        double sz=(.62+.33*FMath::Abs(Wave(i*79.76))+u*.23)*Scale0;
        V Fold=Radial(i*2.34+1.2)*sz;
        auto H=origin+Fold*45.+Zed(sz*(17+24*Wave(i*2.76)));
        Cable(origin,origin+Fold*11.,H-Zed(9.),H,sz*3.2,0x879738,5,Veins);
        auto tint=Mix(0x205e4e,0x97bb33,.23f+.22f*Wave(i*6.61)+.36f*u);
        Blade(H,H+Fold*(72.+67*FMath::Abs(Wave(2.4*i)))-Zed((130.+47.*Wave(i*2.1))*sz),
              sz*(114.+32*Wave(i*5.3)),sz*40.,tint,32.*Wave(i),8,Scale0>.92&&Count<15);
    }
}
void Craft::Stack(V BookTop,V D,uint32 Tone,int Seed)
{
    // Continuous bookcloth wraps the spine, a small lip of board overhangs
    // the warm uncut edges. The ribbons never cross a playable landing.
    double t=FMath::Clamp(D.Z*.096,6.,19.);
    double half=D.Z*.5;
    V O=BookTop-Zed(half);
    Round(O,D-V(32.,24.,14.),17,0xead4ad,4,Pulp);
    for(int j=0;j<7;++j)
    {
        double k=.165+.105*j+.033*Wave(Seed*23+j);
        auto C=j%3==1?0xdcb990:0xf8e4be;
        Round(BookTop-Zed(D.Z*k),V(D.X-30.,D.Y-22.,1.7),14,C,.5,Pulp,2);
    }
    for(double s:{-1.,1.})
    {
        auto P=O+Zed((half-t*.5)*s);
        Round(P,V(D.X,D.Y,t),13,Tone,t*.26,Linen);
        if(s>0)Trim(P+Zed(t*.509),D-V(45,48,0),12,1.62,Mix(Tone,0xffd588,.52f),BrassEdge);
    }
    V BindingEdge=O+Side(D.Y*.5-8.);
    Round(BindingEdge,V(D.X,22,D.Z),9,Tone,6,Linen);
    // Section-sewn spine with curved shoulders and gilded tooling. All
    // embellishment sits on the binding, away from the playable top.
    auto Felt=[&](double x,double angle,double rise=0.)
    {
        return BindingEdge+V(x,11.+(23.+rise)*FMath::Cos(angle),half*FMath::Sin(angle));
    };
    for(int k=-12;k<12;k++)
    {
        double u=UE_HALF_PI*k/12.,v=UE_HALF_PI*(k+1.)/12.;
        double a=D.X*.5-3.;
        uint32 base=Mix(Tone,0x12171b,.13f*float(FMath::Abs(u)));
        auto I=Vert.Num();
        Face(Felt(-a,u),Felt(a,u),Felt(a,v),Felt(-a,v),base,0,1,Linen);
        auto N=[&](double y)
        {return Frame.TransformVectorNoScale(V(0,half*FMath::Cos(y),23.*FMath::Sin(y)).GetSafeNormal());};
        Norm[I]=Norm[I+1]=N(u);Norm[I+2]=Norm[I+3]=N(v);
        for(double sg:{-1.,1.})
        {
            Triangle(BindingEdge+U(sg*a),Felt(sg*a,u),Felt(sg*a,v),base,1.,Linen);
            double at=sg*(a-42.);
            if(k>=-8&&k<8)
            {
                Tube(Felt(at,u),Felt(at,v),1.4,1.4,Brass,BrassEdge,5,false);
                Tube(Felt(at-sg*15.,u),Felt(at-sg*15.,v),1.6,1.6,0xf4b966,BrassEdge,5,false);
            }
        }
    }
    for(double a:{-.41,-.37,.37,.41})
    {
        double x=D.X*a;
        for(int i=-8;i<8;i++)
        {
            double u=UE_HALF_PI*i/8.,v=UE_HALF_PI*(i+1.)/8.;
            Tube(Felt(x,u),Felt(x,v),4.6,4.6,Mix(Tone,0xffc681,.53f),Alloy,6,false);
        }
    }
    double foil=FMath::Min(100.,.19*D.X);
    if(Seed%3)
    {
        for(double sg:{-1.,1.})
            Tube(Felt(-.312*D.X,.725*sg),Felt(.312*D.X,.725*sg),1.63,1.63,Brass,BrassEdge,5);
        for(int j=0;j<4;j++)
        {
            auto P=[&](int k,double u)
            {double t=k*.5*UE_PI;return Felt(foil*u*FMath::Sin(t),.43*u*FMath::Cos(t),1.);};
            Tube(P(j,1.),P(j+1,1.),3.1,3.1,0xf6cd86,BrassEdge,6);
            Tube(P(j,.57),P(j+1,.57),1.7,1.7,0xd79b5a,BrassEdge,5);
        }
        Ellipse(Felt(0.,0.,1.),V(17.,6.,17.),Pearl,Alloy,9,5);
    }
    if(Seed%2==0)
    {
        V A=O+V(-D.X*.5+15,D.Y*.24,2);
        Face(A-Side(20),A+Side(20),A+V(-65,20,-8),A+V(-65,-20,-8),Brick,0,1,Silk);
        Face(A+V(-65,-20,-8),A+V(-65,20,-8),A+V(-78,18,-86),A+V(-78,-21,-69),Brick,0,1,Silk);
    }
}
void Craft::AirFinish(AShiftScenery& S,FName Name,USceneComponent* Root,V P,Rot R)
{
    Finish(S,Name,Root,P,R);
    if(auto* C=S.Parts.FindRef(Name).Get())C->ComponentTags.AddUnique("NoPencilShadow");
}
void Craft::Glass(V A,V B,V C,V D,double L,double T,double R,double H)
{
    auto i=Vert.Num();Face(A,B,C,D,Pure);
    Print[i]={L,T};Print[i+1]={R,T};Print[i+2]={R,H};Print[i+3]={L,H};
}
UMaterialInstanceDynamic* Craft::Glaze(AShiftScenery& S,FName Name,V P,Rot R,bool Monitor0,USceneComponent* Root)
{
    AirFinish(S,Name,Root,P,R);
    auto* Face0=Cast<UPrimitiveComponent>(S.Parts.FindRef(Name).Get());
    if(!Face0)return nullptr;
    auto* Base=LoadObject<UMaterialInterface>(nullptr,Monitor0?TEXT("/Game/NightShift/LateCoin/M_Folio.M_Folio"):TEXT("/Game/NightShift/LateCoin/M_Silk.M_Silk"));
    if(!Base)return nullptr;
#if WITH_EDITOR
    if(Base->IsCompiling())Base->EnsureIsComplete();
#endif
    auto* MID=UMaterialInstanceDynamic::Create(Base,S.EchoRoot);
    Face0->SetMaterial(0,MID);
    return MID;
}
UMaterialInstanceDynamic* Craft::Glow(AShiftScenery& S,FName Name,V P,V2 D,uint32 Tint,float Power,float Alpha,USceneComponent* Root)
{
    V L=Side(D.X*.5),H=Zed(D.Y*.5);
    Glass(-L+H,L+H,L-H,-L-H);
    auto* M=Glaze(S,Name,P,Rot::ZeroRotator,false,Root);
    if(M)
    {
        M->SetVectorParameterValue("Tone",Linear(Tint));
        M->SetScalarParameterValue("Strength",Power);M->SetScalarParameterValue("Opacity",Alpha);
        M->SetScalarParameterValue("Style",1.f);
    }
    return M;
}
void Craft::File(V O,V D,uint32 Hue,bool Fold)
{
    double L=D.X*.5,W=D.Y*.5;
    Round(O-Zed(D.Z*.5),D,8,0xf9e4ba,2,Pulp,2);
    Round(O-Zed(D.Z),{D.X+18,D.Y+14,5},8,Hue,1.8,Linen,3);
    Round(O+U(L-49)+Zed(2.),{107,D.Y+9,4},8,Hue,1.9,Linen);
    Round(O+V(L+6,W*.45,-D.Z),{52,D.Y*.4,6},5,Hue,1.8,Linen);
    if(Fold)
    {
        auto A=O+V(-L,-W,4),B=A+Side(D.Y),C=O+V(L-99,W,4),E=O+V(L-99,-W,4);
        Face(A,B,C,E,Hue,0,.98f,Linen);
        Trim(O+V(-49,0,6),D-V(138,36,0),6,1.4,Brass,BrassEdge);
    }
}
}
