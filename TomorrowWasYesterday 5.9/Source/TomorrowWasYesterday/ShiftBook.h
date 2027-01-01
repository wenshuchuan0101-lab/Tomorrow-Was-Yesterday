#pragma once
#include "ShiftJoinery.h"
#include "Components/SceneCaptureComponent2D.h"
#include "Engine/TextureRenderTarget2D.h"

namespace Notebook
{
using namespace ShiftTower;
namespace Loft { inline const V Sketcher(4324,1470,2693); }
constexpr uint32 Paper=0xfff0cb, Dove=0xf2dbc3, Red=0xc64838, Blue=0x28677e, Nut=0x693d4a;
constexpr uint32 Warm=0xffbb47, Persimmon=0xf66c3c, Prussian=0x202b49, Rose=0xeb8881, Glass=0x83d3c8;
constexpr double BodyHeight=165.;
constexpr double FootR=22.;
inline uint32 Rgb(float R,float G,float B){return int(R)*65536+int(G)*256+int(B);}
inline double Ease(double A){A=FMath::Clamp(A,0.,1.);return A*A*(3.-2.*A);}
inline double Inter(double T,double A,double B){return Ease((T-A)/(B-A));}
inline V Along(double X,double Y=0,double Z=0){return V(X,Y,Z);}
inline FName Token(const TCHAR* Source,int I,int J=-1){return OfficeSet::K(Source,I,J);}
inline double Gap(V A,V B){return V::Dist2D(A,B);}
inline double LerpD(double A,double B,double T){return FMath::Lerp(A,B,T);}
inline double DeltaAngle(double A,double B){return FMath::FindDeltaAngleDegrees(A,B);}
inline V2 FlatV(V Point){return {Point.X,Point.Y};}
struct Spine
{
    int Id=0;
    V At=V::ZeroVector;
    V Span=V(100);
    Rot Face=Rot::ZeroRotator;
    int Style=0;
    uint32 Colour=0;
    bool Active=true;
    bool Cloth=false;
    bool Rest=false;
    bool BlockHead=true;
    V Local(V P)const {return Face.UnrotateVector(P-At);}
    V World(V P)const {return At+Face.RotateVector(P);}
    V Up()const{return Face.RotateVector(V::UpVector);}
    double Surface(V P)const
    {
        V N=Up();
        return At.Z-(N.X*(P.X-At.X)+N.Y*(P.Y-At.Y))/FMath::Max(.04,N.Z);
    }
    bool Inside(V P,double Extra=0.)const
    {
        P.Z=Surface(P);auto A=Local(P);
        return FMath::Abs(A.X)<=Span.X*.5+Extra&&FMath::Abs(A.Y)<=Span.Y*.5+Extra;
    }
};
struct Margin
{
    V A,B;double Depth,Radius;int Id;
};
struct Book final: Instrument
{
    explicit Book(AShiftDirector& D):Instrument(D),T(F.Trip),N(G.R.Sketch),Ch(G.R.Chapter){}
    FOfficeTrip& T;
    FSketchbook& N;
    int Ch;
    TArray<Spine,TInlineAllocator<64>> Decks;
    TArray<Margin,TInlineAllocator<8>> Rungs;
    int Chapters()const override{return 6;}
    void Setup() override;
    void Time(float Dt) override;
    void Key(FKey Button) override;
    void Act(int32 Code) override;
    void Draw(FShiftDraw& Draw) override;
    void Stage(bool Build) override;
    bool Pointer(V2 At,bool Down,bool Move);
    void Count(FName Why,const FString& Text);
    FName Marking()const;
    void NewJournal(int Leaf);
    void ReadJournal();
    void PaintJournal(FShiftDraw& D);
    void Slide(float Dt);
    void MarkPoint(V A,int Ground);
    void Recall(bool Watched=false);
    void HoldMessage(int Id);
    void AdvanceStep(int What);
    bool GoHeld(FKey Key)const{return G.Held.Contains(Key);}
    bool OnBook()const{return N.Leaf||N.TurnTo||N.Turn>0;}
    bool Locked()const{return OnBook()||N.Exit!=0||T.Pause>0;}
    bool Close(V P,double R=144,double H=127)const{return Gap(T.Place,P)<R&&FMath::Abs(T.Place.Z-P.Z)<H;}
    double Seconds()const{return F.Seconds;}
    bool Ask()const{return G.AskedForHelp();}
    double AssistTime()const{return Assist()?1.29:1.;}
    void EchoAt(FShiftDraw& Draw,V P,bool Visible=true,const TCHAR* Symbol=TEXT("E"),float A=1.,float Radius=21.);
    void Whisper(FShiftDraw& Draw,const FString& Txt)const;
    void Stow();
    void Cover(bool Begin);
    void Refill();
    void Surface(float Dt);
    void Drive(float Dt);
    void LookOffice(bool Build);
    void SplitOffice(FShiftDraw& Draw);
    void ClearRoom();
    void CreatePanel(V At,V Goal,float Lens,int X,int Y,bool Orthographic=false);
    double Width()const;
    double Curtain(double X)const;
    double Fleck(V2 At,V2* Uv=nullptr)const;
    double Phase()const;
    double Ripple()const;
    bool OverWork(V2 At)const;
    
