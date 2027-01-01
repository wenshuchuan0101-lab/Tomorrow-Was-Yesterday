#include "ShiftCoinCraft.h"
namespace Notebook::Late
{
namespace
{
void Mouse(Craft& q)
{
    // A swept ceramic shell with a flatter crown, separated buttons and an
    // exposed wheel. The player lands behind the wheel on the arch.
    auto crown=[](double t,double u)
    {
        double y=FMath::Sin(u),width=194.*FMath::Pow(FMath::Max(.02,1.-FMath::Pow(FMath::Abs(t),3.8)),.31);
        double z=-8.-46.*FMath::Pow(FMath::Abs(t),4.)-83.*FMath::Pow(FMath::Abs(y),4.)-(t+.3)*7.;
        return V(t*245,y*width,z+6.);
    };
    for(int x=0;x<32;++x)
    {
        double l=-1.+x/16.,h=l+.0625;
        for(int i=-11;i<11;i++)
        {
            double u=i*UE_HALF_PI/11,v=(i+1)*UE_HALF_PI/11;
            auto a=crown(l,u),b=crown(h,u),c=crown(h,v),d=crown(l,v);
            q.Face(a,b,c,d,x>=20?0x387475:0x255864,0,1,Keys);
            if(i==0&&x>=20)q.Line(a+Zed(1.),b+Zed(1.),2.,0x162f40,Keys);
            if(x==20)q.Line(a,d,2.9,0x152e42,Keys);
            if(x==0)q.Face(a,d,V(d.X,d.Y,-151.),V(a.X,a.Y,-151.),Petrol,0,1,Keys);
            if(x==31)q.Face(b,c,V(c.X,c.Y,-151.),V(b.X,b.Y,-151.),Petrol,0,1,Keys);
        }
        for(int i:{-1,1})
        {
            auto a=crown(l,i*UE_HALF_PI),d=crown(h,i*UE_HALF_PI);
            q.Face(a,d,V(d.X,d.Y,-152.),V(a.X,a.Y,-152.),0x163d4b,0,1,Keys);
            q.Line(a,d,3.3,0xc5ab83,BrassEdge);
        }
    }
    q.Round({0,0,-157},{501,388,45},131,0x143442,16,Linen,9);
    q.Round({154,0,-22},{93,56,29},23,0x142838,6,Matte);
    q.Tube({153,-16,-15},{153,16,-15},29.,29.,0xb1a27a,Alloy,28);
    q.Tube({153,-13,-15},{153,13,-15},32.,32.,0x293546,Linen,28);
}
void ShoreBooks(Book& B)
{
    Craft q;auto& S=B.S;
    q.Local({2490,3340,1174},Rot(0,87,0));
    q.Stack({},{1000,1560,193},0x326568,2);
    q.Local({2540,3290,1322},Rot(0,2,0));
    q.Stack({},{1336,895,148},0xb06148,1);
    q.Local({2804,3260,1463},Rot(0,8,0));
    q.Stack({},{807,839,140},0xe8af5b,4);
    q.Local({});
    // Cut the socket out of the stationery case. The ferrule, the
    // eraser and a thin strip of felt behind them stay visible from above.
    q.Round({2930,3301,1467},{531,607,10},26,0x152f42,3,Keys);
    q.Round({2930,3443,1548},{531,323,151},25,0x216171,11,Linen,6);
    for(int j=0;j<2;++j)
    {
        const double x=j?3077.:2715.;
        const double w=j?236.:101.;
        q.Round({x,3147,1546},{w,303,147},22,0x295a66,8,Linen);
        q.Trim({x,3148,1619.5},{w-16,277,0},18,2.,Brass);
        q.Round({x,3149,1620.5},{w-28,260,6},17,0x3c7174,2,Keys,6);
        q.Round({x,3275,1546},{w-8,80,145},9,0x225862,5,Keys);
        if(j)for(int i=0;i<4;i++)
        {
            double xx=x+(i-1.5)*38.;
            q.Round({xx,3148,1623.},{18,115,5},7,0x194859,2,Linen);
        }
    }
    q.Round({2860,3131,1471},{197,273,5},16,0x112638,2,Linen);
    q.Round({2930,3443,1625},{493,280,6},23,0x477975,2,Linen);
    q.Trim({2930,3443,1627},{496,286,0},23,2.2,0xebbd68);
    for(double x:{2745.,3098.})
        q.Tube({x-44.,3306.,1618.},{x+44.,3306.,1618.},8,8,Brass,Alloy,13);
    q.Trim({2930,3301,1470},{525,600,0},31,3.,Brass);
    q.Finish(S,"StaircaseOfNotes");
    Mouse(q);q.Finish(S,"SeaShell",nullptr,MouseAt);
    // Cable trough is a functional bridge between mouse and fulcrum.
    q.Cable({2400,3290,1395},{2554,3290,1485},{2441,3350,1532},{2636,3281,1515},27,0xf8d9a8,15,Linen);
    q.Cable({2636,3281,1515},{3021,3184,1712},{3124,3561,1587},{3112,3681,1302},26,0xffd7a1,20,Linen);
    q.Cable({3112,3681,1302},{3101,3858,1133},{2723,3921,1061},{2048,4437,1070},22,0xb19066,28,Linen);
    q.Round({2546,3281,1505},{266,235,84},33,0xf2cf8e,13,Keys,6);
    for(double y:{3186.,3376.})q.Round({2546,y,1507},{272,13,82},5,Brass,2,Alloy);
    q.Cable({2436,3290,1544},{2498,3266,1547},{2593,3271,1542},{2667,3267,1541},8.,0xffe3ba,8,Linen);
    q.Finish(S,"MouseCord");
}
}
void SecondShore(Book& B)
{
    ShoreBooks(B);
    auto& S=B.S;Craft b;
    // The pencil sits in a small stationery spring. Its eraser faces the
    // stack, the last ochre band over the gap is the launch key.
    b.Tube({-82,0,-69},{767,0,-69},81.,81.,0xe68c1c,Keys,6);
    b.Block({355,0,-7.2},{823,91,12},0xffbd31);
    for(int s:{-1,1})b.Tube({-60,71.*s,-33},{757,71.*s,-33},2.7,2.7,0xffda7c,BrassEdge,7);
    b.Tube({-107,0,-69},{-48,0,-69},81.,81.,Brass,Alloy,24);
    for(int i=0;i<3;i++)b.Tube({-104.+25*i,0,-69},{-96.+25*i,0,-69},85.,85.,0xf2c970,Alloy,20);
    b.Tube({-177,0,-69},{-104,0,-69},74,79,0xbd5c5e,Silk,28);
    b.Ellipse({-177,0,-69},{17,148,148},0xc3655e,Silk,24,8);
    b.Tube({767,0,-69},{948,0,-69},80,23,0xffd396,Wood,12);
    b.Tube({948,0,-69},{1027,0,-69},23,.9,Iron,Pupil,12);
    for(int i=0;i<3;i++)b.Round({615.+47*i,0,.5},{19,113,5},7,i==2?Pearl:Persimmon,1.8,Linen,3);
    b.Finish(S,"OnePencil",nullptr,{2860,3074,1624});
    b.Round({2860,2850,1016},{330,411,72},64,0xbb5f48,18,Keys,6);
    for(int s:{-1,1})
    {
        double x=2860+93*s;
        b.Tube({x,2850,1036},{x,2850,1474},32,22,Petrol,Alloy,18);
        b.Tube({x,2645,1043},{x,2850,1469},14,17,Brass,BrassEdge);
        b.Tube({x,2717,1250},{x,2848,1250},11,11,Brass,BrassEdge);
        b.Ellipse({x,2850,1474},{36.,77.,77.},Brass,BrassEdge);
    }
    b.Cable({2759,2850,1437},{2761,2807,1320},{2959,2807,1320},{2961,2850,1437},9.,Brass,15,BrassEdge);
    // Pair of wire springs attached just below the shaft.
    for(int i=0;i<66;++i)
    {
        auto Turn=[](int n){double k=n*(UE_TWO_PI*4.5/66);return V(2760.+3.04*n,2850.+32.*FMath::Cos(k),1428.+32.*Wave(k));};
        b.Tube(Turn(i),Turn(i+1),5.,5.,0x789293,Alloy,8,false);
    }
    b.Tube({2746,2850,1474},{2974,2850,1474},24,24,0xffca58,Alloy,18);
    b.Finish(S,"SpringBinder");
}
void Pencils(Book& B)
{
    auto& S=B.S;Craft b;
    b.Local({2893,1376,1247},Rot(0,99.,0));
    b.Stack({},{929,813,267},0x175557,1);
    b.Local({2839,1392,1462},Rot(0,-7.,0));
    b.Stack({},{816,761,215},0x377673,3);
    b.Local(Mug);
    b.Spin({},{{0,-468},{189,-468},{286,-448},{356,-429},{384,-407},{381,-399},{343,-391},{220,-426},{178,-435},{0,-435}},0x75af9e,Ceramic,56);
    b.Loop({0,0,-402},379.,5.,0xf7ce7b,58,BrassEdge);
    b.Spin({},{{0,-435},{157,-435},{165,-417},{164,-393},{190,-345},{211,-271},{225,-159},
        {229,-110},{232,-31},{232,-5},{227,5},{219,5},{213,-6},{212,-84},{200,-178},{186,-258},{141,-368},{0,-368}},0x589994,Ceramic,56);
    b.Loop({},226.,5.7,0xf7d993,58,BrassEdge);
    b.Loop({0,0,-418},164.,4.5,Brass,51,BrassEdge);
    b.Loop({0,0,-36},231.,2.,0xe3d4ae,56,BrassEdge);
    // The landing is a porcelain cup handle. The spoon lies across it and
    // the outer rim of the cup, explaining the broad flat spot above.
    for(double x:{-111.,111.})
    {
        b.Cable({x,164,-339},{x,326,-336},{x,489,-235},{x,491,-121},31,0x73ac9e,17,Ceramic);
        b.Cable({x,491,-121},{x,490,-32},{x,436,-26},{x,197,-29},31,0x74ab9e,21,Ceramic);
    }
    b.Round({0,404,-28},{356,335,53},117,0x75ad9c,18,Ceramic,9);
    b.Trim({0,406,-3},{324,302,0},99,3.6,0xe3c387,Alloy);
    b.Ellipse({0,389,-7},{112,204,17},0xf9d686,Alloy,24,7);
    b.Spin({},{{0,-20},{172,-20},{200,-21},{218,-14}},0x754335,Ceramic,44);
    for(int j=0;j<5;j++)
    {
        auto P=About(j*UE_TWO_PI/5.,196,-19.);
        b.Ellipse(P,V(23.,54.,7.),0xcd9556,Ceramic);
    }
    for(int i=0;i<2;i++)
    {
        b.Local(Mug+V(-218,-17+i*46.,-164),Rot(76.,183.,2.));
        if(!i)b.Daisy({},92.);
    }
    b.Finish(S,"TeaService");
    // Celadon planter. Stem curves leave an open pocket for the camera
    // on the near side even when the girl stands inside the lift.
    V O(3715,1539,980);
    b.Local(O);
    b.Spin({},{{0,0},{328,0},{334,33},{384,137},{446,342},{437,530},{397,654},{354,734},{369,765},{338,769},{318,695}},0x7fae88,Ceramic,48);
    b.Loop({0,0,760},359,11,Brass,52,BrassEdge);
    b.Tube({0,0,663},{0,0,717},319,330,0x553f37,Wood,33);
    b.Local({});
    O.Z+=717;
    b.Finish(S,"Roots");
    b.Cable(O,{3792,1569,2305},{2887,1175,2200},{3090,700,2560},28.,0x718927,28,Veins);
    b.Cable(O,{3852,1444,2068},{2600,694,1941},{2855,967,2458},16.,ShadeLeaf,18,Veins);
    b.Cable(O,{3839,1433,2222},{3093,501,2127},{3085,517,2578},22,0x648d3a,19,Veins);
    b.Finish(S,"RouteStems");
    for(int i=0;i<13;i++)
    {
        auto dir=Radial(i*2.51+.54);
        double len=(dir.X<-.23?349.:633.)+122*Wave(4.*i);
        V A=O+len*.46*dir+Zed(356+317*Wave(i*13.4));
        V C=A+len*dir-Zed(132.+195.*Wave(i*5.4));
        b.Cable(O,O+Zed(217.),A+Zed(84.)-dir*150.,A,12.,0x698939,12,Veins);
        b.Blade(A,C,len*.61,149.+75*Wave(i*2.36),i%2?0x3d793a:0x84ac3e,Wave(i*3.76)*34);
    }
    // A pothos stem arches over the distant side of the cup. Keep clear of
    // the steam lift, the landing leaves and the two entry shots.
    b.Vine(O,V(4756,1360,2180),V(3916,966,3395),V(3969,326,2859),11.,12,0x436b42,1.38);
    b.Vine(O,V(4425,1838,2540),V(3940,2250,2735),V(3657,2710,2336),10.,9,0x346348,1.25);
    b.Finish(S,"Undergrowth");
    for(int id:{19,20,21})
    {
        const auto* H=B.Deck(id);
        double size=id==19?458.:418.;
        b.Local(H->At,Rot(0,id==19?-85.:id==20?-59.:-138.,0));
        b.Blade({-size*.45,0,-11},{size*.55,0,-14},383.,14.,id==20?0x54a25b:0x98ba3a,0.,17);
        b.Finish(S,Id(TEXT("TeaLeaf"),id));
    }
    Handholds(b,V(3197.,520.,3050.),450.,true);
    b.Vine({3590,780,2772},{3542,1172,2393},{4325,1742,2594},O,12.,8,0x5c712f,1.45);
    b.Finish(S,"TeaLadder");
}
}
