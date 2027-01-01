#include "ShiftBook.h"

namespace Notebook
{
namespace Pressroom
{
// Prototype object: a hanging swallow cut from one sheet of card, with a
// return spring in its tail. Four independent seams, no career specialisation.
struct FoldLine { V2 A,B; uint32 Tone; };
static const FoldLine Detail[]={
    {{149,733},{295,544},0xb02c27},
    {{363,429},{565,253},0x167584},
    {{267,414},{84,230},0x167584},
    {{313,358},{351,133},0xbd4526}
};
const V2 Pivot[]={{300,509},{502,357},{154,349},{322,306}};
const V Fittings[]={{1018,7,0},{1000,1040,84},{2040,1010,340},{2950,117,442}};
const V Last(3821,111,528);
const V Pad(-3400,-8170,740);
static V Printed(V2 XY,double Height=0.){return Pad+V(450-XY.Y,XY.X-384,Height);}
static V2 Nib(int I,double U0){return FMath::Lerp(Detail[I].A,Detail[I].B,U0);}
static bool Enabled(const FSketchbook& N,int I)
{
    if(I==0)return true;
    if(I==1)return N.Mark[5]!=0;
    if(I==2)return N.Mark[7]==2;
    return N.Mark[8]!=0;
}
static int Next(int Stage,const FSketchbook& N)
{
    if(Stage<=0&&!N.Mark[0])return 0;
    if(N.Mark[5]&&Stage<2&&!N.Mark[1])return 1;
    if(N.Mark[6]&&Stage<3&&N.Mark[0])return 0;
    if(N.Mark[7]==2&&Stage<4&&!N.Mark[2])return 2;
    if(N.Mark[8]&&!N.Mark[3])return 3;
    return -1;
}
static int At(V2 P,int Stage,const FSketchbook& N)
{
    int Prefer=Next(Stage,N);
    if(Prefer>=0&&V2::Distance(Nib(Prefer,N.Mark[Prefer]),P)<62)return Prefer;
    for(int i=0;i<4;i++)
        if(Enabled(N,i)&&V2::Distance(Nib(i,N.Mark[i]),P)<49)return i;
    return -1;
}
static bool NeedButton(int I,const FSketchbook& N){return I==2?N.Mark[7]!=2:!N.Mark[I+5];}
}
void Book::DrawingPlan()
{
    using namespace Pressroom;
    // Strip length and tilt feed both contact surfaces and the drawn joints.
    auto Connect=[&](int K0,V Start,V End,int ID,int Count,double Width0,uint32 Tone)
    {
        V Ray=End-Start;
        for(int j=0;j<Count;j++)
        {
            double Part=Ease(N.Slider[K0]*Count-j);
            double Begin=double(j)/Count,Stop=double(j+1)/Count;
            V A=FMath::Lerp(Start,End,Begin),B=FMath::Lerp(Start,End,Stop);
            V Pivot0=(A+B)*.5;
            double Pitch=(B-A).Rotation().Pitch+86.*(1.-Part);
            auto Turn=Rot(Pitch,Ray.Rotation().Yaw,0.);
            V Base=Pivot0+Zed(-200*(1.-Part));
            auto& L=Shelf(ID+j,Base,V((A-B).Size()+2,Width0,26.),j%2?Mix(Tone,Paper,.15f):Tone,4,Turn,Part>.02);
            L.Cloth=true;
            L.BlockHead=false;
        }
    };
    Shelf(0,{14,0,0},{520,586,92},0xeed5a3,7);
    Connect(0,V(272,0,0),V(830,0,0),1,4,194,0xcf5743);
    Shelf(5,{1014,0,0},{390,402,128},0xfbd89a,7);
    Connect(1,V(1000,197,0),V(1000,851,84),6,6,184,0x228c91);
    Shelf(12,{1000,1037,84},{454,398,99},0xe69d63,7);
    // The first line is also a taut stay. Erasing it on the far bank
    // lets the spring rotate the next bridge about the red spindle.
    double Phase0=Ease(N.Slider[10]);
    double A0=LerpD(-46.,21.6,Phase0);
    Rot Bend(A0,0,0);
    Shelf(13,V(1221,1037,84)+Bend.Vector()*350.,{700,203,54},0xe4a039,4,Bend).Cloth=true;
    Shelf(14,{2044,1007,340},{394,445,101},0xfcc378,7);
    // One part of the bird is reached by a short jump between the two ribs.
    V Diagonal=(V(2933,111,442)-V(2044,1007,340)).GetSafeNormal();
    V A1=V(2044,1007,340)+Diagonal*194;A1.Z=340;
    V B1=V(2933,111,442)-Diagonal*182;B1.Z=442;
    V Mid=(A1+B1)*.5;
    Connect(2,A1,Mid-Diagonal*59.,15,3,187,0x288787);
    Connect(2,Mid+Diagonal*59.,B1,18,3,187,0x328c82);
    Shelf(21,{2933,111,442},{421,482,98},0xe4ba82,7);
    Connect(3,V(3137,111,442),V(3604,111,528),22,4,156,0xe9693e);
    Shelf(26,{3830,111,528},{470,626,108},0xffd19c,7);
}
void Book::Commit(int I)
{
    if(I<0||I>3||!Pressroom::Enabled(N,I))return;
    // Changes remain reversible. The fail-safe is the fixed island on which
    // a brass pin was last reached, never a ribbon that might be erased.
    N.Mark[I]^=1;
    N.Idle=0;N.Hint=0;
    G.Sound(N.Mark[I]?"Paper":"Feather",.66f,ESoundBus::FX,1.+I*.127f);
    N.Relax=.61f;
    N.LastBeat=I;
    Save();
}
bool Book::Scribble(V2 At0,bool Down,bool Moving)
{
    using namespace Pressroom;
    if(N.Exit||N.Join>0||OnBook()||T.Pause>0)return true;
    if(Moving&&G.MouseHeld&&G.DragNode<0)return false;
    if(G.DragNode<0)
    {
        if(!OverWork(At0)||(!Down&&!Moving))return false;
        if(Moving)return true;
        int Candidate=At(At0,T.Stage,N);
        G.MenuPress=false;G.DragAmount=0;G.MarkProgress=0;
        G.MouseHeld=Candidate>=0;
        G.PointerDown=At0;G.DragNode=Candidate;
        if(Candidate>=0)G.Sound("Feather",.37f);
        else N.Hint=1.9f;
        return true;
    }
    int I=G.DragNode;
    const V2 A=Nib(I,N.Mark[I]),B=Nib(I,1-N.Mark[I]);
    double Place=FMath::Clamp((At0-A).Dot(B-A)/(B-A).SizeSquared(),0.,1.);
    double Err=V2::Distance(At0,FMath::Lerp(A,B,Place));
    if(Err<91.)G.MarkProgress=Place;
    N.Slider[I]=N.Mark[I]?1-G.MarkProgress:G.MarkProgress;
    if(!Moving&&!Down)
    {
        if(Err<86&&G.MarkProgress>=.77)Commit(I);
        else {N.Hint=1.9f;G.Sound("Paper",.29f);}
        G.MouseHeld=G.MenuPress=false;G.MarkProgress=0;G.DragNode=-1;
    }
    return true;
}

void Book::DrawingKey()
{
    using namespace Pressroom;
    if(G.DragNode<0&&GoHeld(EKeys::J))
    {
        int Which=Pressroom::Next(T.Stage,N);
        if(Which>=0){Commit(Which);return;}
    }
    for(int I=0;I<4;++I)
        if(Close(Fittings[I],149,97))
        {
            auto& Pin0=N.Mark[5+I];
            if(I==2)
            {
                Pin0=(Pin0+1)%3;
                if(Pin0!=2)N.Mark[2]=0;
            }
            else
            {
                Pin0^=1;
                if(!Pin0&&I==0)N.Mark[1]=0;
                if(!Pin0&&I==3)N.Mark[3]=0;
            }
            N.Hint=0;N.Idle=0;N.BeatTime=0;
            G.Sound("Tumbler",.62f,ESoundBus::FX,.87f+.1f*I);
            Save();return;
        }
    if(Close(Last,145)&&N.Mark[8]&&T.Ground==26)
    {
        Count("PaperWing",TEXT("线松开后，纸鸟的另一片翅膀终于抬了起来。"));
        N.Exit=5;N.ExitTime=0;G.Sound("Wing",.7f);G.Held.Reset();Save();
    }
    else N.Hint=2.6f;
}
void Book::DrawingTime(float Dt)
{
    using namespace Pressroom;
    if(N.Exit==5)
    {
        if(N.ExitTime>2.93)NewJournal(3);
        return;
    }
    N.Relax=FMath::Max(0.f,N.Relax-Dt);
    for(int I=0;I<=8;I++)
        if(I!=G.DragNode)
            N.Slider[I]=FMath::FInterpConstantTo(N.Slider[I],float(N.Mark[I]),Dt,I<4?2.3f:2.f);
    N.Slider[10]=FMath::FInterpConstantTo(N.Slider[10],N.Mark[6]?1.-N.Slider[0]:0.,Dt,1.23);
    if(!N.Afoot||T.Pause>0)return;
    constexpr int Docks[]={0,5,12,14,21,26};
    for(int I=0;I<6;I++)
        if(T.Ground==Docks[I]&&T.CheckDeck!=Docks[I]&&Deck(Docks[I])->Inside(T.Place,-24))
        {
            V P=Deck(Docks[I])->At;
            MarkPoint(P,Docks[I]);
            AdvanceStep(I);
        }
}
V Book::DrawingGoal()const
{
    using namespace Pressroom;
    int I=FMath::Clamp(T.Stage,0,5);
    if(I==5)return Last;
    if(I>0&&NeedButton(I-1,N))return Fittings[I-1]+Zed(49);
    if(I==3&&T.Ground>14&&T.Ground<18)return V(2679,363,400);
    return I<4?Fittings[I]:Last;
}

void Book::PaintBoard(bool Build)
{
    using namespace Pressroom;
    Joinery B;
    if(Build)
    {
        B.Round(Pad-Zed(18),{1135,1020,20},16,0x255973,3.,14);
        B.Round(Pad-Zed(5),{865,662,7},4,Nut,2.);
        B.Local(Pad,Rot(0,1.3,0));
        B.Round(V::ZeroVector,{865,628,5},3.,0xffedc7,.83,15);
        B.Finish(S);
        auto Line=[&](V2 A,V2 C,double R,uint32 Tone)
        {
            B.Line(Printed(A,4.8),Printed(C,4.8),R,Tone);
        };
        for(int i=0;i<18;i++)
        {
            Line({71,101+i*41.},{622,101+i*41.},.43,0xe6d3aa);
            if(i<14)Line({87+40.*i,89},{87+40.*i,808},.44,0xdbc7a8);
        }
        for(double u:{107.,199.,414.,544.})
        {
            Line({u,74},{u,88},1.1,Blue);
            Line({u,812},{u,817},1.2,Blue);
        }
        Line({88,82},{560,82},1.1,Blue);
        Line({84,812},{567,812},1.05,Blue);
        B.Clip(Printed({141,49},7),1.7,Red);
        // A dimensional cyanotype on paper. Keep the linework a quiet blue,
        // with only one unfastened seam and the active pencil in warm light.
        auto Cell=[&](V2 A,V2 C,V2 D,uint32 Tint)
        {
            B.Triangle(Printed(A,6.),Printed(C,6.),Printed(D,6.),Tint);
            Line(A,C,1.08,0x38556b);Line(C,D,1.08,0x38556b);Line(D,A,1.08,0x38556b);
        };
        V2 Girth(313,466),Crown(336,283),Left(74,195),Right(584,232);
        Cell(Crown,Left,Girth,0x94c6ca);
        Cell(Crown,Right,Girth,0x4998aa);
        Cell(Left,{173,434},Girth,0x55919f);
        Cell(Right,{488,459},Girth,0xdba469);
        Cell(Girth,{147,753},{330,614},0xe4bf82);
        Cell(Girth,{448,727},{330,614},0x508698);
        Cell(Crown,{350,127},{414,219},0xe29861);
        Cell({350,127},{398,194},{453,167},0xc74a35);
        Cell(Girth,Crown,{374,438},0x548194);
        for(int j:{-1,1})
        {
            V P=Printed({312.+j*18,594},12.);
            B.Cable(P,P+V(-23,j*38.,0),P+V(-57,j*27.,0),P+V(-100,j*114.,0),1.5,Prussian,12);
        }
        B.Tube(Printed({370,174},8),Printed({370,174},11),7.,7.,Prussian);
        for(int i=0;i<4;i++)
        {
            V A=Printed(Detail[i].A,12),Q=Printed(Detail[i].B,12);
            for(int q=0;q<15;q++)
                B.Line(FMath::Lerp(A,Q,(q+.12)/15.),FMath::Lerp(A,Q,(q+.58)/15.),1.9,0x29364e);
        }
        B.Finish(S,"PaperWings");
        // Book cloth, registration holes and two brass pins falling on the
        // same axis as the hinge knobs in the space under the drawing.
        for(int k=0;k<10;++k)
        {
            V H=Printed({56.,75.+81*k},8.);
            B.Tube(H-Zed(4),H+Zed(2),8,8,0x5a4649,0,16);
            B.Loop(H+Zed(1),8.6,1.6,0x975839,18,16);
            B.Cable(H,H+Zed(19),H+V(0,-59.,33.),H+V(0,-46.,-17.),2.5,0x9d694e,9,16);
        }
        B.Finish(S,"DraftSpine");
        for(int i=0;i<4;i++)
        {
            B.Round(U(.5),V(1.,10.,2.9),.4,Detail[i].Tone,.05);
            B.Finish(S,Token(TEXT("PencilLine"),i));
            B.Tube(V::ZeroVector,Zed(7),13.,13.,Prussian,0,28);
            B.Tube(Zed(7),Zed(8),10.,10.,0xe88c28,4,24);
            B.Round({0,0,9},{4,16,2},1,Prussian);
            B.Line(Zed(9),V(28,0,9),2.7,Cord);
            B.Ellipse(V(28,0,9),V(6),0xfabb44,4,10,5);
            B.Finish(S,Token(TEXT("PinFace"),i));
        }
        B.Pen(V(-155,328,285),V::ZeroVector,14.6,0xfd932b,1);
        B.Finish(S,"DesignerPencil");
        B.Round({-19,28,15},V(48,83,30),8,0xe17f61,3);
        B.Round({-19,37,15.18},V(49,47,31),5,Paper,1.5);
        B.Finish(S,"DesignerRubber");
        B.Line(V(-154,325,1),V(0,0,.5),4.2,0x958975);
        B.Finish(S,"LeadShadow");
        CreatePanel(Pad+Zed(806),Pad,768.,1024,1200,true);
    }
    const int Want=Pressroom::Next(T.Stage,N);
    for(int i=0;i<4;i++)
    {
        double F0=N.Slider[i];
        V A=Printed(Detail[i].A,16),C=Printed(Detail[i].B,16);
        S.Hide(Token(TEXT("PencilLine"),i),F0<.006);
        S.Pose(Token(TEXT("PencilLine"),i),A,(C-A).Rotation(),V(FMath::Max(1.,(C-A).Size()*F0),1,1));
        double Twist=(i==2?73:120)*Ease(FMath::Min(1.f,N.Slider[5+i]))+(i==2?73.*Inter(N.Slider[7],1,2):0.);
        S.Pose(Token(TEXT("PinFace"),i),Printed(Pivot[i],19),Rot(0,Twist,0));
    }
    int Which=G.DragNode>=0?G.DragNode:N.Relax>0&&N.LastBeat>=0?N.LastBeat:Want;
    bool Showing=Which>=0&&Which<4;
    bool Erasing=Showing&&((N.Mark[Which]!=0&&G.DragNode==Which)||(Which==0&&T.Stage>=2&&G.DragNode!=0));
    S.Hide("DesignerPencil",Erasing);S.Hide("DesignerRubber",!Erasing);
    S.Hide("LeadShadow",Erasing);
    double Amount=Showing?N.Slider[Which]:0.;
    V2 Pt=Showing?Nib(Which,Amount):V2(520,647);
    if(G.DragNode<0&&N.Relax<.01)
    {
        Pt.X+=26.+4.*Wave(Seconds()*3.);
        Pt.Y+=18.+4.*Wave(Seconds()*4.);
    }
    auto Pos=Printed(Pt,G.DragNode>=0?24.:42.);
    S.Pose("DesignerPencil",Pos);
    S.Pose("DesignerRubber",Pos,Rot(0,-29.,0));
    S.Pose("LeadShadow",Pos-Zed(G.DragNode>=0?2:15)+U(-9.));
}
namespace Pressroom
{
// The horizon is the rim of a draughting table. Two giant dividers frame
// the far end of the page. Their pivots and the small working pins share
// the same brass ferrule and indigo foot. Nothing here is a landing surface.
static void DrawingBench(AShiftScenery& S)
{
    Joinery B;
    const V Base(1642,384,-1110.);
    B.Round(Base-Zed(116),V(9560,6510,241),95,0x794133,31,13);
    B.Round(Base,V(9425,6380,89),42,0x174864,14.,14);
    for(int i=-6;i<=6;i++)
    {
        B.Block(V(1980,i*455,-1063),V(8042,5.,4.),0x4e8388);
        B.Block(V(1670+i*455,310,-1063),V(5.,5220,4.),0x4e8388);
    }
    // Ruler inlay, matte face and filled-in edge of the book press.
    for(int side0:{-1,1})
    {
        double Y=side0>0?3260:-2550;
        B.Round({1678,Y,-1001},{9235,175,124},21,0x996039,8.,13);
        B.Block(V(1678,Y,-935),V(9192,112,8),0xe8ba64);
        for(int i=0;i<80;++i)
            B.Block(V(i*111-2711,Y+side0*18.,-928),V(9,i%5?43.:83.,6),Sleeve);
        for(int i=0;i<5;++i)
        {
            V A(i*1990-2217,Y,-949);
            B.Tube(A,A+Zed(64),89,67,0x233b55,14,16);
            B.Tube(A+Zed(61),A+Zed(2250),36,27,0x254767,16,10);
            B.Loop(A+Zed(2103),45,13,0xdf9c4e);
        }
        B.Line({-2254,Y,1328},{5812,Y,1328},42,Sleeve,16);
    }
    B.Finish(S,"CuttingMat");
    // Brass compass on a cedar support, seen in perspective below the nib.
    // Leave a generous wedge of sky directly above the final folded bird.
    V Hub(5182,112,2070);
    B.Tube(Hub+U(112),Hub-U(101),162,162,0x1e3d5b,14,38);
    B.Tube(Hub-U(101),Hub-U(131),133,120,0xc4863d,16,36);
    B.Tube(Hub-U(131),Hub-U(153),90,81,0x4e93a0,14,32);
    B.Line(Hub+V(-159,-40,-39),Hub+V(-159,40,39),15,0x26395c);
    B.Line(Hub+Zed(130),Hub+Zed(432),36,0x293453,16);
    for(int i=0;i<6;++i)B.Tube(Hub+Zed(304+19*i),Hub+Zed(318+19*i),63,63,0xac6640,16,20);
    for(int j:{-1,1})
    {
        V Foot(5096,112+j*1428,-1059),T=(Hub-Foot).GetSafeNormal();
        V P=Foot+T*514.;
        B.Tube(Foot,P,3,59,0xb77d56,16,12);
        B.Tube(P,Hub-T*47.,59,77,j<0?0x23435a:0x266279,14,8);
        B.Line(P-U(60),Hub-U(68)-T*109,11,0xe89755,16);
        for(double u:{0.,86.,1100.,2061.})
            B.Tube(P+T*u,P+T*(u+48),88,88,0xdca758,16,14);
    }
    B.Line(Hub+V(0,-256,-504),Hub+V(0,256,-504),14,0x23364e,16);
    B.Line(Hub+V(0,0,-504),Hub+V(0,0,-401),36,0xe89c49);
    B.Finish(S,"DraftingCompass");

    // Receding, die-cut mountains. Alternate ink and a paper return on the
    // same crease. Open sky is reserved for the line of flight.
    for(int j:{-1,1})
    {
        double Y=j>0?2924:-2330;
        for(int layer=0;layer<2;++layer)
        {
            double y=Y+j*layer*1672.;
            V Root0(-2690,y,-1064);
            double OldHeight=308;
            for(int k=0;k<11;++k)
            {
                double h=391.+7.5*k*k+419*Wave(k*3.62+1.84*j+layer)+layer*1160.;
                V A=Root0+U(813*k),C=A+U(813);
                V P=A+Zed(OldHeight),Q=C+Zed(h);
                V Ridge=A+V(287+95*Wave(k),-j*176.,FMath::Max(OldHeight,h)+233+349*Wave(k*6.72));
                B.Face(A,P,Ridge,C,k%3==1?0x296779:0x276278,0,1,15);
                B.Triangle(C,Ridge,Q,k%4?0x71bec2:0xddad72,1,15);
                B.Line(P,Ridge,10,0x89c5c2);
                OldHeight=h;
            }
            B.Finish(S);
        }
    }
    // A second layer of rolled plans continues off the end of the desk.
    for(int i:{-3,-2,-1,1,2,3})
    {
        V C(5681+143*Wave(i),i*721.+146,-1064.);
        double h=1141.+434*FMath::Abs(i)+511*Wave(i*1.7);
        B.Tube(C,C+Zed(h),289,289,i%2?0x277582:0x415881,15,20,false);
        B.Tube(C+Zed(h-291),C+Zed(h-211),293,293,0xca744e,12,20,false);
        B.Loop(C+Zed(h),278,15,0xd0ceac,24,15);
        for(int k=0;k<3;++k)B.Loop(C+Zed(h-k*25),241-k*28,13,0xa1bdb2,24,15);
    }
    B.Finish(S,"PlanRolls");
    // A fan of die-cut paper. The layers are attached to the end rail,
    // with the valley directly beneath the axis of the pointed compass.
    for(int layer=0;layer<3;++layer)
    {
        V A(6128.-112*layer,-3150,-1065);
        double h0=2021-layer*410.;
        for(int k=0;k<12;++k)
        {
            double shift=564.*k;
            V P=A+Side(shift),Q=P+Side(564);
            double l=FMath::Abs((Q.Y-116.)/2652.);
            double h=1278.-layer*313.+l*719.+278.*Wave(2.47*k+.85*layer);
            V RidgeEnd=Q+Zed(h);
            V Ridge=P+V(-97.,215+53*Wave(1.51*k),FMath::Max(h,h0)+239*Wave(k*.8+layer*.46)+163);
            uint32 Edge=layer==0?0x9fc9c5:layer==1?0x439795:0x274b70;
            uint32 Face0=layer==0?0x618da4:layer==1?0x356882:0x1a3659;
            B.Face(P,P+Zed(h0),Ridge,Q,Face0,0,1,15);
            B.Triangle(Q,Ridge,RidgeEnd,Edge,1,15);
            if(k%3==layer)B.Triangle(Ridge,Ridge*.69+(P+Zed(h0))*.31-U(.5),
                                    Ridge*.784+RidgeEnd*.216-U(.5),0xffcc92,1,15);
            h0=h;
        }
        B.Finish(S);
    }
    // Under each hinge, a brass bobbin and a dark tapered foot connect the
    // upper deck to the grid on the actual table.
    for(int i=0;i<5;++i)
    {
        V P=i==4?Last:Fittings[i],Foot(P.X,P.Y,-1065.);
        double h=P.Z-Foot.Z;
        B.Tube(Foot,Foot+Zed(50),183,151,0x182948,14,22);
        B.Tube(Foot+Zed(46),Foot+Zed(79),143,141,0xf1aa50,16,22);
        B.Tube(Foot+Zed(77),P-Zed(73),49,79,0x183754,14,16);
        for(int z=0;z<4;++z)
        {
            double k=95+(h-302)*z/3.;
            B.Tube(Foot+Zed(k),Foot+Zed(k+13),91,91,0x9e6c46,16,18);
        }
        B.Tube(P-Zed(166),P-Zed(66),83,148,0x286479,14,24);
    }
    B.Finish(S,"BearingSleeves");
    B.Pen({-340,-1197,-1063},{2117,-1608,1527},138,0xb5423e,1);
    B.Pen({1499,2417,-1063},{3011,2268,1292},127,0x308685,1);
    B.Finish(S,"StudioPencils");
}
}
void Book::Drawing(bool Build)
{
    using namespace Pressroom;
    PaintBoard(Build);
    Joinery B;
    if(Build)
    {
        // The grid keeps running underneath the cut-out, changing from paper
        // dots to brass posts as the drawing rises into three dimensions.
        for(int j=0;j<4;j++)
        {
            V A=Fittings[j];
            B.Tube(A+Zed(1.17),A+Zed(1.84),60,60,0x183b51,14,40);
            B.Loop(A+Zed(1.87),56,1.94,Warm,40,16);
            for(int k=0;k<8;k++)B.Tube(A+About(k*UE_PI/4.,46,1.79),A+About(k*UE_PI/4.,46,2.23),2.9,2.9,Paper);
            B.Finish(S);
            B.Tube(Zed(1.8),Zed(2.34),33.,33.,0x25748c,14,32);
            B.Line(Zed(3.17),U(52.)+Zed(3.37),2.6,0xff9453,3);
            B.Ellipse(U(53.)+Zed(3.81),V(12.,12.,4.55),Warm,16);
            B.Loop(Zed(2.44),27,1.7,Dove,36);
            B.Finish(S,Token(TEXT("PinGear"),j),nullptr,A);
            // Brackets indicate where the tip should point.
            B.Local(A,Rot(0,j==2?146.:120.,0));
            B.Triangle({60,-13,2},{84,0,2},{60,13,2},Red);
            B.Finish(S);
        }
        // Mirror the flattened sketch in two articulated origami wings.
        for(int j:{-1,1})
        {
            V Start=V(2070,479,97);
            V Long=V(-1360,1760*j,-118),Short=V(-384,1254*j,-48),A=V(-1701,312*j,-201);
            B.Triangle(V::ZeroVector,Long,Short,j<0?0x49909a:0xe3925d);
            B.Triangle(V::ZeroVector,A,Long,j<0?0x366679:0xc05847);
            B.Triangle(V::ZeroVector,U(-1469),A,Paper);
            for(int k=0;k<5;k++)
            {
                auto To=FMath::Lerp(Long,Short,k*.19);
                B.Line(V::ZeroVector,To,4.,Dove);
                B.Tube(To,To+Zed(8),12,12,Red);
            }
            B.Finish(S,j==1?"Starboard":"PortWing",nullptr,Start-Zed(490));
            // The same halves as the drawing above. A scored wing, a
            // pleated return and a narrow beak read from behind and below.
            V H(-23,0,19),Tail(-122,0,6),Joint(16,j*108.,49),Point(-117,j*247.,133);
            B.Triangle(Tail,V(-169,138*j,78),Point,j>0?0xc54b3c:0x19517b,1,15);
            B.Triangle(Tail,Point,Joint,j>0?0xe47047:0x31979d,1,15);
            B.Triangle(Tail,Joint,H,j>0?0xffa959:0x83cebc,1,15);
            B.Triangle(H,Joint,V(61,0,13),j>0?0xf8c462:0x70b9c5,1,15);
            B.Line(Tail,Point,1.48,j>0?0xffc078:0xe4edc5,15);
            B.Line(Joint,Point,1.34,Paper,15);
            B.Finish(S,j>0?"WingA":"WingB");
            V Breast(67,0,-31),Chin(95,0,97);
            V Chine(11,j*33,11),Tip(-249,j*86,65);
            B.Triangle(Tail,H,Chine,j<0?0x317d93:0xe06d4e,1,15);
            B.Triangle(Tail,Chine,V(-62,0,-51.),j<0?0x304b69:0xa44743,1,15);
            B.Triangle(V(-62,0,-51.),Chine,Breast,j<0?0x356685:0xec864d,1,15);
            B.Triangle(Breast,Chine,Chin,0xf2a343,1,15);
            B.Triangle(Chine,H,Chin,0xffcb61,1,15);
            B.Triangle(Chin,V(106,15.*j,79),V(153,0,68),0xbb4a3f,1,15);
            B.Triangle(Chin,Breast,V(106,15.*j,79),0xf58043,1,15);
            B.Triangle(V(-68,0,-32),Tip,V(-92,j*26,6),j<0?0x79c6bb:0xe48845,1,15);
            B.Triangle(Tip,Tail,V(-92,j*26,6),j<0?0x26527b:0xe44d37,1,15);
            B.Finish(S,j>0?"HullA":"HullB");
        }
        DrawingBench(S);
    }
    for(int j=0;j<4;j++)
    {
        S.Pose(Token(TEXT("PinGear"),j),V::ZeroVector,Rot(0,N.Slider[j+5]*(j==2?73:120),0));
    }
    S.Pose("Starboard",V::ZeroVector,Rot(0,0,28.-28*N.Slider[1]));
    S.Pose("PortWing",V::ZeroVector,Rot(0,0,-27.+27*N.Slider[2]));
    double Just=Inter(N.ExitTime,0.,2.93);
    const V Centre=Last+V(172+724*Just,46.*Wave(Just*UE_PI),19+553*Just);
    const V Scale0=Same(LerpD(.358,1.,Inter(Just,.01,.53)));
    const double Pitch=8*Just+4.*Wave(Just*UE_PI);
    const double Yaw=18.*Wave(Just*UE_PI*2.);
    const double Roll=6.+29.*Wave(N.ExitTime*5.83)*Just+13.*Just;
    for(int j:{-1,1})
    {
        S.Pose(j>0?"WingA":"WingB",Centre,Rot(Pitch,Yaw,j*Roll),Scale0);
        S.Pose(j>0?"HullA":"HullB",Centre,Rot(Pitch,Yaw,0),Scale0);
    }
}
void Book::DrawingUI(FShiftDraw& D)
{
    using namespace Pressroom;
    const int Want=Pressroom::Next(T.Stage,N);
    bool Dragging=G.DragNode>=0;
    for(int i=0;i<4;i++)
    {
        if(!Enabled(N,i))continue;
        bool Lit=Dragging?G.DragNode==i:Want==i;
        V2 Start=Nib(i,N.Mark[i]),End=Nib(i,1-N.Mark[i]);
        bool Erase=N.Mark[i]!=0;
        double R=Lit?16.:9.;
        D.Oval(Start.X,Start.Y,R,R,0x284257,Lit?.93f:.63f);
        D.Oval(Start.X,Start.Y,R*.7,R*.7,Erase?0x98ded7:0xffc547);
        if(Lit)
        {
            D.Oval(End.X,End.Y,13,13,0x775951);
            D.Oval(End.X,End.Y,8,8,0xffedc5);
            double Pct=Dragging?G.MarkProgress:Ease(Frac(Seconds()*.66f));
            auto XY=FMath::Lerp(Start,End,Pct);
            D.Oval(XY.X,XY.Y,10,10,0x513433,.72f);
            D.Oval(XY.X,XY.Y,6,6,0xfff0ad);
        }
    }
    for(int i=0;i<4;i++)
        if(Close(Fittings[i],149,97)&&NeedButton(i,N))EchoAt(D,Fittings[i]+Zed(142));
    if(Close(Last,145))EchoAt(D,Last+Zed(125.));
    if((N.Idle>4.8||N.Hint>0||(T.Stage==0&&N.Mark[0]==0))&&!Dragging)
    {
        if(Want>=0)
        {
            D.Line(N.Mark[Want]?TEXT("从蓝点拖回，擦掉旧线"):TEXT("从金点拖到纸钉"),321,817,21,.9f,516);
            if(N.Idle>9)D.Line(TEXT("也可按 J"),321,855,16,.83f,512);
        }
        else if(N.Idle>6||N.Hint>0)
        {
            if(T.Stage==3&&N.Mark[7]!=2)Whisper(D,TEXT("转到红色缺口，两端才能对上。"));
            else Whisper(D,TEXT("找到图纸里面的铜摇柄。"));
        }
    }
}
}
