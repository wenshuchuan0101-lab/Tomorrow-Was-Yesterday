#include "ShiftDraw.h"
#include "ShiftMenuLayout.h"
#include "ShiftOffice.h"
#include "Styling/CoreStyle.h"
#include "Framework/Application/SlateApplication.h"
#include "Rendering/SlateRenderer.h"
#include "Fonts/FontMeasure.h"
#include "Engine/Engine.h"
#include "GameFramework/PlayerController.h"
#include "Kismet/GameplayStatics.h"
#include "Camera/PlayerCameraManager.h"
#include "Widgets/Layout/SBox.h"
#include "Blueprint/WidgetLayoutLibrary.h"
#define Z(A) FString(TEXT(A))
namespace
{
FVector2D LocalPointer(const FGeometry& Geometry,const FPointerEvent& Event)
{
    auto P=Geometry.AbsoluteToLocal(Event.GetScreenSpacePosition());
    auto S=Geometry.GetLocalSize();
    return {P.X*1600/FMath::Max(1.,(double)S.X),P.Y*900/FMath::Max(1.,(double)S.Y)};
}
}
int32 UShiftOverlay::NativePaint(const FPaintArgs&,const FGeometry& G,const FSlateRect&,FSlateWindowElementList& Out,int32 Base,const FWidgetStyle&,bool)const
{
    if(!IsValid(Owner))return Base;
    FShiftDraw D(*Owner,G,Out,Base+1);
    Owner->Hover=-1;
    Owner->Paint(D);
    return D.Layer+1;
}
FReply UShiftOverlay::NativeOnMouseButtonDown(const FGeometry& G,const FPointerEvent& E)
{
    if(Owner&&Owner->IsBlocked())
    {
        if(E.GetEffectingButton()==EKeys::RightMouseButton){Owner->Back();return FReply::Handled();}
        if(E.GetEffectingButton()==EKeys::LeftMouseButton){Owner->PointerClick(LocalPointer(G,E),true);return FReply::Handled().CaptureMouse(TakeWidget());}
    }
    return FReply::Unhandled();
}
FReply UShiftOverlay::NativeOnMouseButtonUp(const FGeometry& G,const FPointerEvent& E)
{
    if(Owner&&Owner->IsBlocked()&&E.GetEffectingButton()==EKeys::LeftMouseButton)
    {
        Owner->PointerClick(LocalPointer(G,E),false);
        return FReply::Handled().ReleaseMouseCapture();
    }
    return FReply::Unhandled();
}
FReply UShiftOverlay::NativeOnMouseMove(const FGeometry& G,const FPointerEvent& E)
{
    if(Owner&&Owner->IsBlocked()){Owner->PointerMove(LocalPointer(G,E));return FReply::Handled();}
    return FReply::Unhandled();
}
FReply UShiftOverlay::NativeOnMouseWheel(const FGeometry&,const FPointerEvent& E)
{
    if(Owner&&Owner->Page!=EPage::Play){Owner->MoveCursor(E.GetWheelDelta()>0?-1:1);return FReply::Handled();}
    return FReply::Unhandled();
}
FShiftDraw::FShiftDraw(AShiftDirector& D,const FGeometry& G,FSlateWindowElementList& In,int Base):Game(D),Out(In),Geo(G),Layer(Base)
{
    Scale=FVector2D(G.GetLocalSize())/FVector2D(1600,900);
    FontScale=FMath::Max(.2,FMath::Min(Scale.X,Scale.Y));
    Paper=FCoreStyle::Get().GetBrush("WhiteBrush");
    Game.Panel=FVector2D(G.GetLocalSize());
}
FLinearColor FShiftDraw::Ink(uint32 C,float A)
{
    FLinearColor T=FLinearColor::FromSRGBColor(FColor((C>>16)&255,(C>>8)&255,C&255));
    T.A=FMath::Clamp(A,0.f,1.f);return T;
}
FPaintGeometry FShiftDraw::Place(double X,double Y,double W,double H)const
{
    return Geo.ToPaintGeometry(FVector2f(Pt(W,H)),FSlateLayoutTransform(FVector2f(Pt(X,Y))));
}
void FShiftDraw::Box(double X,double Y,double W,double H,uint32 C,float A)
{
    if(W<=0||H<=0||A<.001f)return;
    FSlateDrawElement::MakeBox(Out,Layer++,Place(X,Y,W,H),Paper,ESlateDrawEffect::None,Ink(C,A));
}
void FShiftDraw::Rule(double X1,double Y1,double X2,double Y2,uint32 C,float Width,float Alpha)
{
    TArray<FVector2f> Points={FVector2f(Pt(X1,Y1)),FVector2f(Pt(X2,Y2))};
    FSlateDrawElement::MakeLines(Out,Layer++,Geo.ToPaintGeometry(),Points,ESlateDrawEffect::None,Ink(C,Alpha),true,FMath::Max(.7f,Width*FontScale));
}
void FShiftDraw::Poly(const TArray<FVector2D>& P,uint32 C,float A)
{
    if(P.Num()<3||A<.001f)return;
    auto& App=FSlateApplication::Get();
    auto Handle=App.GetRenderer()->GetResourceHandle(*Paper);
    TArray<FSlateVertex> Vert;TArray<SlateIndex> I;Vert.Reserve(P.Num());I.Reserve((P.Num()-2)*3);
    FColor Tint=Ink(C,A).ToFColorSRGB();
    for(int j=0;j<P.Num();j++)
    {
        Vert.Add(FSlateVertex::Make<ESlateVertexRounding::Disabled>(Geo.GetAccumulatedRenderTransform(),FVector2f(Pt(P[j].X,P[j].Y)),FVector2f(.5f,.5f),Tint));
        if(j>1){I.Add(0);I.Add(j-1);I.Add(j);}
    }
    FSlateDrawElement::MakeCustomVerts(Out,Layer++,Handle,Vert,I,nullptr,0,0);
}
void FShiftDraw::Oval(double X,double Y,double W,double H,uint32 C,float A,int Seg)
{
    TArray<FVector2D> P;P.Reserve(Seg);
    for(int i=0;i<Seg;i++){double T=i*2.*UE_PI/Seg;P.Emplace(X+W*FMath::Cos(T),Y+H*FMath::Sin(T));}
    Poly(P,C,A);
}
void FShiftDraw::Rect(double X,double Y,double W,double H,double Radius,uint32 C,float A)
{
    if(Radius<=.1){Box(X,Y,W,H,C,A);return;}
    double R0=FMath::Min(FMath::Min(W/2.,H/2.),Radius);
    TArray<FVector2D> P;
    for(int k=0;k<4;k++)for(int i=0;i<=6;i++)
    {
        double T=(k+i/6.)*UE_PI/2.;
        double X0=(k==0||k==3)?X+W-R0:X+R0,Y0=k<2?Y+H-R0:Y+R0;
        P.Emplace(X0+R0*FMath::Cos(T),Y0+R0*FMath::Sin(T));
    }
    Poly(P,C,A);
}
void FShiftDraw::Word(const FString& S,double X,double Y,float Size,uint32 C,int Align,bool Bold,float A,double Limit)
{
    if(S.IsEmpty()||A<=0)return;
    auto Font=FCoreStyle::GetDefaultFontStyle(Bold?"Bold":"Regular",FMath::Max(7,FMath::RoundToInt(Size*FontScale*.8f)));
    auto Metrics=FSlateApplication::Get().GetRenderer()->GetFontMeasureService();
    FVector2D Bounds=Metrics->Measure(S,Font);
    if(Limit>0 && Bounds.X>Limit*Scale.X)
    {
        Font.Size=FMath::Max(7.f,float(Font.Size*(Limit*Scale.X)/Bounds.X));
        Bounds=Metrics->Measure(S,Font);
    }
    auto Pos=Pt(X,Y);
    if(Align==1)Pos.X-=Bounds.X*.5;
    if(Align==2)Pos.X-=Bounds.X;
    auto Paint=Geo.ToPaintGeometry(FVector2f(Bounds+FVector2D(8,6)),FSlateLayoutTransform(FVector2f(Pos)));
    FSlateDrawElement::MakeText(Out,Layer++,Paint,S,Font,ESlateDrawEffect::None,Ink(C,A));
}
int FShiftDraw::Copy(const FString& T,double X,double Y,int Width,int Line,float Size,uint32 C)
{
    FString Row;int L=0;double Space=0;
    for(TCHAR Ch:T)
    {
        double Advance=(Ch<128?.61:1.07)*Size;
        if(Ch=='\n'||(Space+Advance>Width && !FString(TEXT("，。！？、）”")).Contains(FString::Chr(Ch))))
        {
            Word(Row,X,Y+L*Line,Size,C,0,false,1,Width);L++;Row.Reset();Space=0;
        }
        if(Ch!='\n'){Row.AppendChar(Ch);Space+=Advance;}
    }
    if(Row.Len()>0){Word(Row,X,Y+L*Line,Size,C,0,false,1,Width);++L;}
    return L;
}
bool FShiftDraw::Inside(double X,double Y,double W,double H)const
{
    auto Q=Game.Pointer;return Q.X>=X&&Q.Y>=Y&&Q.X<X+W&&Q.Y<Y+H;
}
bool FShiftDraw::Region(int32 Code,double X,double Y,double W,double H)
{
    bool Over=Inside(X,Y,W,H);
    if(Over)Game.Hover=Code;
    return Over;
}
bool FShiftDraw::Button(int32 Code,const FString& S,double X,double Y,double W,double H,bool Focus,bool On,bool Warm,float Alpha)
{
    const bool Over=On&&Region(Code,X,Y,W,H)&&(!ShiftMenu::Count(Game.Page)||Game.Cursor==Code);
    const bool Lit=On&&(Over||Focus);
    if(On)Rect(X,Y+3,W,H,8,0x182636,.16f*Alpha);
    Rect(X,Y,W,H,8,!On?0xd6cfc0:Lit?(Warm?0xaf472c:0x19545b):Warm?0xe16642:0xfff9e9,Alpha);
    Word(S,X+W*.5,Y+(H-33)*.5,25,Lit||Warm?0xfff7df:On?0x213945:0x7e817b,1,Lit,Alpha,W-22);
    if(Over)Box(X+15,Y+H-6,W-30,2,0xffca70,Alpha);
    return Over;
}
void FShiftDraw::Key(FString C,double X,double Y,double W)
{
    Rect(X,Y+4,W,39,7,0x849588);Rect(X,Y,W,38,7,0xfff5d9);
    Word(C,X+W/2,Y+4,23,0x203a46,1,true,1,W-7);
}
FVector2D FShiftDraw::Project(FVector World)const
{
    int32 W=0,H=0; Game.PC->GetViewportSize(W,H);
    FVector2D Pixel;
    if(!W||!H||!Game.PC->ProjectWorldLocationToScreen(World,Pixel,true))return {-1000,-1000};
    return FVector2D(Pixel.X*1600./W,Pixel.Y*900./H);
}
void FShiftDraw::Eye(double X,double Y,float S,float Ratio,uint32 Color,bool Watch)
{
    const double T=FMath::Clamp(Ratio,0.f,1.f);
    Oval(X,Y,S,S*.65,0x152638);
    Oval(X,Y,S*.93,S*.58,Color);
    if(T>.07)
    {
        Oval(X,Y,S*.78,S*.48*T,0xffecd5);
        Oval(X+(Watch?.11:-.11)*S,Y,S*.38*T,S*.425*T,0x272334);
        Oval(X+.21*S,Y-.16*S*T,S*.09*T,S*.09*T,0xffecca);
    }
    else
    {
        for(int i=-2;i<=2;i++)Rule(X+S*.26*i,Y+S*.13,X+S*.32*i,Y+S*.32,0x473847,1.6f);
        Rule(X-S*.65,Y,X,Y+S*.13,0x473847,3);
        Rule(X+S*.65,Y,X,Y+S*.13,0x473847,3);
    }
}
void FShiftDraw::Bird(double X,double Y,double K,double T,uint32 Top,uint32 Shade)
{
    const double Rise=FMath::Sin(T)*17;
    auto P=[=](double A,double B){return FVector2D(X+A*K,Y+B*K);};
    Poly({P(-14,9),P(-57,-56+Rise),P(14,-9)},Shade);
    Poly({P(-13,7),P(-62,-3),P(-51,13),P(5,18)},0x92a9ac);
    Poly({P(-40,2),P(-31,20),P(24,9),P(42,-21)},Top);
    Poly({P(-29,11),P(24,10),P(40,-20)},Shade);
    Poly({P(11,6),P(49,-19),P(36,-29)},Top);
    Poly({P(46,-22),P(61,-11),P(38,-16)},0xff9a54);
    Poly({P(-23,5),P(4,-76-Rise),P(11,5)},Top);
    Poly({P(-23,5),P(4,-76-Rise),P(-3,-15)},0xf6c69b);
    Rule(X-22*K,Y+6*K,X+10*K,Y+6*K,Shade,1.2f);
    Oval(X+38*K,Y-22*K,1.7*K,1.7*K,0x28293f);
}
void FShiftDraw::Badge(double X,double Y,double K,bool Old)
{
    Rect(X+5*K,Y+9*K,232*K,149*K,12*K,0x1e3547,.22f);
    Rect(X,Y,232*K,149*K,12*K,Old?0xf4e0b8:0xfff6dd);
    Rect(X,Y,232*K,34*K,7*K,Old?0xc96548:0x38636a);
    Box(X,Y+26*K,232*K,8*K,Old?0xc96548:0x38636a);
    Rect(X+99*K,Y+8*K,33*K,10*K,5*K,0x182c36);
    Box(X+20*K,Y+51*K,64*K,73*K,0xd4b698);
    Oval(X+51*K,Y+76*K,16*K,18*K,0x34475b);
    Oval(X+51*K,Y+111*K,24*K,12*K,0x34475b);
    Word(Old?Z("林  遥"):Z("实习生"),X+102*K,Y+48*K,19*K,0x243346,0,true);
    Word(Old?Z("04 / 17"):Z(" 0 8 "),X+102*K,Y+80*K,21*K,0xb24f37,0,true);
    for(int I=0;I<27;I++)Box(X+K*(100+I*4),Y+116*K,K*(I%3+1),K*12,0x39465a);
}
void FShiftDraw::Deck(double X,double Y,double W,double H,FString Label)
{
    Rect(X+16,Y+22,W,H,13,0x091524,.29f);
    Rect(X+9,Y+11,W,H,10,0xe49652);
    Rect(X,Y,W,H,9,0xf7eed8);
    Box(X,Y,W,6,0xe06842);
    Word(Label,X+38,Y+24,20,0x725948,0,true);
    Box(X+36,Y+65,W-72,1.4,0xbba788);
    for(int i=1;i<5;i++)Oval(X+12,Y+65+i*(H-64)/5,4,4,0x9b866b);
}
#undef Z
