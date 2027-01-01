#include "ShiftBook.h"
#include "ShiftFlow.h"
#include "Engine/World.h"
#include "Engine/Texture2D.h"
#include "Styling/SlateBrush.h"

namespace Notebook
{
// Both panels show the same world as the main view and the mask deforms
// only the area of overlap. Don't stretch desks, paper or the nib with the mask.
void Book::CreatePanel(V At,V Goal,float Lens,int X,int Y,bool Ortho)
{
    auto* Shot=NewObject<USceneCaptureComponent2D>(S.EchoRoot);
    auto* Panel=NewObject<UTextureRenderTarget2D>(&S);
    Panel->ClearColor=FLinearColor(.15f,.11f,.12f,1);
    Panel->bAutoGenerateMips=false;
    Panel->InitCustomFormat(X,Y,PF_B8G8R8A8,false);
    Panel->UpdateResourceImmediate(true);
    Shot->TextureTarget=Panel;
    Shot->bCaptureEveryFrame=true;
    Shot->bCaptureOnMovement=false;
    Shot->bAlwaysPersistRenderingState=true;
    Shot->CaptureSource=ESceneCaptureSource::SCS_FinalColorLDR;
    Shot->ShowFlags.SetMotionBlur(false);
    Shot->ShowFlags.SetDepthOfField(false);
    Shot->ShowFlags.SetLensFlares(false);
    Shot->ShowFlags.SetVignette(false);
    Shot->ShowFlags.SetFog(false);
    Shot->ShowFlags.SetScreenSpaceReflections(false);
    Shot->ShowFlags.SetVolumetricFog(false);
    if(Ortho)
    {
        Shot->ProjectionType=ECameraProjectionMode::Orthographic;
        Shot->OrthoWidth=Lens;
        if(Ch==3)
        {
            // At this point only the book, pencil and hinges have been built.
            // Reuse those components. There is no reason to render the far
            // skyline behind a full-frame, opaque drawing board.
            Shot->PrimitiveRenderMode=ESceneCapturePrimitiveRenderMode::PRM_UseShowOnlyList;
            for(auto& Part:S.Scene)
                if(auto* C=Cast<UPrimitiveComponent>(Part))Shot->ShowOnlyComponent(C);
            Shot->ShowFlags.SetAmbientOcclusion(false);
            Shot->ShowFlags.SetDynamicShadows(false);
        }
        Shot->bAutoCalculateOrthoPlanes=true;
        auto& PP=Shot->PostProcessSettings;
        PP.bOverride_AutoExposureMinBrightness=PP.bOverride_AutoExposureMaxBrightness=true;
        PP.AutoExposureMinBrightness=PP.AutoExposureMaxBrightness=.41f;
        PP.bOverride_AutoExposureBias=true;
        PP.AutoExposureBias=0;
        Shot->PostProcessBlendWeight=1;
    }
    else
    {
        Shot->FOVAngle=Lens;
        if(Ch==6)
        {
            // The chapter opens on ivory stationery. Separate the ink from
            // the divider without affecting any of the office lighting banks.
            auto& PP=Shot->PostProcessSettings;
            PP.bOverride_ColorContrast=PP.bOverride_ColorGain=true;
            PP.ColorGain=FVector4(.925,.924,.958,1.);
            PP.ColorContrast=FVector4(1.,1.,1.,1.256);
            PP.bOverride_ColorSaturation=true;
            PP.ColorSaturation=FVector4(.97,1.,.96,.96);
            Shot->PostProcessBlendWeight=1.f;
        }
        if(Ch==1)
        {
            auto& PP=Shot->PostProcessSettings;
            PP.bOverride_AutoExposureBias=true;
            // Keep the ink navy and the paper warm under the blue desk lamp.
            // This correction belongs to the document lens only.
            PP.bOverride_ColorGain=true;
            PP.ColorGain=FVector4(1.48,1.135,.843,1.);
            PP.bOverride_ColorContrast=true;
            PP.ColorContrast=FVector4(1.,1.,1.,1.091);
            PP.bOverride_ColorSaturation=true;
            PP.ColorSaturation=FVector4(1.,1.,1.,.92);
            PP.AutoExposureBias=-1.02f;
            Shot->PostProcessBlendWeight=1.f;
            // The whole field of the document camera lies within the
            // tabletop. Keep it out of the office and city draw lists.
            Shot->MaxViewDistanceOverride=408.f;
            Shot->ShowFlags.SetAmbientOcclusion(false);
            Shot->ShowFlags.SetDynamicShadows(false);
        }
    }
    Shot->SetRelativeLocationAndRotation(At,(Goal-At).Rotation());
    S.DeskLayer=Panel;S.DeskEye=Shot;
    S.Track(Shot,"WorkFeed",nullptr);
    if(auto* Base=LoadObject<UMaterialInterface>(nullptr,TEXT("/Game/NightShift/Six/M_WetEdge.M_WetEdge")))
    {
        S.Flow=UMaterialInstanceDynamic::Create(Base,S.EchoRoot);
        S.Flow->SetTextureParameterValue("Desk",Panel);
    }
    else UE_LOG(LogTemp,Error,TEXT("Wet Edge | UI material not loaded; using analytic coverage mesh."));
}
double Book::Width()const
{
    // Travel of the document centre, not the bounds of a scaled window.
    return 1600.*.207*FMath::Pow(FMath::Max(0.f,N.Mask),.626f);
}
double Book::Phase()const{return Seconds()*(G.Settings->Gentle?.34:.79);}
double Book::Ripple()const
{
    return Ch!=1||N.Ink<.0?0.:FMath::Sin(UE_PI*FMath::Clamp(N.Ink/.75,0.,1.));
}
double Book::Curtain(double Y)const
{
    return .412+.014*FMath::Sin(6.3*Y+.81*Phase())+.012*FMath::Cos(10.1*Y-Phase()*.42)+.006*FMath::Cos(22.*Y+.62*Phase());
}
// Mirror M_WetEdge at the click position. This avoids a readback from the
// GPU and leaves the visible robot side free, even in a narrow incursion.
double Book::Fleck(V2 At,V2* Uv)const
{
    V2 Pos=At/V2(1600.,900.);
    if(Ch==3)
    {
        if(Uv)*Uv=V2(At.X/768.,Pos.Y);
        return 1.-Inter(Pos.X,Curtain(Pos.Y)-.049,Curtain(Pos.Y)+.048);
    }
    if(N.Mask<=.00001f)return 0.;
    const auto& Tune=*GetDefault<UShiftFlow>();
    const double Area=FMath::Clamp(Tune.WorkArea,.68f,1.19f);
    const double Blur=FMath::Clamp(Tune.EdgeSoftness,.066f,.32f);
    const double Bend=FMath::Clamp(Tune.EdgeWarp,0.f,.185f);
    const double Aspect=FMath::Clamp(G.Panel.X/FMath::Max(1.,G.Panel.Y),1.23,2.5);
    const double M=N.Mask,t=Phase(),x=Pos.X*16./9.,y=Pos.Y;
    const double Scale=FMath::Pow(M,.626),Push=3.78*M+.24*Ripple();
    double a=FMath::Sin(4.5*x+1.38*y+t*.34-Push*.75)*FMath::Cos(2.15*x-4.1*y-t*.17);
    double b=FMath::Sin(7.4*y-2.96*x+1.32*Push-t*.38);
    double c=FMath::Cos(9.3*x+8.8*y+Push+t*.51);
    double d=FMath::Sin(18.8*y-11.2*x-1.52*Push-t*.60);
    double e=FMath::Cos(26.2*x+21.5*y+t*.56+Push)*FMath::Sin(7.*y-12.6*x-t*.24);
    double Curl=.91*a+.68*b+.46*c+.215*d+.126*e;
    double Rise=.77*x+.96*y+.084*x*y+.4*FMath::Max(0.,x-1.1)+.69*FMath::Max(0.,y-.73);
    double Fall=Area*(Scale*.834+.197*M)-Rise+Bend*Curl*Inter(Scale,.005,.65);
    double Edge=Blur*(.754+.26*Scale)*(.99+.173*b+.19*a);
    double Amount=Inter(Fall,-Edge,Edge)*Inter(Scale,0.,.115);
    V2 Photo=V2(.438,.485)+(Pos-V2(.207,.304)*Scale)*V2(Aspect/1.6,1.)*(.738+.044*(1-Scale));
    if(Uv)*Uv=Photo;
    return Amount*(1.-Inter(FMath::Max(Photo.X,Photo.Y),.929,1.0));
}
bool Book::OverWork(V2 At)const
{
    return At.X>=0&&At.Y>=0&&At.X<1600&&At.Y<900&&Fleck(At)>FMath::Min(.32, .32*Inter(FMath::Pow(double(N.Mask),.626),0.,.115));
}
void Book::MaskedImage(FShiftDraw& D,float Alpha)
{
    if(!S.DeskLayer||Alpha<=0||(Ch==1&&N.Mask<=0))return;
    if(S.Flow)
    {
        const auto& Tune=*GetDefault<UShiftFlow>();
        S.Flow->SetVectorParameterValue("Blot",FLinearColor(Tune.WorkArea,Tune.EdgeSoftness,Tune.EdgeWarp));
        S.Flow->SetVectorParameterValue("Motion",FLinearColor(N.Mask,Phase(),Ripple()));
        S.Flow->SetVectorParameterValue("ViewShape",FLinearColor(G.Panel.X/FMath::Max(1.,G.Panel.Y),Ch==3?768./900.:1.6,Ch==3?1.:0.));
        FSlateBrush B;
        B.SetResourceObject(S.Flow.Get());
        B.DrawAs=ESlateBrushDrawType::Image;
        B.ImageType=ESlateBrushImageType::FullColor;
        B.SetImageSize(FVector2f(1600,900));
        FSlateDrawElement::MakeBox(D.Out,D.Layer++,D.Place(0,0,1600,900),&B,ESlateDrawEffect::None,FLinearColor(1,1,1,Alpha));
        return;
    }
    TArray<V2> Pts,UV;
    TArray<FColor> Colours;
    TArray<SlateIndex> Index;
    constexpr int Ny=48,Nx=84;
    for(int j=0;j<=Ny;j++)for(int i=0;i<=Nx;i++)
    {
        V2 At(1600.*i/Nx,900.*j/Ny),Uv=V2::ZeroVector;
        int v=Pts.Num();
        double A=Fleck(At,&Uv);
        Pts.Add(At);UV.Add(Uv);
        Colours.Add(FColor(255,255,255,FMath::RoundToInt(255.*Alpha*A)));
        if(i>0&&j>0)Index.Append({SlateIndex(v-Nx-2),SlateIndex(v-Nx-1),SlateIndex(v),SlateIndex(v-Nx-2),SlateIndex(v),SlateIndex(v-1)});
    }
    Pigment(D,S.DeskLayer,Pts,UV,Colours,Index);
}
}
