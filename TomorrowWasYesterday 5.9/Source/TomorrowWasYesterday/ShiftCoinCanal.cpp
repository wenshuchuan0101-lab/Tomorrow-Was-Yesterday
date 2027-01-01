#include "ShiftCoinCraft.h"
#include "ProceduralMeshComponent.h"
namespace Notebook::Late
{
namespace
{
V Bank(double u,double s,double z)
{
    V axis=Rot(0,BoatHeading(u),0).RotateVector(Side(s));
    return Course(u)+axis+Zed(z);
}
void GlassRuler(Book& B)
{
    auto& S=B.S;Craft q,glass;
    constexpr int N=118;
    for(int i=0;i<N;i++)
    {
        double u=double(i)/N,v=(i+1.)/N;
        auto Crest=[](double x){return -32.+3.*Wave(x*83.);};
        q.Face(Bank(u,-207,Crest(u)),Bank(v,-207,Crest(v)),Bank(v,207,Crest(v)),Bank(u,207,Crest(u)),0x13979d,0,1,Water);
        for(double s:{-1.,1.})
        {
            glass.Glass(Bank(u,209*s,16),Bank(v,209*s,16),Bank(v,209*s,-129),Bank(u,209*s,-129),u,0,v,1.);
            q.Tube(Bank(u,212*s,13),Bank(v,212*s,13),6.,6.,0xffedc3,BrassEdge,7,false);
            q.Tube(Bank(u,209*s,-127),Bank(v,209*s,-127),7.,7.,0x6cb8bb,Ceramic,7,false);
            if(i%2==1)
            {
                double len=i%10==1?74.:29.;
                q.Line(Bank(u,s*212,-111),Bank(u,s*212,-111+len),2.2,0xffdeab,BrassEdge);
            }
            if(i%7==1)q.Line(Bank(u,182.*s,-27),Bank(v,175.*s,-26),3.,Pearl,LightSheet);
        }
    }
    q.Finish(S,"Waterline");
    if(auto* I=glass.Glaze(S,"ThinRuler",{},Rot::ZeroRotator,false))
    {
        I->SetVectorParameterValue("Tone",Linear(0x4cc7cd));
        I->SetScalarParameterValue("Strength",1.67f);I->SetScalarParameterValue("Style",2);
        I->SetScalarParameterValue("Opacity",.91f);
    }
    // Two lightly tensioned slings connect the measuring trough to the rafters.
    for(double u:{.082,.924})
    {
        V L=Bank(u,-212,-140),H=Bank(u,212,-140);
        q.Line(L,H,12.,Brass,BrassEdge);
        for(double s:{-1.,1.})
        {
            V O=Bank(u,s*218.,-140),P=O+Zed(207.);
            q.Tube(O,P,13,13,Brass,BrassEdge);
            q.Ellipse(P,{42,42,45},0xe3b25d,BrassEdge);
            // A single back chain suspends each cantilever cradle.
            // The brass fork wraps the bottom of the ruler and leaves
            // the whole foreground, including the puppy, visible.
            if(s>0.)
            {
                V fork=L+V(39,0,-135);
                q.Tube(fork,H,14,7,Brass,BrassEdge,11);
                q.Tube(fork,L+Zed(180.),17,11,Brass,BrassEdge,11);
                q.Ellipse(fork,V(43.),0x458886,Ceramic,16,9);
                continue;
            }
            V End=P+V(219.,u<.5?-1034.:1024.,3643.);
            V Axis=(End-P).GetSafeNormal();
            q.Tube(P,End,8.,8.,Brass,BrassEdge,8);
            for(int i=0;i<9;i++)
            {
                V E=P+Axis*(i*63.+36.);
                q.Local(E,Rot(-12.,i%2?0:75,90.));
                q.Loop({},35.,7.,i%3?0xcd8d39:0xffd292,14,BrassEdge);
            }
            q.Local({});
        }
    }
    q.Finish(S,"ChainSuspension");
}
// Folding instructions in local paper coordinates. The floor contact plane
// remains fixed as the outer four corners tuck underneath, then the gunwales
// fold in. At the far book only the bow opens again to make the gangplank.
void PinchPaper(AShiftScenery& S,USceneComponent* R,double f,double arrival)
{
    Craft q;
    auto Rule=[&](V A,V Z,double r,uint32 t,float type)
    {q.Tube(A,Z,r,r,t,type,4,false);};
    const double bend=Inter(f,.0,.73);
    const double peak=Inter(f,.19,.99);
    for(double s:{-1.,1.})
    {
        V keel(0,s*113.,-6.);
        V ridge(0,s*LerpD(201.,131.,bend),54.*bend);
        V lip(0,s*LerpD(192.,126.,bend),47.*bend+.64);
        for(double e:{-1.,1.})
        {
            const double unfurl=e>0?arrival:0.;
            const double fold=peak*(1.-unfurl);
            V tip(e*LerpD(310.,347.,peak),s*LerpD(201.,2.,peak),147.*fold+.26);
            V bill(e*LerpD(306.,339.,peak),s*LerpD(193.,2.6,peak),137.*fold+.72);
            V a(e*232.,s*113.,-6.);
            V b(e*232.,0,-6.);
            V g(e*LerpD(158.,125.,bend),s*LerpD(201.,133.,bend),49.*bend+.14);
            V h(e*LerpD(157.,124.,bend),s*LerpD(192.,128.,bend),41.*bend+.74);
            V shoulder(e*LerpD(229.,221.,bend),s*LerpD(199.,109.,peak),81.*fold+12.*peak+.3);
            V nose(e*LerpD(308.,263.,peak),0.,63.*fold-.14);
            V v(e*LerpD(212.,184.,bend),s*LerpD(146.,86.,bend),LerpD(-3.,-47.,bend));
            V k(e*208.,0.,-6.-46.*bend);
            V center(0.,s*106.,-6.-46.*bend);
            q.Triangle(a,keel,g,0xffe0a5,1,Pulp);
            q.Triangle(g,ridge,keel,0xfff1d0,1,Pulp);
            q.Triangle(a,g,shoulder,0xffedc8,1,Pulp);
            q.Triangle(shoulder,tip,a,0xffd793,1,Pulp);
            q.Triangle(tip,nose,a,0xffedbf,1,Pulp);
            q.Triangle(a,nose,b,0xfff8d8,1,Pulp);
            q.Triangle(keel,a,center,0xffda9c,1,Pulp);
            q.Triangle(a,center,v,0xfbc189,1,Pulp);
            q.Triangle(v,a,tip,0xfff0c5,1,Pulp);
            q.Triangle(v,tip,nose,0xd4996d,1,Pulp);
            q.Triangle(v,nose,k,0xe8a478,1,Pulp);
            q.Triangle(v,k,center,0xeaca92,1,Pulp);
            // A double pinked selvedge emphasizes how thin the paper is.
            q.Face(lip,h,g,ridge,0xf6834a,0,1,Pulp);
            q.Triangle(h,g,shoulder,0xe9893b,1,Pulp);
            q.Triangle(shoulder,bill,h,0xffb04b,1,Pulp);
            q.Triangle(shoulder,bill,tip,0xf7854b,1,Pulp);
            Rule(a,shoulder,1.03,0xb88151,Pulp);
            Rule(g,ridge,.99,0xffeca3,Pulp);
            Rule(g,shoulder,.99,0xffeca3,Pulp);
            Rule(tip,shoulder,1.21,0xfff4ca,Pulp);
        }
    }
    V base(-18,-112,1),mast(-32,-94.-57.*(1.-peak),226.*peak+.51);
    V seam(-54,-101.,115.*peak+.67),tail(-195,-107.-69.*(1.-peak),46.*peak+.75);
    V tie(95,-109.-67.*(1.-peak),38.*peak+.87);
    // The high central turn-up remains on the far side of the riders.
    q.Triangle(base,mast,tail,0xffd28b,1,Pulp);
    q.Triangle(base,mast,tie,0xfff3cf,1,Pulp);
    q.Triangle(tail,base,seam,0xffe9bc,1,Pulp);
    Rule(base,mast,.96,0xffecbe,Pulp);
    Rule(tail,seam,1.,0xffd292,Pulp);
    if(R)
    {
        // This mesh must stay mutable. Six low-poly crease lines keep the
        // stream below the baked-sheet budget even in a packaged build.
        UE_LOG(LogTemp,Display,TEXT("Late Coin | foldable hull: %d points"),q.Vert.Num());
        q.Finish(S,"LetterCorners",R);
        ensure(Cast<UProceduralMeshComponent>(S.Parts.FindRef("LetterCorners").Get())!=nullptr);
    }
    else if(auto* o=Cast<UProceduralMeshComponent>(S.Parts.FindRef("LetterCorners").Get()))
        o->UpdateMeshSection(0,q.Vert,q.Norm,q.Print,q.Surface,{},{},q.Tones,{});
}
void PaperBoat(Book& B)
{
    Craft q;auto& S=B.S;
    auto* R=S.Root("PaperBoat",{});
    q.Round({0,0,-4},{481,234,8},3,Pearl,2,Pulp);
    for(int j=-4;j<=4;j++)q.Block({43.*j,0,.12},{1.6,224,.34},0xd0c1a4);
    q.Block({0,-64,.06},{427,1.87,.48},0xe7a483);
    q.Finish(S,"Origami",R);
    PinchPaper(S,R,0.,0.);
    // A narrow wake etched into the surface behind the paper sail.
    for(int i=0;i<2;i++)for(int s:{-1,1})
    {
        q.Cable({-166.,s*140.,-27},{-219.,s*161.,-26},{-296.,s*184.,-26},{-352.-i*47,s*193.-s*i*23.,-27},3.2,0xc6ffed,11,LightSheet);
    }
    q.AirFinish(S,"FanWake",R);
}
void ReceiptTower(Book& B)
{
    auto& S=B.S;Craft q;
    // Weathered bindings become less saturated close to the terminus, leaving
    // the single seal and the amber cone as the highest-contrast pair.
    double z=980;
    constexpr uint32 Covers[]={0x305767,0x357d77,0x99554a,0x235666,0x7aa48b,0x23476a,0x579181,0x385a62,0x753e42};
    for(int j=0;j<9;j++)
    {
        double h=j==8?3370.-z:300.-j*11.;
        double l=1880.-73*j;double w=1590.-51*j;
        z+=h;
        const bool outward=j==0||j==1||j==3||j==6||j==7;
        q.Local({4498.+37*j+54*Wave(j*3.),4452.+43*Wave(j*1.63),z},Rot(0,(outward?90.:0.)+Wave(j*3.72)*8,0));
        q.Stack({},outward?V(w,l,h):V(l,w,h),Covers[j],j+1);
    }
    q.Local({4792,4540,3542});
    q.Stack({},{1124,1128,172},0x225759,1);
    q.Local({});
    q.Round({4792,4540,3549},{1060,1090,14},31,0x356b69,4,Linen);
    q.Trim({4792,4540,3557},{1014,1042,0},28,3.2,0xc5a977);
    q.Finish(S,"SalaryArchive");
    q.Local(Envelope,Rot(0,-14.,0));
    q.Round({0,0,-2},{514,641,8},6,0xffe7b5,2,Pulp);
    q.Triangle({-252,-317,2.8},{-252,317,2.8},{25,0,4},0xf2cc8d,1,Pulp);
    q.Triangle({252,-315,4.8},{252,315,4.8},{-88,0,9},0xffedcb,1,Pulp);
    q.Line({251,-315,5},{-88,0,9},1.75,0xd4a362,Pulp);
    q.Line({251,315,5},{-88,0,9},1.75,0xd4a362,Pulp);
    q.Tube({-50,0,4},{-50,0,13},48.,47.,0x99483b,Ceramic,26);
    q.Loop({-50,0,13},38,2.,0xe59852,22,BrassEdge);
    q.Finish(S,"EarnedEnvelope");
}
void PorcelainLamp(Book& B)
{
    auto& S=B.S;Craft q;
    V O(5077.,4923.,3554.),A=O+Zed(239),C=O+V(273,68,543),D=O+V(69,-338,782);
    q.Spin(O,{{0,2},{148,2},{155,18},{152,26},{134,33},{108,47},{48,61},{36,97},{32,205}},0xd7974a,BrassEdge,32);
    q.Loop(O+Zed(32.),141,4.,0xecc985,42,Alloy);
    for(V P:{A,C,D})
    {
        q.Ellipse(P,{92,85,91},0x344954,Alloy,18,10);
        q.Tube(P-U(53),P+U(53),32,32,0xf1c465,BrassEdge,14);
    }
    for(double s:{-1.,1.})
    {
        q.Tube(A+Side(s*24),C+Side(s*24),10,10,Brass,BrassEdge,14);
        q.Tube(C+Side(s*24),D+Side(s*24),10,10,0xd9a358,BrassEdge,14);
    }
    V E(4825,4567,4225);
    q.Tube(D,E,19,21,Brass,Alloy);
    q.Local(E,Rot(-26.,5.,0.));
    q.Spin({},{{216,-152},{232,-147},{231,-138},{209,-127},{159,-35},{96,25},{55,41},{48,87},{0,89}},0x296369,Ceramic,44);
    q.Loop({0,0,-145},225.,10.,0xffbc57,44,BrassEdge);
    q.Loop({0,0,54},52.,6.,0xbf8639,32,BrassEdge);
    q.Tube({0,0,-145},{0,0,-123},210.,182,0xffcf69,GoldGlow,38);
    q.Ellipse({0,0,-127},{91.,91.,132.},0xffe4a2,GoldGlow);
    q.Finish(S,"ReadingLamp");
    q.Glow(S,"LampPool",E+V(-61,0,-167),{918,818},0xffb036,4.69f,.73f);
}
}
void Canal(Book& B)
{
    GlassRuler(B);PaperBoat(B);ReceiptTower(B);PorcelainLamp(B);
}
void SailClock(Book& B)
{
    auto& S=B.S;auto& N=B.N;
    double v=ArcTime(N.Slider[Sail]);
    double f=Ease(N.Slider[Fold]);
    S.Pose("PaperBoat",Course(v),Rot(0,BoatHeading(v),Roll(v)));
    const double g=Inter(v,.915,.998);
    if(!S.Times.Contains("FoldSeal")||FMath::Abs(f+g-S.Times.FindRef("FoldSeal"))>1.e-5)
    {
        S.Times.Add("FoldSeal",f+g);
        PinchPaper(S,nullptr,f,g);
    }
    S.Pose("FanWake",{},Rot::ZeroRotator,{1.+.125*Wave(B.Seconds()*6.),1,1});
    S.Hide("FanWake",v<.02||v>.984);
    S.Pose("LampPool",{},(V(4764,4567,4058)-B.T.Track).Rotation());
    if(auto* G=DyeOf(S,"ThinRuler"))G->SetScalarParameterValue("TimeInk",B.F.Seconds);
}
}
