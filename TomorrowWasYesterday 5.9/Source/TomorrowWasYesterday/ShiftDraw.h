#pragma once
#include "CoreMinimal.h"
#include "Rendering/DrawElements.h"
#include "ShiftDirector.h"
class FShiftDraw
{
public:
    AShiftDirector& Game;
    FSlateWindowElementList& Out;
    const FGeometry& Geo;
    int32 Layer;
    FVector2D Scale;
    float FontScale;
    const FSlateBrush* Paper;
    FVector2D Pt(double X,double Y)const{return {X*Scale.X,Y*Scale.Y};}
    FPaintGeometry Place(double X,double Y,double W,double H)const;
    FShiftDraw(AShiftDirector& D,const FGeometry& G,FSlateWindowElementList& In,int Base);
    static FLinearColor Ink(uint32 C,float A=1);
    void Box(double X,double Y,double W,double H,uint32 C,float Alpha=1);
    void Rule(double X1,double Y1,double X2,double Y2,uint32 C,float Thickness=2,float Alpha=1);
    void Poly(const TArray<FVector2D>& Points,uint32 C,float Alpha=1);
    void Oval(double X,double Y,double W,double H,uint32 C,float A=1,int Segs=32);
    void Rect(double X,double Y,double Width,double Height,double Curve,uint32 C,float Alpha=1);
    void Word(const FString& S,double X,double Y,float Size,uint32 C,int Align=0,bool Bold=false,float A=1,double Limit=0);
    int Copy(const FString& S,double X,double Y,int Width,int Line,float Size,uint32 C);
    bool Inside(double X,double Y,double W,double H)const;
    bool Region(int32 Code,double X,double Y,double W,double H);
    bool Button(int32 Code,const FString& S,double X,double Y,double W,double H,bool Focus=false,bool On=true,bool Warm=false,float Alpha=1.f);
    void Key(FString S,double X,double Y,double Width=48);
    void Badge(double X,double Y,double K,bool Past);
    void Bird(double X,double Y,double K,double Time,uint32 Top=0xfff4d6,uint32 Shade=0xef946d);
    void City(double T);
    void Logo();
    void Hud();
    // Subdued, scene-local prompt and dialogue treatment for the default view.
    void QuietHud();
    void Haze(double X,double Y,double W,double H,float Amount=.55f,uint32 Shade=0x10151f);
    void Line(const FString& S,double X,double Y,float Size=24,float A=1,double W=850,
              uint32 Tone=0xfff5e5,int Align=1,bool Bold=false);
    void Arc(double X,double Y,double R,double Begin,double End,uint32 Color,float Weight=1.8f,float A=1);
    void Cue(const FString& Symbol,double X,double Y,float R=21,bool Lit=false,float A=1);
    bool Touch(int32 Code,const FString& Symbol,double X,double Y,double W,double H,bool Focus=false,bool On=true);
    void ImageVoice();
    void QuietStudy();
    void Phone();
    void Settings();
    void Journal();
    void ListeningDeck();
    void PunchCard();
    void Eye(double X,double Y,float Size,float Ratio,uint32 Color,bool Watch=true);
    void Deck(double X,double Y,double W,double H,FString Label);
    FVector2D Project(FVector World)const;
};
