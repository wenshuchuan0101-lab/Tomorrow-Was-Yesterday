#include "ShiftJoinery.h"

namespace ShiftTower
{
void Joinery::Round(V Pos,V Size,double Edge,uint32 Dye,double Bevel,float Material,int Steps)
{
    const double X=Size.X*.5,Y=Size.Y*.5,Z=Size.Z*.5;
    double R=FMath::Clamp(Edge,.001,FMath::Max(.001,FMath::Min(X,Y)-.001));
    Bevel=FMath::Min(Bevel,FMath::Min(Z*.72,R*.75));
    TArray<V,TInlineAllocator<64>> SideA,SideB;
    for(int i=0;i<4;i++)
    {
        const V Corner((i==0||i==3)?X-R:R-X,i<2?Y-R:R-Y,0);
        for(int j=0;j<=Steps;j++)
        {
            const V Axis=Radial((i+double(j)/Steps)*UE_PI*.5);
            SideA.Add(Pos+Corner+Axis*R);SideB.Add(Pos+Corner+Axis*(R-Bevel));
        }
    }
    const V TopFace(0,0,Z),RimFace(0,0,Z-Bevel);
    for(int i=0;i<SideA.Num();i++)
    {
        int j=(i+1)%SideA.Num();
        auto A=SideA[i],B=SideA[j],C=SideB[i],D=SideB[j];
        Face(A-RimFace,B-RimFace,B+RimFace,A+RimFace,Dye,0,.963f,Material);
        if(Bevel>0)
        {
            Face(A+RimFace,B+RimFace,D+TopFace,C+TopFace,Dye,0,1,Material);
            Face(C-TopFace,D-TopFace,B-RimFace,A-RimFace,Dye,0,.91f,Material);
        }
        Triangle(Pos+TopFace,C+TopFace,D+TopFace,Dye,1,Material);
        Triangle(Pos-TopFace,D-TopFace,C-TopFace,Dye,.9f,Material);
    }
}
void Joinery::Cable(V A,V B,V C,V D,double Diameter,uint32 Hue,int Count,float Material)
{
    // Carry the whole section along the cubic. Independent cylinders used to
    // leave triangular slits at each bend, especially when a cord was pulled.
    if(Count<=0 || Diameter<=0)return;
    V P=A;
    V T=(B-A).GetSafeNormal(.000001,(D-A).GetSafeNormal());
    if(T.IsNearlyZero())return;
    V Side0,Up0;T.FindBestAxisVectors(Side0,Up0);
    constexpr int Segments=8;
    V Section[Segments],Next[Segments];
    auto Cross=[&](V Center,V (&Shape)[Segments])
    {
        for(int k=0;k<Segments;k++)
        {
            const double Phase=UE_TWO_PI*k/Segments;
            Shape[k]=Center+Diameter*(FMath::Cos(Phase)*Side0+FMath::Sin(Phase)*Up0);
        }
    };
    Cross(A,Section);
    for(int j=1;j<=Count;j++)
    {
        const double t=double(j)/Count,s=1.-t;
        const V Q=A*(s*s*s)+B*(3*s*s*t)+C*(3*s*t*t)+D*(t*t*t);
        const V Fwd=((B-A)*(s*s)+(C-B)*(2*s*t)+(D-C)*(t*t)).GetSafeNormal(.000001,T);
        const auto Turn=FQuat::FindBetweenNormals(T,Fwd);
        Side0=Turn.RotateVector(Side0);
        Up0=Turn.RotateVector(Up0);
        Cross(Q,Next);
        if(!P.Equals(Q,.001))
            for(int k=0;k<Segments;k++)
            {
                int m=(k+1)%Segments;
                Face(Section[k],Section[m],Next[m],Next[k],Hue,0,1.f,Material);
            }
        for(int k=0;k<Segments;k++)Section[k]=Next[k];
        P=Q;T=Fwd;
    }
}
void Joinery::Handrail(V A,V B,double H,uint32 Hue,int Legs)
{
    Tube(A+Zed(H),B+Zed(H),3.45,3.45,Hue,4,8);
    Tube(A+Zed(H*.62),B+Zed(H*.62),1.3,1.3,Hue,4,6);
    for(int j=0;j<=Legs;j++)
    {
        V P=FMath::Lerp(A,B,double(j)/Legs);
        Tube(P,P+Zed(H),3.68,3.22,Hue,4,8);
        Tube(P,P+Zed(12),7.6,6.7,Sleeve,4,8);
    }
}
void Joinery::InkMark(V P,V Size,int Count,int Seed)
{
    double x=-Size.X*.41;
    for(int i=0;i<Count;i++)
    {
        double end=Size.Y*(.36+.031*((i*7+Seed)%11));
        Block(P+V(x+i*Size.X*.77/Count,-Size.Y*.39+end*.5,0),V(Size.X*.21/Count,end,.35),
            i==0?Storm:i==1?Tin:0xc9bdb1);
    }
}
void Joinery::Stock(V Base,V Size,int Count,int Seed)
{
    FTransform Restore=Frame;
    const double H=Size.Z/Count;
    for(int i=0;i<Count;i++)
    {
        const double Lean=(i+Seed)%3==0?1.65:-.93;
        Frame=FTransform(Rot(0,Lean,0),Base+V(2*Wave(i+Seed),4*Wave(i*.5+Seed),H*i))*Restore;
        bool Folder=i%3==0;
        uint32 Edge=Folder?Paint(Seed+i):i%2?0xceaf99:0xa89186;
        Round(Zed(.055*H),{Size.X+5,Size.Y+6,H*.11},6,Edge,1);
        Block(Zed(.52*H),{Size.X,Size.Y,.82*H},i%2?China:0xeed5b7,0,30,.975f);
        Round(Zed(.961*H),{Size.X+5,Size.Y+6,H*.084},7,Folder?Edge:PageWhite,.7);
        if(Folder)
        {
            Round(V(-Size.X*.23,-Size.Y*.5-9,H*.955),{Size.X*.31,28,H*.072},4,Edge);
            Block({-Size.X*.5-2.8,0,H*.49},{1.8,Size.Y,H},Edge);
            Block({-Size.X*.5-4,Size.Y*.17,H*.52},{1.3,Size.Y*.44,H*.61},China);
            Block({-Size.X*.5-5.2,Size.Y*.09,H*.52},{.8,Size.Y*.18,H*.12},Tin);
        }
        if(i+1==Count)
        {
            InkMark(Zed(H+1.),Size,8,Seed);
            if(Seed%2==0)Clip(V(Size.X*.26,-Size.Y*.41,H+1),1.44,Tin);
        }
    }
    Frame=Restore;
}
void Joinery::Binder(V P,V Size,uint32 Dye,int N)
{
    Round(P+Zed(Size.Z*.52),{Size.X,Size.Y,Size.Z*.96},FMath::Min(9.,Size.X*.09),Dye,1,-1,2);
    double Front=P.X-Size.X*.5;
    const double Y=P.Y-Size.Y*.37;
    Block({Front-1,Y,P.Z+.57*Size.Z},{2,Size.Y*.082,Size.Z*.56},China);
    for(int i=0;i<5;++i)
        Block({Front-3,Y,P.Z+Size.Z*(.76-i*.023)},{2,Size.Y*(i==0?.057:.038),Size.Z*(i==0?.012:.006)},Binding);
    Tube({Front-3.,Y,P.Z+.15*Size.Z},{Front-5.,Y,P.Z+.15*Size.Z},Size.Y*.046,Size.Y*.046,Pin,4);
    Tube({Front-5.,Y,P.Z+.15*Size.Z},{Front-7.,Y,P.Z+.15*Size.Z},Size.Y*.035,Size.Y*.035,Shade,0);
    Block(P+V(6,0,Size.Z+.2),{Size.X*.79,Size.Y*.88,2.6},PageWhite);
    if(N%2)Block(P+V(6,0,Size.Z+2.),{Size.X*.8,Size.Y*.19,1.7},Sun);
}
void Joinery::Wheels(V P,V Size,uint32 Dye)
{
    for(int dx:{-1,1})for(int dy:{-1,1})
    {
        V Center=P+V(dx*Size.X*.395,dy*Size.Y*.38,14);
        Tube(Center,Center+Zed(16),12.5,8.7,Dye,4,10);
        for(double q:{-1.,1.})
        {
            Tube(Center+Side(q*4),Center+Side(q*11),13,13,Shade,4,12);
            Tube(Center+Side(q*11),Center+Side(q*12),7,7,Tin,4,12);
        }
    }
}
void Joinery::Station(V P,V Size,int Style)
{
    auto Restore=Frame;
    Frame=FTransform(Rot(0,0,0),P)*Restore;
    double Half=Size.X*.5,Width=Size.Y,Countertop=Size.Z*.59;
    for(double s:{-1.,1.})
    {
        Round({0,s*Width*.387,Countertop*.51},{Size.X*.91,Width*.217,Countertop*.99},8,Storm,2);
        for(int i=0;i<3;i++)
        {
            const double LevelH=Countertop*.151+i*Countertop*.3;
            Round({-Half*.913,s*Width*.387,LevelH},{15,Width*.186,Countertop*.282},4,i==2?PalePool:Pin,1);
            Round({-Half*.913-8,s*Width*.387,LevelH+7},{5,Width*.082,5},2,Binding);
        }
    }
    Round(Zed(Countertop*.46),{12.,Width*.62,Countertop*.92},2,Style%2?Ocean:Storm);
    Round(Zed(Countertop),{Size.X+5,Width+7,18.},12,China,3.2);
    Round(Zed(Countertop+11),{Size.X,Width+2,4.},10,PageWhite,1.45);
    Round({Half*.24,0,Countertop+15},{107.,Width*.21,6.},6,Storm,2.1);
    Round({Half*.27,0,Countertop+47},{19,29,67},6,Sleeve);
    const double TopZ=Size.Z-Countertop-31;
    V Screen(18.,0,Countertop+TopZ*.51+29.);
    Round(Screen,{17,Width*.333,TopZ},6,Sleeve,2.6);
    Block(Screen-U(9),{2.,Width*.307,TopZ*.887},0x82acae);
    for(int i=0;i<5;i++)
    {
        const double Width0=Width*(i<2?.131:.031*(i+1));
        Block(Screen+V(-11,Width0*.5-Width*.128,TopZ*(.258-i*.126)),{2,Width0,TopZ*.041},i==1?China:Ocean);
    }
    Block({-Half*.47,0,Countertop+17},{53.,Width*.234,7.},Storm);
    for(int i=0;i<3;i++)for(int j=0;j<10;j++)
        Block({-Half*.47-14.+14*i,Width*.021*(4.5-j),Countertop+22.},{12.,Width*.019,6.},i==0?Pin:China);
    V Cup(0,Width*.316,Countertop+13);
    Tube(Cup,Cup+Zed(56),17.8,26,Style%2?Cord:PalePool,4,20);
    Tube(Cup+Zed(54),Cup+Zed(56.3),22,23,Umber,0,20);
    Cable(Cup+Side(15)+Zed(8),Cup+Side(49),Cup+Side(54)+Zed(54),Cup+Side(21)+Zed(43),3.3,Style%2?Cord:PalePool,12);
    Stock({0,-Width*.32,Countertop+14},{115.,123.,Size.Z*.24},3,Style);
    Frame=Restore;
}


void Joinery::Bay(const Barrier& Item,int Colour)
{
    const auto D=Item.Size;
    const double x=D.X*.5,y=D.Y*.5,z=D.Z;
    const auto Restore=Frame;
    if(Item.Type==EType::Stock)Stock(V::ZeroVector,D,9,Colour);
    if(Item.Type==EType::Desk)Station(V::ZeroVector,D,Colour);
    if(Item.Type==EType::Trolley)
    {
        Wheels(V::ZeroVector,D,Storm);
        const uint32 Dye=Colour%2?Storm:Ocean;
        Round(Zed(z*.5),{D.X,D.Y,z-39},21,Dye,6);
        Round({-x*.72,0,z-19},{.46*x,1.78*y,62},10,PageWhite,4);
        Block({-x-3.,0,z*.66},{9,y*1.55,6.1},Shade);
        for(int i=0;i<3;i++)
        {
            const double H=z*(.19+.147*i);
            Round({-x,0,H},{7,y*1.75,32.},3,Pin,.7);
            Block({-x-5,0,H+2},{5,71,8},Binding);
        }
        Round({0,0,z-9},{D.X+9,D.Y+17,16},18,Binding,4);
        Round({0,0,z-3},{D.X-15,D.Y-36,16},18,China,3);
        for(double s:{-1.,1.})Line({-x+38,y*s,z},{x-38,y*s,z},6.,Neon,4);
        Block({-x-2,-y*.52,z-38},{8,81,15},0x14344a);
        for(int i=0;i<4;i++)Line({-x-7,-y*.52-24.+14*i,z-38},{-x-13,-y*.52-24.+14*i,z-38},3.,i==3?Sun:PalePool,5);
        for(int i=0;i<6;i++)
        {
            const double h=-x+16+19*i;
            Block({h,34,z+5.8},{13,125,1.5},i%2?PageWhite:0xd2c7b7);
        }
    }
    if(Item.Type==EType::Roll)
    {
        for(int i=0;i<3;++i)
        {
            const V Start(0,(i-1)*y*.657,0);
            const double Radius=FMath::Min(x*.97,y*.329);
            Tube(Start,Start+Zed(z-4),Radius,Radius,i==1?China:PageWhite,-1,32);
            Tube(Start+Zed(z-4),Start+Zed(z),Radius*.27,Radius*.27,Umber,-1,16);
            for(int j=0;j<3;j++)Loop(Start+Zed(z-4.),Radius*(.44+j*.21),.75,0xc7a887,32);
            for(const double H:{.18,.71})
                Tube(Start+Zed(H*z),Start+Zed(H*z+27),Radius+2,Radius+2,Colour%2?Ocean:Storm,-1,32,false);
        }
    }
    if(Item.Type==EType::Spindle)
    {
        const int N=4;
        for(int i=0;i<N;i++)
        {
            const double Span=D.Y/N;
            auto A=V(0,Span*(i+.5-N*.5),0);
            Binder(A,{D.X*.97,Span*.996,z*(i%2?.94:1.)},Paint(Colour+i/2),i);
        }
    }
    if(Item.Type==EType::Screen)
    {
        for(double j:{-1.,1.})
        {
            V A(0,j*y*.49,0);
            Round(A+Zed(13.),{x*2,y*.75,25},17,Storm,5);
            Round(A+Zed(z*.36),{x*.31,47,z*.68},9,Sleeve);
            Round(A+Zed(z*.598),{x*.26,y*.985,z*.8},9,Binding,3.);
            Block(A+V(-x*.14,0,z*.599),{6,y*.94,z*.70},0x9bacb9);
            for(int i=0;i<8;i++)Block(A+V(-x*.14-5,0,z*(.84-.071*i)),{4,y*(.47+.21*Wave(i*6)),z*.026},i==4?Carnation:Storm);
        }
    }
    if(Item.Type==EType::Clock)
    {
        Round(Zed(z*.49),{D.X*.98,D.Y,z*.98},23,Ocean,6.);
        for(int I=0;I<5;I++)
        {
            const double Y=(I-2)*y*.36;
            Round(V(0,Y,z*.627),{x*1.55,y*.345,z*.82},11,Mix(Pin,PalePool,.3f),2);
            Face(V(-x,Y-y*.16,z*.21),V(-x,Y+y*.16,z*.21),V(-x,Y+y*.16,z*.83),V(-x,Y-y*.16,z*.83),Cotton,30);
        }
    }
    if(Item.Type==EType::Weight)
    {
        Round(Zed(z*.28),{D.X,D.Y,z*.55},28,Binding,8.);
        Round(Zed(z*.54),{D.X+5,D.Y+6,13},12,Sun,3.);
        const double Width=D.Y*.92;
        Stock({9.,0,z*.58},{x*1.64,Width,z*.25},3,Colour);
        Round({x*.735,0,z*.78},{.464*x,Width,z*.43},10,Ocean,3.);
        for(auto s:{-1.,1.})
            Tube({x*.59,y*.77*s,z*.89},{-x*.8,y*.77*s,z*.89},8,8,Pin,4);
        for(int i=0;i<2;i++)
            Tube({-x*.41+i*x*.27,y*.73,z*.89},{-x*.41+i*x*.27,-y*.73,z*.89},10.7,10.7,Storm,4);
        Round(V(-x+11,0,z*.46),{46,Width*.87,19},8,PalePool,5);
        for(int i=0;i<4;i++)
        {
            double X=-x-8;
            Tube({X,-y*.49+i*19,z*.52},{X,-y*.49+i*19,z*.57},6,5.8,i==0?Ember:Neon,5);
        }
    }
    Frame=Restore;
}

void Joinery::Chain(V Base,double Height,double W,uint32 Tone)
{
    // Webbing and stitch line, intentionally thin in silhouette.
    Block(Base+Zed(Height/2.),{W*.077,W,Height},Tone);
    for(double s:{-1.,1.})
        Block(Base+V(-W*.044,s*.437*W,Height*.5),{W*.017,W*.024,Height},Pin);
}
void Joinery::Crest(V P,double Scale,uint32 Hue)
{
    const auto Restore=Frame;
    Frame=FTransform(Rot::ZeroRotator,P,Same(Scale))*Restore;
    for(double s:{-1.,1.})
    {
        V A(0,0,s*13),B(0,41*s,33),C(0,15*s,-9),D(0,24*s,-19);
        Triangle(A,B,C,Hue,1,3);
        Triangle(A,D,V(0,0,8),Hue,1,3);
    }
    Frame=Restore;
}
void Joinery::Namecard(V P,double Width,int I)
{
    auto Restore=Frame;
    Frame=FTransform(Rot::ZeroRotator,P,Same(Width/320.))*Restore;
    Round({0,0,0},{22,320,464},10,PalePool,4);
    Block({-11.,0.,-7.},{3,295,425},China);
    Block({-14.,0.,164.},{4,295,79},I<0?Cord:Ocean);
    Ellipse({-16.,0.,29.},{3.2,137,137},0xf2ceb1,2,24,12);
    Ellipse({-19.,0.,49.},{3.,51,59},Storm,2,21,12);
    Ellipse({-18.,0.,-3.},{3.,104,49},Storm,2,18,12);
    Block({-16.,0.,-85.},{5,201,18},Storm);
    Block({-16.,0.,-117.},{5,131,9},0xb46850);
    for(int i=-15;i<=15;i++)
        Block({-16.,i*6.72,-177.},{3,(i+16)%4<2?4.6:2.1,49},Shade);
    Round({-15,0,205},{13,71,41},6,Tin,2);
    Tube({-24,0,205},{-29,0,205},11,11,Storm,4);
    Frame=Restore;
}
}
