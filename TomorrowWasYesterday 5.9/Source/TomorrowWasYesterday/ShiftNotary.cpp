#include "ShiftPieces.h"
#include "Engine/SkeletalMesh.h"
#include "Engine/StaticMeshActor.h"
#include "Engine/Texture2D.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "Animation/AnimSequence.h"
#include "Animation/AnimSingleNodeInstance.h"

// Reuse the press already evaluated by BP_DualStory. The timeline belongs
// to the existing Blueprint, including mouse dispatch, ink and single stamp.
namespace OfficeSet
{
namespace
{
const V Dock(626,377.4,78.88);
const V PalmOffset(6.67813,-5.37894,6.03425);
constexpr int SetCount=7;
void Install(AShiftScenery& S,AActor* Press)
{
    S.Times.Add("FormInitialized",1);
    S.Times.Add("CounterIndex",-1.f);
    S.Times.Add("LiftFrame",-2.f);
    auto* Base=LoadObject<UMaterialInterface>(nullptr,TEXT("/Game/NightShift/Press/M_Counterfoil.M_Counterfoil"));
    if(Base)
    {
        for(int I=0;I<SetCount;I++)
        {
            FString N=FString::Printf(TEXT("T_DeskForm%02d"),I);
            auto* T=LoadObject<UTexture2D>(nullptr,*(TEXT("/Game/NightShift/Press/")+N+TEXT(".")+N));
            if(!T)continue;
            auto* Paper=UMaterialInstanceDynamic::Create(Base,&S);
            Paper->SetTextureParameterValue("Page",T);
            S.Paints.Add(K(TEXT("PaperFile"),I),Paper);
        }
    }
    for(FName Key0:{FName("RoutineType"),FName("ResignationType")})
    {
        if(auto* Plane=ReadObject<AStaticMeshActor>(Press,Key0))
        {
            auto* Print=Plane->GetStaticMeshComponent();
            if(Print&&Print->GetMaterial(0))
                S.Paints.Add(Key(Key0,TEXT("Backup")),UMaterialInstanceDynamic::Create(Print->GetMaterial(0),&S));
        }
    }
    auto* Mesh=LoadObject<USkeletalMesh>(nullptr,TEXT("/Game/OfficePrototype/Arms/SK_OfficeArms.SK_OfficeArms"));
    auto* Motion=LoadObject<UAnimSequence>(nullptr,TEXT("/Game/NightShift/Player/AN_Seal.AN_Seal"));
    if(!Mesh||!Motion)return;
    auto* Hand=NewObject<USkeletalMeshComponent>(&S);
    Hand->SetSkeletalMeshAsset(Mesh);
    Hand->SetRelativeLocationAndRotation(Dock,FRotator(0,180,0));
    Hand->SetAnimationMode(EAnimationMode::AnimationSingleNode);
    Hand->bEnableUpdateRateOptimizations=false;
    Hand->SetCastShadow(false);
    Hand->SetHiddenInGame(true);
    Hand->VisibilityBasedAnimTickOption=EVisibilityBasedAnimTickOption::AlwaysTickPoseAndRefreshBones;
    Hand->bUseAttachParentBound=false;
    S.Track(Hand,"CounterHand",nullptr);
    S.Performers.Add("CounterHand",Hand);S.Clips.Add("Seal",Motion);
    S.Perform("CounterHand","Seal",0.f,1,false);
    Hand->SetComponentTickEnabled(false);
}
void SelectPage(AShiftScenery& S,AActor* Press,int Index)
{
    float& Current=S.Times.FindOrAdd("CounterIndex");
    if(FMath::RoundToInt(Current)==Index)return;
    Current=Index;
    for(FName Field:{FName("RoutineType"),FName("ResignationType")})
    {
        if(auto* Plane=ReadObject<AStaticMeshActor>(Press,Field))
        {
            auto* Mat=S.Paints.FindRef(Index<0?Key(Field,TEXT("Backup")):K(TEXT("PaperFile"),Index)).Get();
            if(Mat)Plane->GetStaticMeshComponent()->SetMaterial(0,Mat);
        }
    }
}
}
void Notary(AShiftScenery& S,float Dt)
{
    auto& G=*S.Dir;auto& R=G.R;
    const bool Training=(G.Current==EShift::Trial||G.Current==EShift::Duty||G.Current==EShift::Rework);
    const int Stage=G.GetStage();
    const bool Tray=Training && Stage==6 && !G.Memory();
    const bool Remote=G.Split()&&G.Current==EShift::Lane&&!G.Memory()&&R.Holder<0;
    const bool Attention=G.Current==EShift::Attention&&G.Memory();
    const bool Play=Tray||Remote||Attention;
    if(!Play && S.Times.FindRef("FormLive")<.5f)return;
    if(!S.CounterPress.IsValid())S.CounterPress=Tagged(G.GetWorld(),"DualPress");
    AActor* Press=S.CounterPress.Get();
    if(!Press)return;
    if(!S.Times.Contains("FormInitialized"))Install(S,Press);
    auto* Hand=S.Performers.FindRef("CounterHand").Get();
    int Phase=Number(G.Story,"DocumentPhase");
    const bool Resting=Phase!=4&&Phase!=2;
    if(Attention)SelectPage(S,Press,1+R.Sketch.Jobs%4);
    else if(!Tray)SelectPage(S,Press,-1);
    else if(Resting||S.Times.FindRef("CounterIndex")<-.5)
    {
        int File=G.Current==EShift::Trial?0:G.Current==EShift::Duty?1+FMath::Clamp(R.Work,0,3):5+FMath::Clamp(R.Work,0,1);
        SelectPage(S,Press,File);
    }
    if(!Hand)return;
    S.Times.FindOrAdd("LiftFrame");
    S.Times.FindOrAdd("Docked");
    float& Live=S.Times.FindOrAdd("FormLive");
    auto* Stamp=ReadObject<AActor>(Press,"Stamp");
    if(!Play||!Stamp)
    {
        Live=0;S.Times.Add("LiftFrame",-2);S.Times.Add("Docked",0);
        Hand->SetHiddenInGame(true);Hand->SetComponentTickEnabled(false);
        return;
    }
    if(Live==0)
    {
        Live=1;
        Hand->SetHiddenInGame(false);
    }
    float& Lift=S.Times.FindOrAdd("LiftFrame");
    Lift=FMath::Min(18.f,Lift+30*Dt);
    float T=FMath::Max(0.f,G.GetWorld()->GetTimeSeconds()-float(Number(G.Story,"StampStartedAt")));
    bool Moving=(!Resting&&T<=.64f);
    if(Moving)Lift=18;
    float Sample=Moving?18.f+T*30.f:FMath::Max(0.f,Lift);
    float& Docked=S.Times.FindOrAdd("Docked");
    const bool Still=!Moving&&Lift==18&&FVector::DistSquared(Stamp->GetActorLocation(),Dock)<.0001;
    if(Still&&Docked>0)return;
    Docked=Still?1.f:0.f;
    S.Perform("CounterHand","Seal",Sample/30.f,1,false);
    Hand->SetWorldLocation(Dock);
    Hand->TickAnimation(0.f,false);Hand->RefreshBoneTransforms();
    // Correct interpolation (e.g. between 30 Hz keys at 144 Hz). Anchor
    // at the wrist rather than imposing a second trajectory on the handle.
    if(Sample>=17.94f&&Sample<38.f)
    {
        const V Wrist=Hand->GetSocketLocation("hand_r");
        const V Fix=Stamp->GetActorLocation()+PalmOffset-Wrist;
        if(Fix.SizeSquared()<1024.)Hand->SetWorldLocation(Dock+Fix);
    }
}
}
