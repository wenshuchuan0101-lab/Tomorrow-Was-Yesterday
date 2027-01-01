#include "ShiftDirector.h"
#include "ShiftDraw.h"
#include "Engine/GameViewportClient.h"
#include "Engine/TextureRenderTarget2D.h"
#include "Engine/World.h"
#include "Slate/SceneViewport.h"
#include "RenderingThread.h"
#include "RHICommandList.h"
#include "Styling/SlateBrush.h"
#include <atomic>

// A short optical dissolve from the outgoing in-game camera. Capture just
// the local SDR scene, before Slate, never an editor window or a desktop.
// No disk capture, CPU readback, input lock, additional view or saved state.
struct FShiftHoldFrame
{
    bool Title=false;
    bool Seat=false;
    float Stamp=-1.f;
    std::atomic<bool> HasImage{false};
};

void AShiftDirector::ObserveCuts(bool Enable)
{
    if(auto* Client=GetWorld()?GetWorld()->GetGameViewport():nullptr)
    {
        Client->OnDrawn().RemoveAll(this);
        if(Enable&&!IsRunningDedicatedServer()&&!FParse::Param(FCommandLine::Get(),TEXT("OfficeHardCuts")))
            Client->OnDrawn().AddUObject(this,&AShiftDirector::HoldScenery);
    }
    if(!Enable){LastShot=nullptr;DissolveFrame.Reset();}
}

void AShiftDirector::HoldScenery()
{
    const bool Title=Page==EPage::Main;
    const bool Low=!Title&&Page==EPage::Play&&Current==EShift::Pocket&&CarryPhase==4;
    // The morning preset changes immediately after seating. Hold the last
    // stationary view through the change in window light, below the live HUD.
    // A direct resume at the desk has no preceding view to borrow.
    const bool SeatView=Page==EPage::Play&&((Current==EShift::Chair&&GetStage()==10)||
        (Current==EShift::Pocket&&R.Time<.001f&&DissolveFrame&&DissolveFrame->Seat));
    if(!Title&&!Low&&!SeatView)
    {
        // Retain the plate only through the first few frames at the
        // destination. Skips, resumes and retries never borrow a stale shot.
        if(!DissolveFrame)return;
        const bool Landing=DissolveFrame->Title ?
            Current==EShift::Envelope&&R.Part==0&&R.Time<.52f :
            DissolveFrame->Seat ?
                Page==EPage::Play&&Current==EShift::Pocket&&R.Time<.41f&&!MouseHeld&&CarryPhase==0 :
                Current==EShift::Attention&&R.Time<.32f;
        if(!Landing||UIClock-DissolveFrame->Stamp>.72f)
        {
            LastShot=nullptr;
            DissolveFrame.Reset();
        }
        return;
    }

    auto* Client=GetWorld()->GetGameViewport();
    FSceneViewport* View=Client?Client->GetGameViewport():nullptr;
    if(!View||View->IsHDRViewport()||GIsHighResScreenshot)return;
    const FIntPoint Size=View->GetSizeXY();
    EPixelFormat Format=View->GetSceneTargetFormat();
    if(Format!=PF_A2B10G10R10&&Format!=PF_B8G8R8A8&&Format!=PF_R8G8B8A8)return;
    if(Size.X<200||Size.Y<100||Size.X>5120||Size.Y>2880)return;
    if(!LastShot||LastShot->SizeX!=Size.X||LastShot->SizeY!=Size.Y||LastShot->GetFormat()!=Format||
       !DissolveFrame||DissolveFrame->Title!=Title||DissolveFrame->Seat!=SeatView)
    {
        LastShot=NewObject<UTextureRenderTarget2D>(this);
        LastShot->bAutoGenerateMips=false;
        LastShot->ClearColor=FLinearColor::Transparent;
        LastShot->AddressX=LastShot->AddressY=TA_Clamp;
        LastShot->InitCustomFormat(Size.X,Size.Y,Format,true);
        LastShot->UpdateResourceImmediate(false);
        DissolveFrame=MakeShared<FShiftHoldFrame,ESPMode::ThreadSafe>();
        DissolveFrame->Title=Title;DissolveFrame->Seat=SeatView;
    }
    // The menu is a distant vista. Bound the cost on high refresh monitors.
    if(Title&&UIClock-DissolveFrame->Stamp<.045f)return;
    auto* Dest=LastShot->GameThread_GetRenderTargetResource();
    if(!Dest)return;
    DissolveFrame->Stamp=UIClock;

    // OnDrawn runs inside FViewport::Draw, after the world renderer and
    // before EnqueueEndRenderFrame. Keep both resources in that command stream.
    ENQUEUE_RENDER_COMMAND(ShiftHoldView)(
        [View,Dest,Ready=DissolveFrame](FRHICommandListImmediate& Cmd)
    {
        FRHITexture* From=View->GetRenderTargetTexture().GetReference();
        FRHITexture* To=Dest->GetRenderTargetTexture().GetReference();
        if(!From||!To||From->GetFormat()!=To->GetFormat()||
           From->GetDesc().Extent!=To->GetDesc().Extent||From->GetDesc().NumSamples!=1)return;
        Cmd.Transition(FRHITransitionInfo(From,ERHIAccess::Unknown,ERHIAccess::CopySrc));
        Cmd.Transition(FRHITransitionInfo(To,ERHIAccess::Unknown,ERHIAccess::CopyDest));
        Cmd.CopyTexture(From,To,FRHICopyTextureInfo());
        Cmd.Transition(FRHITransitionInfo(To,ERHIAccess::CopyDest,ERHIAccess::SRVMask));
        Cmd.Transition(FRHITransitionInfo(From,ERHIAccess::CopySrc,ERHIAccess::RTV));
        Ready->HasImage.store(true);
    });
}

void AShiftDirector::DissolveScenery(FShiftDraw& D,bool Title)
{
    if(!LastShot||!DissolveFrame||Title!=DissolveFrame->Title||!DissolveFrame->HasImage.load())return;
    if(UIClock-DissolveFrame->Stamp>.72f||Page!=EPage::Play)return;
    if(DissolveFrame->Seat!=(Current==EShift::Pocket))return;
    const float Duration=Title?.45f:DissolveFrame->Seat?.36f:.26f;
    float Mix=1.f-FMath::SmoothStep(0.f,Duration,R.Time);
    if(Mix<.004f)return;
    FSlateBrush Photo;
    Photo.SetResourceObject(LastShot.Get());
    Photo.DrawAs=ESlateBrushDrawType::Image;
    Photo.ImageType=ESlateBrushImageType::FullColor;
    Photo.SetImageSize(FVector2f(LastShot->SizeX,LastShot->SizeY));
    FSlateDrawElement::MakeBox(D.Out,D.Layer++,D.Place(0,0,1600,900),&Photo,
        ESlateDrawEffect::IgnoreTextureAlpha|ESlateDrawEffect::NoGamma,FLinearColor(1,1,1,Mix));
}