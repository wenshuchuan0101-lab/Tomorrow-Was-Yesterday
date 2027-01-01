#include "ShiftPieces.h"
#include "Engine/StaticMeshActor.h"
#include "Engine/SkeletalMesh.h"
#include "Animation/AnimSequence.h"
#include "Animation/AnimSingleNodeInstance.h"
#include "Camera/CameraActor.h"
#include "Camera/CameraComponent.h"
#include "LevelSequencePlayer.h"
#include "ProceduralMeshComponent.h"
#include "Materials/MaterialInstanceDynamic.h"

using namespace OfficeSet;
namespace
{
    // The plate rides the existing 10.2 by 13.7 cm tray. We don't start a
    // duplicate sequence. Attach to the component that already owns the cue,
    // not a world-space clock, so pauses and fast machines stay in register.
    void NumberTheSeat(AShiftScenery& S)
    {
        auto* Face=LoadObject<UMaterialInterface>(nullptr,TEXT("/Game/NightShift/Press/M_VisitorPass.M_VisitorPass"));
        if(!Face)return;
        UStaticMeshComponent* Holder=nullptr;
        for(TActorIterator<AStaticMeshActor> I(S.GetWorld());I;++I)
        {
            if(!I->ActorHasTag("DualArticlePart")||V::Dist(I->GetActorLocation(),V(634,-460,83.4))>9.)continue;
            if(!I->GetActorScale3D().Equals(V(.009,.102,.137),.0007))continue;
            Holder=I->GetStaticMeshComponent();break;
        }
        if(!Holder)return;
        TArray<UStaticMeshComponent*> Printing;
        for(TActorIterator<AStaticMeshActor> I(S.GetWorld());I;++I)
        {
            if(!I->ActorHasTag("DualArticlePart"))continue;
            V Offset=Holder->GetComponentTransform().InverseTransformPositionNoScale(I->GetActorLocation());
            // Keep the clip, the frame, the clear insert and the contact
            // plane of the thumb. Hide only the eight old printed marks.
            if(Offset.X<.924||Offset.X>1.49||FMath::Abs(Offset.Y)>3||FMath::Abs(Offset.Z)>5.3)continue;
            Printing.Add(I->GetStaticMeshComponent());
        }
        if(Printing.Num()!=8)
        {
            UE_LOG(LogTemp,Warning,TEXT("NightShift | Badge printing changed (%d). Preserving original."),Printing.Num());
            return;
        }
        TArray<V> Vert,Norm;TArray<FVector2D> UV;TArray<int32> Tri;
        auto Pin=[&](double U,double W)
        {
            Vert.Emplace(0.,U,W);
            Norm.Add(V::ForwardVector);
            UV.Emplace(.5-U/9.32,.5-W/12.83);
        };
        Pin(0.,0.);
        for(int i=0;i<4;++i)
        {
            for(int j=0;j<=6;++j)
            {
                const double A=(i+j/6.)*UE_HALF_PI;
                const double Right=(i==0||i==3)?4.426:-4.426;
                const double High=(i<2)?6.181:-6.181;
                Pin(Right+.225*FMath::Cos(A),High+.225*FMath::Sin(A));
            }
        }
        for(int i=1;i<Vert.Num();i++)Tri.Append({0,i==Vert.Num()-1?1:i+1,i});
        auto* Panel=NewObject<UProceduralMeshComponent>(&S);
        Panel->SetRelativeLocation({.978/Holder->GetComponentScale().X,0.,0.});
        Panel->SetAbsolute(false,false,true);
        Panel->SetCastShadow(false);
        Panel->SetMaterial(0,Face);
        Panel->CreateMeshSection(0,Vert,Tri,Norm,UV,TArray<FColor>(),TArray<FProcMeshTangent>(),false);
        S.Track(Panel,"Issued08",Holder);
        if(!Panel->IsRegistered())return;
        for(auto* M:Printing)
        {
            M->SetRenderInMainPass(false);
            M->SetRenderInDepthPass(false);
            M->SetCastShadow(false);
        }
        UE_LOG(LogTemp,Display,TEXT("NightShift | Pass 08 in register: %.3f cm on %s"),
            V::Dist(Holder->GetComponentLocation(),Panel->GetComponentLocation()),*Holder->GetOwner()->GetName());
    }
    void WelcomePortrait(AShiftScenery& S)
    {
        auto* Guide=Tagged(S.GetWorld(),"OfficeLeadSurface");
        if(!IsValid(Guide))return;
        TInlineComponentArray<USkeletalMeshComponent*> Rigs(Guide);
        for(auto* Skin:Rigs)
        {
            if(!Skin->GetSkeletalMeshAsset()||Skin->GetSkeletalMeshAsset()->GetFName()!="SK_RinSurface")continue;
            for(int i=0;i<Skin->GetNumMaterials();++i)
            {
                UMaterialInterface* Original=Skin->GetMaterial(i);
                if(!Original)continue;
                FString Id=Original->GetName();
                if(!Id.StartsWith(TEXT("MI_Lead_")))continue;
                UMaterialInstanceDynamic* Paint=nullptr;
                auto Swatch=[&](FLinearColor Shade,FLinearColor Warm,FLinearColor Tint)
                {
                    Paint=Skin->CreateDynamicMaterialInstance(i,Original);
                    if(!Paint)return;
                    Paint->SetVectorParameterValue("CoolShade",Shade);
                    Paint->SetVectorParameterValue("WarmKey",Warm);
                    Paint->SetVectorParameterValue("PortraitColor",Tint);
                };
                if(Id.EndsWith(TEXT("Knit")))
                {
                    Swatch({.67f,.709f,.772f},{1.043f,1.055f,1.031f},{.82f,.955f,.91f});
                    if(Paint)Paint->SetScalarParameterValue("Knitting",.096f);
                }
                if(Id.EndsWith(TEXT("Cotton")))
                {
                    Swatch({.625f,.646f,.695f},{1.051f,1.055f,1.001f},{.971f,.971f,.93f});
                    if(Paint)Paint->SetScalarParameterValue("Cotton",.123f);
                }
                if(Id.EndsWith(TEXT("Tresses")))Swatch({.562f,.642f,.766f},{1.097f,1.068f,1.021f},{.837f,.893f,.818f});
                if(Id.EndsWith(TEXT("Skin")))Swatch({.68f,.611f,.694f},{1.111f,1.02f,1.032f},{.855f,.808f,.852f});
            }
        }
    }
}
void AShiftScenery::InstallSleeve()
{
    NumberTheSeat(*this);
    WelcomePortrait(*this);
    // The stock sequence continues to own the badge, camera cuts, captions
    // and the guide's movement. Only retire the old three primitive meshes.
    for(TActorIterator<AStaticMeshActor> I(GetWorld());I;++I)
    {
        V At=I->GetActorLocation();
        if(At.Equals({649,-257,56.2},.6)||At.Equals({633,-290.1,68},.6)||At.Equals({628.9,-292.4,70.2},.6))
            PaperHand.Add(I->GetStaticMeshComponent());
    }
    for(TActorIterator<ACameraActor> I(GetWorld());I;++I)
        if(I->GetActorLocation().Equals({613,-293,118},3.))MeetingLens=I->GetCameraComponent();

    auto* Mesh=LoadObject<USkeletalMesh>(nullptr,TEXT("/Game/OfficePrototype/Arms/SK_OfficeArms.SK_OfficeArms"));
    auto* Take=LoadObject<UAnimSequence>(nullptr,TEXT("/Game/NightShift/Player/AN_Accept08.AN_Accept08"));
    if(!Mesh||!Take||PaperHand.Num()!=3){UE_LOG(LogTemp,Warning,TEXT("NightShift | Retaining scripted hand, parts=%d"),PaperHand.Num());return;}
    Sleeve=NewObject<USkeletalMeshComponent>(this);
    Sleeve->SetSkeletalMeshAsset(Mesh);
    if(auto* Paper=LoadObject<UMaterialInterface>(nullptr,TEXT("/Game/NightShift/Press/M_Palm.M_Palm")))
        for(int i=0;i<Sleeve->GetNumMaterials();++i)Sleeve->SetMaterial(i,Paper);
    Sleeve->SetAnimationMode(EAnimationMode::AnimationSingleNode);
    Sleeve->SetRelativeLocationAndRotation({613,-293,118},FRotator(0,-90,0));
    Sleeve->bEnableUpdateRateOptimizations=false;
    Sleeve->SetCastShadow(false);
    Sleeve->SetHiddenInGame(true);
    Sleeve->VisibilityBasedAnimTickOption=EVisibilityBasedAnimTickOption::AlwaysTickPoseAndRefreshBones;
    Sleeve->bUseAttachParentBound=false;
    Track(Sleeve,"ReceivingSleeve",nullptr);
    Performers.Add("ReceivingSleeve",Sleeve);
    Clips.Add("Accept08",Take);
    Perform("ReceivingSleeve","Accept08",0.f,1,false);
    Sleeve->SetComponentTickEnabled(false);
    for(auto C:PaperHand)
    {
        // The sequence owns bVisible as well. Prevent its next key from
        // rendering the old sleeve over the new hand. No asset is modified.
        C->SetRenderInMainPass(false);
        C->SetRenderInDepthPass(false);
        C->SetCastShadow(false);
        C->SetVisibility(false,false);
    }
    UE_LOG(LogTemp,Display,TEXT("NightShift | Sequence and hand bound: %.3fs. Lens=%d"),Take->GetPlayLength(),IsValid(MeetingLens));
}

