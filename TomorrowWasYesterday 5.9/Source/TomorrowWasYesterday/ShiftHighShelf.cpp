#include "ShiftLateCoin.h"

namespace Notebook
{
using namespace Late;

void Book::TrailPlan()
{
    CheckLegacy(*this);
    const auto Add=[&](int i,V P,V Size,uint32 Colour,int Style=0,Rot R=Rot::ZeroRotator,bool Active=true)->Spine&
    {return Shelf(i,P,Size,Colour,Style,R,Active);};
    Add(0,{30,0,0},{690,700,98},Elm);
    Rungs.Add({{308,0,0},{496,0,1080},31.,111.,1});
    Add(1,{881,149,1080},{929,756,68},Pearl);
    Add(2,{998,643,1096},{255,345,11},Pearl,0,Rot(7.13,90,0));
    auto Key=[&](int i,V P,V Size,uint32 Hue)
    {
        if(N.Mark[KeyTone]==i)P.Z-=12.*N.Slider[Touch];
        Add(i,P,Size,Hue,1).Cloth=true;
    };
    Key(33,{1000,907,1112},{285,226,128},Celadon);
    Key(3,{1006,1175,1122},{299,296,151},Pearl);
    Key(34,{1308,1175,1188},{275,280,197},Celadon);
    Key(4,{1000,1490,1178},{293,322,197},Celadon);
    Add(31,Control-Zed(20*Ease(FMath::Clamp(double(N.Slider[DogTime])/.7,0.,1.))),{273,500,149},Petrol,1).Cloth=true;
    Key(5,CKey,{283,343,239},N.Mark[Copy]?Celadon:Pearl);
    Key(6,VKey,{289,341,264},N.Mark[Paste]?Celadon:Pearl);
    const double FoldAngle=81.*(1.-Ream(N));
    const V PasteBase(1000,2760,1306);
    Rot Pasted(FoldAngle,-90,0);
    auto& Bridge=Add(7,PasteBase+Pasted.Vector()*211.,{422,259,13},Pearl,2,Pasted,N.Slider[PasteTime]>.973);
    Bridge.Cloth=true;
    // Match the porcelain profile to the landing span. Leave less than the
    // foot radius at the Delete riser so walking into it cannot drop a foot
    // below the keybed. The channel beyond the red stop still needs a jump.
    Add(9,{1011,2935,1306},{311,344,195},Celadon,1);
    Key(8,DeleteKey,{292,324,275},Brick);
    Add(28,{1128,3168,1732},{687,108,589},Brick,3,Rot::ZeroRotator,N.Slider[EraseTime]<.81f);
    Add(10,{1021,3427,1390},{322,390,273},Pearl,1);
    Add(11,Enter,{312,326,13},Pearl,2,Rot(0,52,0));
    // The break before the actual glass is intentionally empty.
    Add(13,MouseAt,{466,364,179},Petrol);
    Add(14,{2546,3281,1547},{264,242,84},Pearl);
    Add(15,{2881,3260,1624},{406,376,94},Petrol);
    const Rot Beam(Spring(N),-90,0);
    const V Pivot(2860,3074,1624);
    auto& Shaft=Add(16,Pivot+Beam.Vector()*309.,{625,156,99},Star,4,Beam);
    Shaft.Cloth=true;
    Add(12,Pivot+Beam.Vector()*755.,{278,155,99},Star,4,Beam).Cloth=true;
    Add(17,{2860,1786,1930},{393,337,48},Celadon);
    Add(18,Mug,{344,493,398},Elm);
    Add(19,{2860,1051,2480},{339,322,23},Sprout,6);
    Add(20,{3080,820,2540},{316,286,20},ShadeLeaf,6);
    Add(21,{3114,520,2600},{307,302,21},Sprout,6);
    Rungs.Add({{3166,520,2600},{3344,520,3050},31.,126.,22});
    Add(22,{3530,355,3050},{510,681,66},Pearl);
    const Rot Turn(72.*(1.-Ease(N.Slider[Gate])),0,0);
    Add(23,FolderPivot+Turn.Vector()*249.,{503,335,27},Brick,7,Turn,N.Slider[Gate]>.966f).Cloth=true;
    Add(24,V(4433,355,3050+510.*LiftOut(N)),{330,372,38},Pearl,8).Cloth=true;
    Add(25,{4804,415,3560},{449,642,64},Pearl);
    const double t=ArcTime(N.Slider[Sail]);
    Add(26,Course(t),{478,293,72},Pearl,9,Rot(0,BoatHeading(t),Roll(t))).Cloth=true;
    Add(27,{4792,4540,3560},{1058,1090,150},Pearl);
}
namespace Late
{
void FirstLoad(Book& B)
{
    auto& N=B.N;
    N.Mark[Edition]=Current;N.Mark[KeyTone]=-1;N.Mark[Signal]=-1;
    N.Mark[BeforeFall]=-1;
    B.T.Track=V(-513,-80,284); B.T.Aim=V(253,0,211);
}
void CheckLegacy(Book& B)
{
    if(Good(B.N))return;
    // The old chair circuit used several of the same indices. Preserve the
    // user's completed book pages, map the previous checkpoints to safe land.
    auto& T=B.T;
    int Old=T.Stage;
    B.N.Mark.Init(0,20); B.N.Slider.Init(0,20); FirstLoad(B);
    B.N.Afoot=true; B.N.Stuck=false; B.N.Exit=0;
    B.N.Held=0; T.Fly=T.Jumped=false; T.Zoom=T.Pause=0; T.Speed=V::ZeroVector;
    T.Pivot=V::ZeroVector;T.Yaw=0;
    auto& M=B.N.Mark;auto& L=B.N.Slider;
    int Node=0;V P=V::ZeroVector;
    if(Old>=1)
    {
        M[Prologue]=2;L[PageTime]=4;Node=1;P=V(714,85,1080);
        T.Yaw=77;
    }
    if(Old>=4)
    {
        M[Dog]=2;M[Copy]=M[Paste]=M[Erase]=1;
        L[DogTime]=L[PasteTime]=L[EraseTime]=L[CopyTime]=1.5f;
        Node=10;P=V(1021,3435,1390);
    }
    if(Old>=6)
    {
        M[Portal]=Across;M[Dog]=3;L[ToCup]=.91f;Node=15;P=V(2881,3260,1624);T.Yaw=-90;
    }
    if(Old>=7)
    {
        M[Air]=2;L[DogBeat]=1.85f;Node=22;P=V(3530,355,3050);T.Yaw=0;
    }
    if(Old>=8)
    {
        M[Clasp]=M[Ferry]=1;
        L[Gate]=L[Hoist]=L[Fold]=L[Sail]=1.f;
        Node=27;P=V(4780,4180,3560);T.Yaw=90;
    }
    T.Place=T.Check=P; T.Ground=T.CheckDeck=Node; M[Signal]=Node;T.Track=V::ZeroVector;
    B.N.Bounce=0;B.N.Coyote=.12f; B.N.Standby=V::ZeroVector;
    UE_LOG(LogTemp,Display,TEXT("Late Coin | upgraded former shelf checkpoint %d to %d"),Old,Node);
}
void Restore(Book& B)
{
    auto& T=B.T;auto& N=B.N;
    if(!Good(N))return;
    int i=Route(T.CheckDeck);
    N.Mark[Signal]=T.CheckDeck;
    N.Mark[Portal]=i>=13?Across:Outside;
    N.Mark[Air]=i>=19?2:0;
    N.Mark[OpenPage]=0;
    N.Mark[Prologue]=i>=1?2:0;
    N.Slider[PageTime]=i>=1?4.f:0.f;
    N.Mark[Paid]=0;N.Slider[PaidTime]=0;
    if(i<25)N.Slider[Hoist]=0;
    if(i<27){N.Slider[Sail]=0;N.Slider[Fold]=0;N.Mark[Ferry]=0;}
    N.Mark[Dog]=i>=13?3:N.Mark[Erase]?2:i>=4?1:0;
    N.Slider[DogTime]=N.Mark[Dog]?2.f:0;
    N.Mark[KeyTone]=-1;N.Slider[Touch]=0;N.Mark[BeforeFall]=-1;
    N.Slider[WindTime]=N.Slider[PortalTime]=0;
    N.Slider[Playhead]=i>=25?1.f:0.f;
    N.Slider[ToKeys]=i>=4?1.73f:0.f;
    N.Slider[ToCup]=i>=17?2.85f:i>=15?.91f:0.f;
    N.Slider[DogBeat]=i>=21?1.85f:i>=20?.56f:0.f;
    N.Slider[BarkDelay]=.8f; T.Track=V::ZeroVector;
    N.Relax=0;N.Slider[Clockwise]=0;N.Slider[Rock]=0;N.Walk=0;N.Idle=0;
    T.Yaw=i>=15&&i<21?-90:i>=22&&i<25?0:i>=1&&i<12?90:0;
    B.S.Times.Remove("PupTime");B.S.Times.Remove("MintTick");
    B.G.MouseHeld=B.G.MenuPress=false;B.G.Held.Reset();B.G.DragAmount=0;
    B.BuildPlan();B.Plant(T.CheckDeck);B.SetOffset(); Follow(B,0);
}
int GoalId(const Book& B)
{
    const auto& N=B.N;const auto& T=B.T;
    const auto& M=N.Mark;
    const int id=T.Ground>=0?T.Ground:(M[Signal]>=0?M[Signal]:T.CheckDeck);
    if(!M[Prologue])return 0;
    if(M[Paid])return 27;
    if(M[Ferry]||id==27)return 27;
    if(M[Clasp])return id<=22?23:id==23?24:id==24?25:26;
    if(M[Air]==2)return id==19?20:id==20?21:id==21?21:22;
    if(M[Portal]==Across)
    {
        if(id==13)return 14;
        if(id==14)return 15;
        if(id==15||id==16)return 12;
        if(id==12)return 17;
        return 18;
    }
    if(M[Erase])return id==8||id==9?10:11;
    if(M[Paste])return id==6?7:id==7?9:8;
    if(M[Copy])return 6;
    if(id==0||id==1)return 2;
    if(id==2)return 33;
    if(id==33)return 3;
    if(id==3||id==34)return 4;
    if(id==4||id==31)return 5;
    return 5;
}
}
V Book::TrailGoal()const
{
    if(T.Fly&&Rungs.IsValidIndex(T.Landing))return Rungs[T.Landing].B;
    int id=GoalId(*this);
    if(id==0)return V(308,0,40);
    if(id==21&&T.Ground==21)return V(3166,520,2761);
    if(id==11)return GlassAt(.25,.82);
    if(id==27)return Envelope;
    if(auto L=Deck(id))return L->At;
    return T.Place+V(195,0,66);
}
void Book::TrailKey()
{
    if(LatchOn())return;
    if(T.Ground==12||T.Ground==10||T.Ground==11){Leap();return;}
    if(T.Ground==27&&Close(Envelope,190)&&!N.Mark[Paid])
    {
        T.Respite=T.Place;N.Mark[Paid]=1;N.Slider[PaidTime]=0;
    }
    if(T.Ground==26)N.Mark[Ferry]=1;
}
void Book::TrailTime(float Dt){Late::Step(*this,Dt);}
void Book::TrailUI(FShiftDraw& D)
{
    if(!Good(N))return;
    if(N.Mark[Prologue]==1||N.Mark[Prologue]==2)
    {
        double h=N.Slider[PageTime];
        double Dark=Inter(h,.81,1.03)*(1.-Inter(h,1.63,2.13));
        if(Dark>.002)D.Box(0,0,1600,900,0x16101c,float(Dark));
        if(h>1.61&&h<2.58)
        {
            const double q=Inter(h,1.64,2.58);
            for(int j=0;j<2;++j)
            {
                TArray<V2> Lid;
                double c=j?900.:0.;
                Lid.Add(V2(0,c));Lid.Add(V2(1600,c));
                for(int i=40;i>=0;--i)
                {
                    double t=i/40.;
                    double extent=450.*(1.-q)+127.*FMath::Square(2*t-1.)*BlendAt(q);
                    Lid.Add(V2(1600.*t,c+(j?-extent:extent)));
                }
                D.Poly(Lid,0x16101c,1.-q);
            }
        }
    }
}
void Book::Trail(bool Build)
{
    if(Build){SkylineSet(*this);BuildDesk(*this);}
    Clockwork(*this,Build);
    ScreenUpdate(*this,Build);
    WakeShot(*this,Build);
    CastPup(*this,Build);
    Wind(*this,Build);
}
}