    void MaskedImage(FShiftDraw& D,float Alpha=1.f);
    void DropLights();
    // Centimetre-space common traversal, built from each chapter's own list of decks.
    Spine& Shelf(int Id,V Top,V Size,uint32 Hue,int Form=0,Rot Turn=Rot::ZeroRotator,bool Show=true);
    const Spine* Deck(int Id)const;
    void BuildPlan();
    void ShapePlatforms(bool Build);
    void Move(float Dt);
    void MoveBody(float Dt);
    void Leap();
    void HandleRung(float Dt);
    bool LatchOn();
    void Plant(int Id);
    void Cushion(V& Eye,V At) const;
    void SetOffset();
    void Lens(float Dt);
    void SceneCamera();
    void Character(bool Build);
    void PoseCast();
    void MoveCamera(V Eye,V At,float Field=66.);
    void Direction(float Dt);
    void ApplyGrade();
    void Compass(bool Build);
    V Target()const;
    bool Watchful()const;
    void Inkwell(bool Build);
    V TrailGoal()const;
    void TrailPlan();
    void TrailTime(float Dt);
    void TrailKey();
    void Trail(bool Build);
    void TrailUI(FShiftDraw& D);
    void DrawingPlan();
    void DrawingTime(float Dt);
    void DrawingKey();
    void Drawing(bool Build);
    void DrawingUI(FShiftDraw& D);
    void PaintBoard(bool Build);
    bool Scribble(V2 At,bool Down,bool Moving);
    void Commit(int Index);
    V DrawingGoal()const;
    void WordsPlan();
    void WordsTime(float Dt);
    void WordsKey();
    void Words(bool Build);
    void WordsUI(FShiftDraw& D);
    V WordsGoal()const;
    V Vantage(int I)const;
    double Converge(int I)const;
    void PalacePlan();
    void PalaceTime(float Dt);
    void PalaceKey();
    void Palace(bool Build);
    void PalaceUI(FShiftDraw& D);
    V PalaceGoal()const;
    void EscapePlan();
    void EscapeTime(float Dt);
    void EscapeKey();
    void Escape(bool Build);
    void EscapeUI(FShiftDraw& D);
    V EscapeGoal()const;
    bool LineOfSight(int I)const;
    double Shutter(int I)const;
    void Strings(bool Build);
    void Reunion(bool Build);
    void DiaryArt();
};
void StoryImage(FShiftDraw& D,UTexture* Bitmap,V2 Fit,V2 Span,float Alpha=1.f,uint32 Tint=0xffffff);
void PageCurl(FShiftDraw& D,UTexture* Bitmap,double A,double Fade,double Uplift);
void Pigment(FShiftDraw& D,UTexture* Surface,const TArray<FVector2D>& Pts,const TArray<FVector2D>& Texture,
    const TArray<FColor>& Colour,const TArray<SlateIndex>& Index);
FName SceneId(int Chapter);
}
