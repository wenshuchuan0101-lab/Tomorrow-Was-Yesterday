#include "ShiftCoinCraft.h"
namespace Notebook::Late
{
namespace
{
struct Cap {int DeckId; const char* Letter; uint32 Hue;};
constexpr Cap KeyList[]={
    {33,"A",0x658e92},{3,"S",Pearl},{34,"W",0xa1c6b7},{4,"D",Celadon},{5,"C",Pearl},
    {6,"V",Pearl},{31,"Ctrl",Petrol},{8,"Delete",0xca5349},{9,"",0x598786},{10,"",Pearl}
};
void Glyph(Craft& b,V O,char c,double h,uint32 Hue)
{
    auto Dot=[&](V2 p){return O+V(.5-p.Y,(p.X-.5)*.742,0)*h;};
    auto Pen=[&](std::initializer_list<V2> d)
    {
        V P=Dot(*d.begin());
        for(auto point=d.begin()+1;point!=d.end();++point)
        {
            V Q=Dot(*point);V N=((Q-P)^V::UpVector).GetSafeNormal()*.067*h;
            b.Face(P+N,P-N,Q-N,Q+N,Hue,0,1,Pupil);
            P=Q;
        }
        for(auto p:d)b.Tube(Dot(p)-Zed(.14),Dot(p)+Zed(.08),h*.067,h*.067,Hue,Pupil,9);
    };
    switch(c)
    {
        case 'W':Pen({{0,0},{.24,1},{.505,.39},{.76,1},{1,0}});break;
        case 'A':Pen({{.0,1},{.5,0},{1,1}});Pen({{.15,.73},{.85,.73}});break;
        case 'S':Pen({{.926,.14},{.75,.016},{.27,.016},{.087,.15},{.087,.321},{.329,.465},{.73,.54},{.948,.69},{.926,.843},{.715,1.},{.19,1.},{.05,.882}});break;
        case 'D':Pen({{.1,0},{.1,1},{.56,1},{.88,.838},{.96,.663},{.96,.325},{.84,.15},{.56,0},{.1,0}});break;
        case 'C':Pen({{.923,.14},{.742,.016},{.32,.016},{.12,.16},{.01,.44},{.05,.71},{.23,.933},{.445,1.},{.78,.964},{.98,.82}});break;
        case 'V':Pen({{.0,0},{.5,1},{1,0}});break;
        case 't':Pen({{.39,.04},{.39,.86},{.615,.973},{.805,.948}});Pen({{.1,.33},{.84,.33}});break;
        case 'r':Pen({{.2,1},{.2,.33}});Pen({{.204,.55},{.542,.33},{.845,.332}});break;
        case 'l':Pen({{.42,0},{.42,1}});break;
        case 'e':Pen({{.09,.644},{.93,.644},{.79,.42},{.548,.323},{.206,.402},{.09,.62},{.206,.867},{.52,.989},{.9,.9}});break;
        default:break;
    }
}
void KeyCap(Craft& b,Book& B,const Cap& K)
{
    auto& S=B.S;
    const Spine* H=B.Deck(K.DeckId);if(!H)return;
    const int i=K.DeckId;
    const V D=H->Span;
    const uint32 hue=K.Hue;
    // The inset die, travel collar and chamfer all move with the same pivot.
    double w=FMath::Min(117.,D.Z*.69);
    V A(D.X-13,D.Y-13,0);
    b.Round(-Zed(w*.5+8),A+V(16,15,w-16.),31,Mix(hue,Iron,.13f),19,Keys,5);
    b.Round(-Zed(22),A+Zed(44),27,hue,12,Keys,6);
    b.Round(-Zed((w+D.Z)*.5),D*V(.691,.72,0)+Zed(D.Z-w+20),20,0x213f50,7,Keys,3);
    b.Trim(-Zed(w-9),A+V(16,15,0),31,2.7,0xe3bc76,BrassEdge);
    int n=0;while(K.Letter[n])n++;
    double ht=n>1?FMath::Min(94.,(D.Y-57.)/(n*.931)):86.;
    for(int k=0;k<n;k++)
        Glyph(b,{0,(k+.5-.5*n)*.935*ht,1.1},K.Letter[k],ht,i==31||i==8||i==33?Pearl:0x245667);
    if(i==33||i==34||i==4||i==3)
    {
        auto dir=i==33?-Side(1.):i==34?U(1.):i==3?-U(1.):Side(1.);
        auto Right=V::UpVector^dir;
        V tip=dir*(i==33?82.:101.)+Zed(1.);
        uint32 m=i==33?0xf5d497:0x53817a;
        b.Triangle(tip,tip-dir*19.+Right*16.,tip-dir*19.-Right*16.,m,1,Pupil);
    }
    if(i==9||i==10)
    {
        // A blank ivory key with embossed pawmarks is the dog's only cue.
        for(int j=0;j<2;j++)
        {
            double f=j?1.:-1.;
            // The last print is on the actual take-off patch. The pair on
            // the far key starts at the corresponding landing area.
            V O(24*f,(i==9?76.:-71.)+39.*f,.7);uint32 ink0=i==9?0xc3d7bc:0x76ac97;
            b.Ellipse(O,V(37,29,2.4),ink0,Pulp,10,5);
            for(int d=0;d<3;d++)b.Ellipse(O+V((d-1)*15.,27.-5.*FMath::Abs(d-1.),.23),V(10,15,2.1),ink0,Pulp,10,4);
        }
    }
    b.Finish(S,Id(TEXT("Porcelain"),i));
    b.Trim(-Zed(30),A+V(6,6,0),26,3.45,0xffac40,GoldGlow);
    b.AirFinish(S,Id(TEXT("CapLight"),i));
}
void Blocker(Book& B)
{
    Craft b;auto& S=B.S;
    // A tabbed red divider retracts into the slot behind the delete key.
    b.Round({0,0,280},{699,84,562},23,Brick,7,Linen,4);
    b.Round({134,0,554},{263,72,82},18,Brick,9,Linen,6);
    b.Round({-20,-42,276},{598,13,440},6,0xb13f39,4,Linen);
    b.Round({-20,-53,276},{559,11,419},4,0xe4a467,2,Linen);
    b.Round({-20,-60,276},{550,8,412},3,0xc65543,1,Linen);
    for(int i:{-1,1})b.Capsule({-98,-67.,276.+80*i},{58,-67.,276.-80*i},14,Pearl,Pulp);
    b.Finish(S,"MarginStop",nullptr,{1128,3168,1144});
    b.Round({1128,3168,1118},{747,142,86},33,Iron,13,Alloy);
    b.Trim({1128,3168,1159},{725,117,0},24,4,Brass);
    b.Finish(S,"MarginWell");
}
void PastePage(Book& B)
{
    Craft b;
    const V O(211,0,-5.5);
    b.Round(O,{422,257,11},6,0xffe3ae,1.5,Pulp);
    b.Round(O+Zed(3.99),{422,253,3},3,Pearl,.62,Pulp);
    for(int i=0;i<7;i++)b.Block({57.+48*i,0,.62},{1.5,231.,.44},0xd5bd93);
    b.Block({211.,-87.,.61},{414,2,.45},0xc86f5b);
    for(int i=0;i<4;++i)
    {
        double Y=-106.+i*68.;
        b.Tube({2,Y-17,-3},{2,Y+17,-3},10,10,Brass,BrassEdge,9);
    }
    b.Finish(B.S,"Duplicate",nullptr,{1000,2760,1306});
    for(int i=0;i<2;++i)b.Round({-9.+i*18,-13.+i*16,i*4.},{99,71,3},4.5,i?Pearl:0x2f909b,1,Pulp);
    b.Trim({9,3,6},{93,66,0},4,1.83,Star,GoldGlow);
    b.AirFinish(B.S,"CarbonCopy");
}
}
void WriteKeys(Book& B)
{
    auto& S=B.S;Craft b;
    b.Round({1114,2230,1009},{1116,3040,109},103,0x305766,26,Linen,7);
    b.Round({1114,2230,1036},{1100,3021,71},90,0xeac49e,22,Keys,7);
    b.Trim({1114,2230,1065},{1073,2994,0},84,6.,Brass,BrassEdge);
    b.Round({1114,2230,1069},{994,2904,26},66,0x343e50,9,Keys,7);
    for(int row:{-1,1})
    {
        double x=row<0?704:1368;
        for(int j=0;j<9;j++)
        {
            if((row>0&&(j==1||j==2||j==3||j==6||j==7))||j==7)continue;
            double z=row<0?1073.:1107.;
            b.Round({x,928.+312*j,z},{row<0?164.:244.,269.,68.},21,
                j%4==1?0xbebfa2:0x607b80,11,Keys,5);
        }
    }
    b.Round({1495,2401,1116},{137,791,78},39,0x3b696b,10,Keys);
    b.Cable({1543,3353,1059},{2010,3440,957},{1890,4550,1030},{1640,4555,1220},14,Petrol,22,Keys);
    b.Finish(S,"PorcelainBed");
    for(const auto& K:KeyList)KeyCap(b,B,K);
    PastePage(B);Blocker(B);
    // Frayed paper on the far side of the last cap. It stops before the
    // monitor; each new sliver is short enough that no invisible jump remains.
    b.Local(Enter,Rot(0,52,0));
    b.Round({-26,0,-8},{265,330,14},3,Pearl,2,Pulp);
    for(int i=0;i<22;++i)
    {
        auto P=[](int k){return V(144.+32.*Wave(k*11.67)+12.*Wave(k*2.52),-165.+15*k,-9.+10.*Wave(1.33*k));};
        V A=V(91.,-165.+15*i,-.7),C=P(i+1),D=P(i);
        b.Face(A,A+Side(15.),C,D,Pearl,0,1,Pulp);
        b.Face(D,C,C-Zed(3),D-Zed(3),0xeac290,0,1,Pulp);
    }
    for(int i=0;i<6;i++)b.Block({-108.+i*36,0,.1},{1.8,281,1.},0xd0c8b6);
    b.Finish(S,"BrokenPaper");
}
void KeysTick(Book& B)
{
    const auto& N=B.N;const auto& M=N.Mark;const auto& L=N.Slider;
    const int goal=GoalId(B);auto& S=B.S;
    for(auto& K:KeyList)
    {
        int i=K.DeckId;
        if(auto h=B.Deck(i))
        {
            S.Pose(Id(TEXT("Porcelain"),i),h->At);
            S.Pose(Id(TEXT("CapLight"),i),h->At);
            bool Bright=M[Prologue]==2&&((goal==i&&i!=33&&i!=3&&i!=4)||(i==31&&M[Dog]==1));
            S.Hide(Id(TEXT("CapLight"),i),!Bright);
        }
    }
    auto R=Ream(N);
    S.Hide("Duplicate",!M[Paste]);S.Pose("Duplicate",{},Rot(81.*(1.-R),-90,0),V(1.,.63+.37*R,1.));
    double t=Ease(L[CopyTime]),fade=1.-Inter(L[PasteTime],.0,.68);
    S.Hide("CarbonCopy",!M[Copy]||fade<.005);
    S.Pose("CarbonCopy",Quad(CKey+Zed(32),CKey+V(115,112,298),VKey+V(84,13,105.+Wave(B.Seconds()*3)*8.),t),
           Rot(6*Wave(UE_PI*t),9.*t,11*Wave(UE_PI*t)),V(FMath::Max(.01,fade*(.41+t*.59))));
    auto Opened=Open(N);
    S.Pose("MarginStop",V(0,0,-561.*Opened),Rot(0.,0.,.83*BlendAt(Opened)),V(1.,1.,1.-Opened*.66));
    S.Hide("MarginStop",Opened>.994);
}
}
