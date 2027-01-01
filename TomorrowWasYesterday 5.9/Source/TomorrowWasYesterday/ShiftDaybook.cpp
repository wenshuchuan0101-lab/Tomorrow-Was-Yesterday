#include "ShiftStationery.h"
#include "Components/SceneCaptureComponent2D.h"
#include "Engine/TextureRenderTarget2D.h"
#include "Misc/CommandLine.h"

// One orthographic depth image of the paper theatre. It is private to the
// streamed miniature, cast only by its props. No office lights are replaced.
namespace OfficePress
{
static FLinearColor Axis(const V& A){return FLinearColor(A.X,A.Y,A.Z,1.f);}
bool UseDaybook(const AShiftScenery& S)
{
    if(!S.Dir||!S.EchoRoot)return false;
    if(FParse::Param(FCommandLine::Get(),TEXT("FlatPress")))return false;
    if(S.SceneKey==716||(S.SceneKey>=760&&S.SceneKey<769))return true;
    const auto& Id=S.Dir->R.Study.Id;
    return (S.SceneKey>=902&&S.SceneKey<=906)||Id=="LiftHouse"||Id=="Bearer"||Id=="Ledger"||Id=="Rota"||Id=="Ascent"||Id=="Banquet"||Id=="HourBank"||Id=="Imprint"||Id=="Portrait";
}
void PaintSun(AShiftScenery& S,V Local)
{
    auto* M=S.InkPass.Get();
    auto* Lamp=Cast<USceneCaptureComponent2D>(S.Parts.FindRef("SunView"));
    if(!M||!S.EchoRoot||!UseDaybook(S))return;
    const bool Wage=S.SceneKey==902;
    const int Pixels=Wage?2560:1280;
    bool Album=S.SceneKey>=760&&S.SceneKey<769;
    const float Width=Wage?8420.f:Album?1072.f:4224.f;
    const V Direction=(Wage?V(-.526,.716,-.991):Album?V(-.28,.47,-.97):V(.458,.57,-.884)).GetSafeNormal();
    const Rot Angle=Direction.Rotation();
    const V U=Angle.RotateVector(V::RightVector);
    const V Down=Angle.RotateVector(-V::UpVector);
    if(!Lamp)
    {
        Lamp=NewObject<USceneCaptureComponent2D>(S.EchoRoot);
        auto* Plate=NewObject<UTextureRenderTarget2D>(Lamp);
        Plate->bAutoGenerateMips=false;Plate->Filter=TF_Nearest;
        Plate->AddressX=Plate->AddressY=TA_Clamp;
        Plate->ClearColor=FLinearColor(10000.f,0,0,0);
        Plate->InitCustomFormat(Pixels,Pixels,PF_R32_FLOAT,true);
        Plate->UpdateResourceImmediate(true);
        Lamp->bCaptureEveryFrame=false;
        Lamp->bCaptureOnMovement=false;
        Lamp->TextureTarget=Plate;
        Lamp->ProjectionType=ECameraProjectionMode::Orthographic;
        Lamp->PrimitiveRenderMode=ESceneCapturePrimitiveRenderMode::PRM_UseShowOnlyList;
        Lamp->CaptureSource=ESceneCaptureSource::SCS_SceneDepth;
        Lamp->bAutoCalculateOrthoPlanes=false;
        Lamp->bUpdateOrthoPlanes=false;
        Lamp->OrthoWidth=Width;
        Lamp->MaxViewDistanceOverride=Wage?17200.f:9900.f;
        Lamp->ShowFlags.SetLighting(false);
        Lamp->ShowFlags.SetAtmosphere(false);
        Lamp->ShowFlags.SetPostProcessing(false);
        Lamp->ShowFlags.SetFog(false);
        Lamp->ShowFlags.SetAntiAliasing(false);
        Lamp->ShowFlags.SetTranslucency(false);
        Lamp->ShowFlags.SetDynamicShadows(false);
        Lamp->ShowFlags.SetMotionBlur(false);
        S.Track(Lamp,"SunView",S.EchoRoot->GetRootComponent());
        M->SetTextureParameterValue("Negative",Plate);
        M->SetVectorParameterValue("Horizontal",Axis(U));
        M->SetVectorParameterValue("Vertical",Axis(Down));
        M->SetVectorParameterValue("Along",Axis(Direction));
        M->SetScalarParameterValue("Pixels",Pixels);
        M->SetScalarParameterValue("WidthCM",Width);
        S.Times.Add("SunCount",-1);
        S.Times.Add("SunTime",-1);
        UE_LOG(LogTemp,Display,TEXT("NightShift | miniature sunlight %d, width %.0f"),Pixels,Width);
    }
    if(auto Hood=S.Parts.FindRef("CourierLamp"))
    {
        M->SetVectorParameterValue("LapLight",Axis(Hood->GetComponentLocation()));
        V Front=Hood->GetForwardVector();
        Front.Z=0;
        M->SetVectorParameterValue("SearchRay",Axis(Front.GetSafeNormal()-V(0,0,.355)));
    }
    const float Now=Album||S.SceneKey==716?S.Dir->UIClock:S.Dir->Clock;
    if(S.Times.FindRef("SunTime")==Now)return;
    S.Times.Add("SunTime",Now);
    if(S.Times.FindRef("SunCount")!=S.Scene.Num())
    {
        Lamp->ClearShowOnlyComponents();
        for(auto& Part:S.Scene)
        {
            if(auto* Prop=Cast<UPrimitiveComponent>(Part))
            {
                if(Prop->Bounds.SphereRadius>15600||Prop->ComponentHasTag("FilingSky")||(Wage&&Prop->ComponentHasTag("NoPencilShadow")))continue;
                Lamp->ShowOnlyComponent(Prop);
            }
        }
        S.Times.Add("SunCount",S.Scene.Num());
    }
    // Move in whole texels. A slow walk should not crawl across a printed word.
    const double Step=Width/Pixels;
    auto Center=[&](V Axis0){return Axis0*(Step*FMath::RoundToDouble(FVector::DotProduct(Local,Axis0)/Step));};
    if(Wage)Local=V(2740,2240,1810);
    const V At=S.Studio+Center(U)+Center(Down)+Direction*(FVector::DotProduct(Direction,Local)-(Wage?7930.:4200.));
    Lamp->SetWorldLocationAndRotation(At,Angle);
    M->SetVectorParameterValue("Easel",Axis(At));
    Lamp->CaptureSceneDeferred();
}
}
