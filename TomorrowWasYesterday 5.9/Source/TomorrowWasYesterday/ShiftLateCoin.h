#pragma once
#include "ShiftBook.h"

// The paid-out route is folded back twice: keys to the right, steam to
// the left, then the transparent ruler above both. +X looks into the desk.
namespace Notebook::Late
{
enum MarkSlot { Prologue, Copy, Paste, Erase, Dog, Portal, OpenPage, ReadPages,
    Air, Clasp, Ferry, Paid, BeforeFall, KeyTone, Signal, FirstRide, Stamp, Pose0, Seen, Edition };
enum SlideSlot { PageTime, CopyTime, PasteTime, EraseTime, DogTime, PortalTime,
    WindTime, Rock, Gate, Hoist, Fold, Sail, PaidTime, BarkDelay, Touch, Clockwise,
    Playhead, ToKeys, ToCup, DogBeat };
enum Monitor { Outside, Diving, Reading, ComingOut, Across };
constexpr int Current=2902;
constexpr uint32 Pearl=0xffefce, Celadon=0x79bbaa, SeaGlass=0x339797, Star=0xffbf31, Lemon=0xffdc88,
    Brick=0xdb5942, Petrol=0x245461, Iron=0x293746, Brass=0xb67a38, Elm=0x8a5546,
    SeaInk=0x183947, SlateBlue=0x53628f, Sprout=0x8db533, ShadeLeaf=0x327750;
constexpr float Matte=0, Lit=2, Alloy=4, Linen=12, Wood=13, Keys=14, Pulp=15,
    BrassEdge=16, Ceramic=17, LightSheet=18, Skyline=20, Cloud=21, Water=22,
    Minted=23, Vapour=24, Screen=25, Veins=26, GoldGlow=27, Pupil=28, Silk=29;
inline const V ScreenAt(1790,4480,2045),MouseAt(2210,3290,1500),Mug(2860,1380,1930),
    Rudder(4800,948,3560),Envelope(4780,4590,3560),FolderPivot(3780,355,3050),
    CKey(1000,1830,1258),VKey(1000,2190,1306),DeleteKey(1325,2930,1370),
    Control(1340,1670,1170),Enter(1170,3735,1390),Dock(4800,3820,3560),
    Heater(2840,1570,1930);
inline const Rot ScreenFace(0,67.,0);
constexpr double FW=1860.,FH=1046.25;
inline V GlassAt(double u,double v,double d=0.){return ScreenAt+ScreenFace.RotateVector(V(-d,(u-.5)*FW,(.5-v)*FH));}
inline V Course(double t){return V(4800.+444.*Wave(t*UE_PI),948.+2872.*t,3560.);}
inline double BoatHeading(double t){return FMath::RadiansToDegrees(FMath::Atan2(2872.,444.*UE_PI*FMath::Cos(t*UE_PI)));}
inline double Roll(double t){return 2.1*Wave(9.*t)*Wave(UE_PI*t);}
inline double ArcTime(double t){return Ease(t);}
inline V PuppyIn(int I,V A){return A+(I==0?V(0,70,0):I==31?V(0,0,0):V(59,22,0));}
inline V Quad(V A,V B,V C,double u){return FMath::Lerp(FMath::Lerp(A,B,u),FMath::Lerp(B,C,u),u);}
inline bool Halt(const FSketchbook& N){return N.Mark[Prologue]==1||(N.Mark[Portal]>Outside&&N.Mark[Portal]<Across)||N.Mark[Air]==1||N.Mark[Paid]>0;}
inline V FerryAt(const FSketchbook& N){return Course(ArcTime(N.Slider[Sail]));}
inline double Flexion(const FSketchbook& N){return 7.7*Wave((.84-N.Relax)*15.6)*N.Relax-3.6*N.Slider[Clockwise];}
inline bool Good(const FSketchbook& N){return N.Mark.Num()>=20&&N.Slider.Num()>=20&&N.Mark[Edition]==Current;}
inline int Route(int Id)
{
    if(Id==34||Id==33)return 3;
    if(Id==31)return 4;
    if(Id==9)return 8;
    if(Id==8)return 9;
    if(Id==12)return 16;
    return Id;
}
inline double LiftOut(const FSketchbook& N){return Ease(N.Slider[Hoist]);}
inline double Ream(const FSketchbook& N){return Ease(N.Slider[PasteTime]);}
inline double Open(const FSketchbook& N){return Ease(N.Slider[EraseTime]);}
inline double Wake(const FSketchbook& N){return N.Mark[Prologue]==2?Inter(N.Slider[PageTime],1.65,2.75):0.;}
inline double Spring(const FSketchbook& N){return -2.5+Flexion(N);}
inline V FoilTurn(double Rad,double Height){return V(.0,Rad,Height);}
inline FName Id(const TCHAR* Prefix,int i){return Token(Prefix,i);}
inline double BlendAt(double u){return FMath::Sin(UE_PI*FMath::Clamp(u,0.,1.));}
inline V Color3(uint32 t){return V(double((t>>16)&255),double((t>>8)&255),double(t&255));}
V Reward(const Book& B);
int GoalId(const Book& B);
void BuildDesk(Book& B);
void Clockwork(Book& B,bool Build);
void CastPup(Book& B,bool Build);
void CoinShot(Book& B,bool Build);
void ScreenUpdate(Book& B,bool Build);
void SkylineSet(Book& B);
void Wind(Book& B,bool Build);
void WakeShot(Book& B,bool Build);
void Album(Book& B,bool Build);
bool Click(Book& B,V2 P,bool Down,bool Move);
void LeaveScreen(Book& B);
void Follow(Book& B,float Dt);
void Frame(Book& B);
void Restore(Book& B);
void FirstLoad(Book& B);
void CheckLegacy(Book& B);
void MonitorKey(Book& B,FKey K);
void Step(Book& B,float Dt);
}