void AShiftScenery::AcceptPass()
{
    if(!Sleeve||!Dir->Sequence)return;
    const float Frame=Dir->Current==EShift::Interview?Dir->Sequence->GetCurrentTime().AsSeconds()*30.f:822.f;
    const bool Active=Frame>30&&Frame<114;
    if(Active)
    {
        HasLean=true;
        Sleeve->SetComponentTickEnabled(true);
        Sleeve->SetHiddenInGame(false);
        Perform("ReceivingSleeve","Accept08",Frame/30.f,1,false);
        // This director runs after Sequencer, when skeletal evaluation for this
        // frame normally already finished. Evaluate the same frame as the card.
        Sleeve->TickAnimation(0.f,false);
        Sleeve->RefreshBoneTransforms();
    }
    else if(HasLean)
    {
        HasLean=false;
        Sleeve->SetHiddenInGame(true);
        Sleeve->SetComponentTickEnabled(false);
    }
    if(MeetingLens && Frame>29)
    {
        MeetingLens->ClearAdditiveOffset();
        if(Active)
        {
            const float A=Blend(Frame,32,64)*(1-Blend(Frame,66,99));
            const float Lean=Dir->Settings->Gentle?.50f:1.f;
            const float B=A*Lean;
            MeetingLens->AddAdditiveOffset(FTransform(Rot(.8*B,1.65*B,0),V(27*B,5*B,2*B)),0.f);
        }
    }
}
