#include "ShiftBook.h"
namespace Notebook
{
namespace Station
{
void Dots(Joinery& B,V A,V C,double R,uint32 Color)
{
    int Count=FMath::Clamp(int((A-C).Size()/24.),1,64);
    for(int i=0;i<Count;++i)
        B.Tube(FMath::Lerp(A,C,(i+.08)/Count),FMath::Lerp(A,C,(i+.7)/Count),R,R,Color,0,5,false);
}
// The back, leaves and enamel corner protectors all fit inside the
// existing cover volume. The dark press stud is the deepest inset.
// Longer partitions use their long axis for the spine, never for depth.
void RingFile(Joinery& B,const Spine& L)
{
    const bool WideY=L.Span.Y>=L.Span.X;
    const double H=L.Span.Z, D=(WideY?L.Span.X:L.Span.Y)*.5, W=(WideY?L.Span.Y:L.Span.X)*.5;
    const double Yaw0=WideY?0.:90.;
    const bool Teal=L.Id==10||L.Id==12||L.Id==14||L.Id==15;
    const uint32 Linen=Teal?0x225670:0x613757;
    const uint32 BindShadow=Teal?0x19364f:0x33223f;
    const uint32 Half=Teal?0x44858e:0x995264;
    const uint32 Foil=Teal?0xcb946f:0xbd8866;
    B.Local(V::ZeroVector,Rot(0,Yaw0,0));
    // Exposed deckles between two covers. A few signatures lean out at
    // different depths, with punched stock turning over at the foot.
    B.Family=15;
    B.Round(Zed(-H*.5),V(2*D-14,2*W-18,H-13),5,0xb09e93,2,15,2);
    const int Packs=FMath::Clamp(FMath::RoundToInt(D/11.),4,7);
    const double Page=(2*D-16)/Packs;
    for(int i=0;i<Packs;i++)
    {
        const V C(-D+8+(i+.5)*Page,0,-H*.5);
        const double HalfW=W-6.+1.8*Wave(L.Id*4.1+i*2.);
        B.Block(C,{Page-1.6,HalfW*2,H-10.+1.3*Wave(i*1.9)},i%2?0xddbb98:0xcdb294,30,30);
        if(i==Packs-2)for(int j:{-1,1})
            B.Round(C+Side((W-14)*j)+Zed(H*(L.Id%2?.13:-.26)),{Page*.82,25,32.},3,Half,2,14,2);
    }
    for(int j:{-1,1})
    {
        B.Local(V::ZeroVector,Rot(0,Yaw0+(j>0?180:0),0));
        const double Radius=FMath::Min(W*.274,H*.115);
        const V Cover0(-D+6.8,0,-H*.5);
        const V Front(-D+3.3,0,0);
        // Cloth spine and two thin leather hinge folds.
        B.Round(Cover0,{7.,2*W,H},3.1,Linen,2.6,12,3);
        for(double k:{-1.,1.})
        {
            const V Edge=Front+Side(k*(W-8.));
            B.Line(Edge-Zed(9),Edge-Zed(H-9),1.65,BindShadow,14);
            B.Line(Edge-Side(k*3)-Zed(10),Edge-Side(k*3)-Zed(H-10),.71,Half,14);
            for(double C:{9.,H-9.})
            {
                const V Corner=Front+Side(k*(W-12.))-Zed(C);
                B.Round(Corner,{3.4,22.,14.},1.6,Foil,1,16,2);
                B.Tube(Corner-U(1.4),Corner-U(2.61),2.2,1.8,BindShadow,16,8);
            }
        }
        // A small letterpress index. One folded corner, three punched
        // binding holes and a pressed wing. No glyphs or HUD symbols.
        const double TW=FMath::Min(W*.647,H*.35);
        const double TH=FMath::Min(H*.119,W*.32);
        const V Card=Front-Zed(.244*H);
        B.Round(Card,{2.3,2*TW+5,2*TH+6},1.,BindShadow,.87,14,2);
        B.Round(Card-U(.89),{1.8,2*TW,2*TH},.81,Foil,.65,16,2);
        const V P=Card-U(1.94);
        B.Slate(P,2*TW-6,2*TH-7,0,0xf1c486);
        for(int i=-1;i<=1;i++)
        {
            V Pin0=P+V(0,-TW*.76,i*TH*.49);
            B.Tube(Pin0,Pin0-U(.32),TH*.073,TH*.073,BindShadow,0,8);
        }
        const V F=P-U(.43)+Side(TW*.118);
        const V West=F+V(0,-TW*.6,TH*.4),East=F+V(0,TW*.61,TH*.56);
        const V Stem=F+V(0,-TW*.06,-TH*.5),Notch=F+Zed(TH*.022);
        B.Triangle(West,Notch,Stem,Half,.82f,15);
        B.Triangle(Stem,Notch,East,BindShadow,.94f,15);
        B.Triangle(Stem,East,F+V(0,TW*.28,-TH*.34),Half,.84f,15);
        const V Eye=Front-Zed(.695*H);
        B.Tube(Eye,Eye-U(1.),Radius*1.13,Radius*1.11,BindShadow,0,26);
        B.Tube(Eye-U(1),Eye-U(2.88),Radius,Radius*.91,Foil,16,26);
        B.Tube(Eye-U(2.88),Eye-U(3.),Radius*.77,Radius*.73,0x141530,0,26);
        // Raised band, lower fold and rivets stop short of the playable bounds.
        const double BeltWidth=W*.76;
        const V Belt=Front-Zed(.47*H);
        B.Round(Belt,{2.7,BeltWidth*2.,H*.044},1.21,BindShadow,.57,14,2);
        B.Line(Belt+Side(-BeltWidth)-U(1.5),Belt+Side(BeltWidth)-U(1.5),1.25,Foil,16);
        for(double k:{-1.,1.})
        {
            const V Stud=Belt+Side(k*(BeltWidth-4));
            B.Tube(Stud,Stud-U(2.92),4.6,3.71,Foil,16,8);
        }
        B.Line(Front+Side(-BeltWidth)-Zed(H*.89),Front+Side(BeltWidth)-Zed(H*.89),1.41,Half,14);
    }
    B.Local(V::ZeroVector);
}
// The hue is chosen by the scene, never by global random state. A dossier,
// upholstery, work key, pencil, oak shelf and redacted marble have separate edges.
void DrawShelf(Joinery& B,const Spine& L)
{
    const V Size=L.Span;
    const double X=Size.X*.5,Y=Size.Y*.5,H=Size.Z;
    const V Middle(0,0,-.5*H);
    const uint32 C=L.Colour;
    const int Form=L.Style;
    const int Seed=L.Id;
    if(Form==0)
    {
        // Casebound volume. The top and fore-edge have an aligned foil rule.
        B.Round(Middle,Size*V(.981,.99,.88),9,Dove,2);
        for(double z:{-.052,-.95})B.Round(Zed(z*H),Size*V(1.,1.,.105),9,C,3);
        B.Round(V(0,-Y+8.,-H*.5),V(2*X,22,H),7,Mix(C,Prussian,.18f),3);
        for(double x:{-.84,-.78,.78,.84})
            B.Block(V(X*x,-Y-2.96,-H*.48),V(6.,1.54,H*.91),Warm);
        for(int i=0;i<3;i++)B.Block(V(-X*.98-1,0,-H*(.31+i*.148)),V(3.,2*Y*.945,.75),0xc39479);
        for(double s:{-1.,1.})
        {
            B.Block(V(0,s*(Y-17),.39),V(2*X-32,1.9,1.),0xffcd71);
            B.Block(V(s*(X-17),0,.39),V(1.9,2*Y-32,1.),0xffcd71);
        }
        return;
    }
    if(Form==1||Form==10)
    {
        B.Dossier(V::ZeroVector,2*X,2*Y,H,C,0);
        if(Form==10)
        {
            for(int i=0;i<4;i++)B.Block(V(-X+.2,-Y*.58,-.28*H-i*H*.128),V(2.,Y*.31,2.3),Warm);
            for(double s:{-.92,.92})B.Block(V(0,Y*s,1),V(2*X,4.,2.5),0x664356);
        }
        else
        {
            B.Round(V(.71*X,-Y,-H*.095),V(.36*X,38.,.17*H),5,Warm,1.);
            B.Round(V(0,0,.93),V(1.76*X,1.79*Y,2.65),2,Paper,.41);
            for(int i=0;i<6;++i)B.Block(V((.72-.105*i)*X,-.31*Y,2.48),V(2.6,Y*(i==2?.58:.88),.28),0xb78778);
            B.Clip(V(X*.72,.62*Y,6),.88,Red);
        }
        return;
    }
    if(Form==2)
    {
        B.Round(Middle,Size,46.,C,21.,12,7);
        B.Round(Zed(-H*.64),V(Size.X+3.,Size.Y+3.,4.),45,Mix(C,Nut,.46f),1.,0,7);
        for(int s:{-1,1})
        {
            Dots(B,V(-X+54,s*(Y-36),.82),V(X-54,s*(Y-36),.82),1.5,Mix(C,Paper,.69f));
            Dots(B,V(s*(X-35),-Y+51,.82),V(s*(X-35),Y-51,.82),1.5,Mix(C,Paper,.69f));
        }
        return;
    }
    if(Form==3)
    {
        B.Round(Middle-Zed(4),Size-V(20,29,0),19,Prussian,6);
        B.Round(Middle+Zed(4),V(Size.X,Size.Y,H*.87),21,C,11.,14,6);
        B.Round(Zed(-3.7),V(Size.X-31,Size.Y-31,7.4),18,Mix(C,Paper,.26f),3.);
        uint32 Print=Seed==12?Paper:Blue;
        double Length=FMath::Min(Y*.32,74.);
        if(Seed==12)
        {
            B.Line(Side(-Length)+Zed(.68),Side(Length)+Zed(.68),5,Print);
            for(int j:{-1,1})B.Line(V(0,j*Length,.68),V(26,j*Length,.68),5,Print);
        }
        else
        {
            for(int j:{-1,1})B.Line(V(19,0,.53),V(-14.,j*Length,.53),5.1,Print);
        }
        for(int j:{-1,1})
        {
            V P=V(0,j*Y*.62,-H);
            B.Line(P,P-Zed(134),19.,Storm,4);
            if(Seed==12)
            {
                V Old=P;
                for(int q=0;q<=48;q++)
                {
                    V A=P+About(q*UE_TWO_PI/8,37.,-q*3.6);
                    if(q)B.Line(Old,A,5.8,Warm,4);
                    Old=A;
                }
            }
        }
        return;
    }
    if(Form==4||Form==8||Form==12)
    {
        B.Round(Middle,Size,Form==4?21:7,C,Form==4?8:3);
        B.Round(Zed(-H*.77),V(Size.X+3.,Size.Y+3.,5),8,Form==8?Tin:Warm,2.,4);
        for(int s:{-1,1})
        {
            B.Block(V(0,s*(Y-12),.95),V(2*X-32,5,1.74),Form==12?Persimmon:0xe9cc8d);
            for(int k:{-1,1})
                B.Tube(V(k*(X-25),s*(Y-24),0.),V(k*(X-25),s*(Y-24),2.1),6,5,Pin,4,10);
        }
        return;
    }
    if(Form==5)
    {
        int Number=FMath::Clamp(FMath::RoundToInt(2.*Y/H),2,6);
        double R=Y/Number;
        for(int i=0;i<Number;++i)
        {
            V A(-X,-Y+(i*2+1)*R,-R);
            B.Tube(A,A+U(2*X),R,R,i==1?Mix(C,Paper,.32f):C,0,8);
            B.Tube(A-U(31),A,4.,R,0xf7ca81,0,8);
            B.Tube(A-U(42),A-U(31),1.,4.,Prussian);
            B.Tube(A+U(2*X-32),A+U(2*X-12),R+1.2,R+1.2,Dove,4);
            B.Tube(A+U(2*X-11),A+U(2*X+8),R,R,0xc14f46);
            for(double f:{.22,.65})B.Tube(A+U(2*X*f),A+U(2*X*f+8.),R+2.,R+2.,Prussian);
        }
        return;
    }
    if(Form==6)
    {
        B.Round(Middle,Size,12.,C,4.);
        int Rows=FMath::Clamp(FMath::CeilToInt(2*Y/133.),2,24);
        for(int j=0;j<Rows;j++)
        {
            double y=-Y+Y*(j*2+1)/Rows;
            B.Round(V(0,y,.54),V(2*X,Y*2./Rows-1.7,2.4),1.1,Mix(C,0xffd69a,.12f+.1f*Wave(j*14.1)),.5);
        }
        for(double s:{-1.,1.})
            B.Block(V(s*X,0,-.59*H),V(4,2*Y,H*.166),Nut);
        return;
    }
    if(Form==7)
    {
        B.Round(Middle-Zed(3),V(Size.X-10,Size.Y-10,H-1),11,0x243959,6.,14);
        B.Round(Zed(-H*.66),V(Size.X-1,Size.Y-1,16),10,0xcf935b,3.,16);
        B.Round(Zed(-H*.265),V(Size.X,Size.Y,.53*H),10,C,5.,15);
        for(int i=0;i<3;++i)
            B.Round(Zed(-H*.16-7*i),V(Size.X+1,Size.Y+1,2.),6,Mix(C,0x955338,.36f),.6);
        double Step=62.;
        for(double x=Step;x<X-13;x+=Step)for(int r:{-1,1})B.Block(V(x*r,0,.37),V(1.37,Size.Y-18,.57),0xc6b5a1);
        for(double y=Step;y<Y-13;y+=Step)for(int r:{-1,1})B.Block(V(0,y*r,.4),V(Size.X-18,1.37,.52),0xc6b5a1);
        B.Block(Zed(.37),V(1.37,Size.Y-18,.57),0xc6b5a1);
        B.Block(Zed(.34),V(Size.X-18,1.37,.52),0xc6b5a1);
        for(int r:{-1,1})B.Line(V(-X+10,(Y-16)*r,1),V(X-10,(Y-16)*r,1),2.37,Blue);
        return;
    }
    if(Form==9)
    {
        B.Round(Middle,Size,6.,C,3.);
        B.Round(Zed(-H*.85),V(2*X+3,2*Y+3,H*.08),6,Mix(C,Prussian,.45f),1.);
        return;
    }
    B.Round(Middle,Size,15.,C,6.);
    for(int r:{-1,1})B.Block(V(0,r*(Y-4),.84),V(Size.X-25,6,1.6),0xfac68c);
}
}
void Book::ShapePlatforms(bool Build)
{
    Joinery B;
    for(const auto& L:Decks)
    {
        FName Name=Token(TEXT("BoundShelf"),L.Id);
        if(Build)
        {
            // Properties of the finish only. Every platform keeps its original top,
            // world transform, support tests and landing radius.
            B.Family=L.Style==2?12:L.Style==6?13:L.Style==3||L.Style==4?14:L.Style==9?0:15;
            const bool Press=Ch==6&&L.Id>=10&&L.Id<=20;
            if(Press)Station::RingFile(B,L);
            else Station::DrawShelf(B,L);
            if(Ch==6)
            {
                // The pressure covers keep their exact block footprint. Each
                // reads as a vertical ring file pinched by a smaller mechanism.
                B.Local(V::ZeroVector);
                const double H0=L.Span.Z,X0=L.Span.X*.5,Y0=L.Span.Y*.5;
                if(L.Id==0||L.Id==3||L.Id==5||L.Id==6)
                {
                    const double Unit0=2*X0/FMath::Max(2,FMath::RoundToInt(2*X0/182));
                    for(double x=-X0+Unit0;x<X0-2;x+=Unit0)
                    {
                        B.Block(V(x,0,1.04),V(2.1,2*Y0-49,.85),0x28395b);
                        for(int j:{-1,1})
                            B.Tube({x,j*(Y0-34.),1.01},{x,j*(Y0-34.),2.24},4.6,4.3,0x966778,16,9);
                    }
                    for(int j:{-1,1})
                    {
                        B.Block({0,j*(Y0-12),1.21},V(2*X0,18,1.52),0x2b3652);
                        B.Line({14-X0,j*(Y0-19),1.17},{X0-14,j*(Y0-19),1.17},1.35,0x83bbba,3);
                        B.Round({0,j*(Y0-6.),-H0*.39},V(2*X0,22.,13),4,0xb86765,2.,16);
                    }
                }
                else if(L.Id==21)
                {
                    // The human-scale end of the executive desk. The existing
                    // fingers hover over a return inset into its outer lip.
                    // Top of a key = 244.55 cm. Lowest distal joint = 246.35.
                    // This rises and sinks with the same noninteractive slab.
                    const V Bed=V(5030.7,-14.,240.)-L.At;
                    B.Family=13;
                    B.Round(Bed-Zed(1.45),{31,58,5.2},2.3,0x59374b,1.1,13);
                    B.Round(Bed+Zed(1.99),{26.3,54.1,2.54},2.5,0x3f344c,.72,14);
                    B.Round(Bed+Zed(3.22),{23,51.2,.49},2.2,0x30263f,.22,14);
                    for(int row=0;row<6;row++)
                    {
                        for(int c=0;c<16;c++)
                        {
                            if(row==5&&c>4&&c<=10)continue;
                            bool SpaceKey=row==5&&c==4;
                            const double DY=SpaceKey?6.96:c;
                            const V CentreKey=Bed+V(-7.86+row*3.26,(DY-7.5)*3.0+(row%2?.24:0.),4.);
                            uint32 Dye=c==15&&row==1?0xde805b:(c==0||c==15||row==0||row==5)?0xb38468:0xffdfb6;
                            B.Round(CentreKey,V(2.86,SpaceKey?20.23:2.77,1.1),.42,Dye,.28,14,1);
                        }
                    }
                    for(int j:{-1,1})
                    {
                        B.Line(V(-77,j*131.,1.8),V(73,j*131.,1.8),.91,0xd39573,16);
                        B.Line(V(-77,j*136.,1.8),V(73,j*136.,1.8),.43,0xe6b777,16);
                    }
                }
            }
            if(Ch==4)
            {
                // Casings transform with the desk leaves, not with the camera.
                // An open knee well is preserved between each pair of runners.
                B.Local(V::ZeroVector);
                double X=L.Span.X*.5,Y=L.Span.Y*.5,Z=L.Span.Z;
                bool Bureau=L.Id==0||L.Id==10||L.Id==20||L.Id==30;
                bool Dial=L.Id==2||L.Id==13||L.Id==22;
                if(Bureau||Dial)
                {
                    double R=Dial?39.:67.;
                    B.Round(Zed(-Z+4),V(2*X+9,2*Y+9,14),12,0x4b2740,4.,13);
                    B.Round(Zed(-Z+17),V(2*X+3,2*Y+3,6),11,0xc58754,2.,16);
                    for(int k:{-1,1})
                    {
                        for(double d:{23.,36.})
                            B.Line(V(28-X,k*(Y-d),1.85),V(X-28,k*(Y-d),1.85),d>25?.79:1.64,0xe1a863,16);
                        B.Line(V(k*(X-25),25-Y,1.81),V(k*(X-25),Y-25,1.81),1.6,0xe1a863,16);
                        for(int j:{-1,1})
                        {
                            auto PinA=V(k*(X-32),j*(Y-32),2.);
                            B.Tube(PinA,PinA+Zed(2),8.6,8.6,0xffbf76,16,12);
                        }
                    }
                    if(Bureau)
                    {
                        for(int j:{-1,1})
                        {
                            V Q(0,j*(Y-93),-Z-63.);
                            B.Round(Q,V(2*X-63,158,118),14,0x623348,6.,13);
                            B.Round(Q-U(X-33.),V(16,139,91),6,0x854053,4.,13);
                            B.Line(Q-U(X-21.)-Side(34),Q-U(X-21.)+Side(34),7.,0xd58e59,16);
                            for(int k:{-1,1})
                            {
                                V C=Q+U(k*(X-113))-Zed(55.);
                                B.Tube(C-Zed(1857),C,R*.62,R,0x3d2945,13,8);
                                for(double r:{12.,51.,449.})
                                    B.Tube(C-Zed(r),C-Zed(r+14),R+8,R+8,0xba6d4e,16,8);
                            }
                        }
                    }
                    else
                    {
                        V Q=Zed(-Z);
                        B.Tube(Q-Zed(136),Q,31.,121.,0x384669,14,12);
                        B.Tube(Q-Zed(136),Q-Zed(116),45.,52.,0xc17c49,16,14);
                        B.Tube(Q-Zed(2110),Q-Zed(133),48.,31.,0x253658,16,12);
                    }
                }
                else if(L.Style==9||L.Style==4||L.Id>=23)
                {
                    // Inset paper stack and ferrules for the fit pieces.
                    B.Family=13;
                    auto M=L.Id==3||L.Id==4?0xa54940:L.Id>21?0x8f4d4b:0x27566a;
                    B.Round(Zed(-Z*.58),V(2*X+1.,2*Y+1.,Z*.27),12.,M,3.,13);
                    B.Round(Zed(-Z*.412),V(2*X+2.,2*Y+2.,6.),12.,0xf9b868,2.,16);
                    for(int j:{-1,1})
                        B.Line({19-X,j*(Y-15),1.8},{X-19,j*(Y-15),1.8},1.65,0xfad284,16);
                }
            }
            B.Finish(S,Name);
        }
        S.Hide(Name,!L.Active);
        if(!L.Active)continue;
        S.Pose(Name,L.At,L.Face);
    }
    if(Build)
    {
        // Two oversized pencil uprights held by a bent clip. The actual rung
        // centres are shared with the climb pose at each 40 cm contact.
        for(auto& L:Rungs)
        {
            V Across=(L.B-L.A).GetSafeNormal2D();
            V Sideways=Across.Cross(V::UpVector);
            V Start=L.A+Across*L.Depth;
            V Finish=Start+Zed(L.B.Z-L.A.Z);
            for(double j:{-1.,1.})
            {
                V A=Start+j*Sideways*43;
                B.Pen(A,Finish+Zed(198)+j*Sideways*43,10.4,Red);
                // The open return at each side is part of the pencil grip.
                // No crossbar projects through the character at the top.
                for(int n=1;n<=3;n++)
                {
                    const V Peg=Finish+Zed(40.*n-3.77);
                    const V Guide=Sideways*j;
                    B.Tube(Peg+Guide*26.2,Peg+Guide*43.,3.77,3.77,0xefc278,16);
                    B.Tube(Peg+Guide*25.9,Peg+Guide*28.6,4.13,4.26,0xc97846,16);
                    B.Tube(Peg+Guide*31.8,Peg+Guide*36.6,5.37,5.5,0xbd7147,16);
                }
            }
            // The animation loop is registered to the top surface. The
            // leading edge of the shoe rests on the upper tangent of a rod.
            int Count=FMath::FloorToInt((L.B.Z-L.A.Z-6.)/40.);
            for(int n=0;n<=Count;n++)
            {
                const V At=Finish-Zed(n*40.+3.77);
                B.Tube(At-43.*Sideways,At+43.*Sideways,3.77,3.77,n%3==0?Warm:Paper,16,14);
                for(double j:{-1.,1.})
                    B.Tube(At+Sideways*(j*29),At+Sideways*(j*36.),5.41,5.7,0xb9754f,16);
            }
            B.Finish(S);
        }
    }
}
}
