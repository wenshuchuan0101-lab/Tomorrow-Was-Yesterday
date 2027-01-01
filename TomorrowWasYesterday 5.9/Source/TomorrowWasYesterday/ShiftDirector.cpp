#include "ShiftDirector.h"
#include "ShiftForms.h"
#include "ShiftGlance.h"
#include "ShiftOffice.h"
#include "ShiftCounter.h"
#include "ShiftScenery.h"
#include "Components/PostProcessComponent.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "Camera/CameraActor.h"
#include "Camera/CameraComponent.h"
#include "Engine/LocalPlayer.h"
#include "Camera/PlayerCameraManager.h"
#include "Engine/SceneCapture2D.h"
#include "Components/SceneCaptureComponent2D.h"
#include "Components/InputComponent.h"
#include "Components/AudioComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Components/SkeletalMeshComponent.h"
#include "Animation/AnimationAsset.h"
#include "Kismet/GameplayStatics.h"
#include "GameFramework/PlayerController.h"
#include "GameFramework/PawnMovementComponent.h"
#include "GameFramework/GameUserSettings.h"
#include "Engine/LocalPlayer.h"
#include "Engine/GameViewportClient.h"
#include "Engine/LevelStreaming.h"
#include "Engine/Engine.h"
#include "Blueprint/WidgetBlueprintLibrary.h"
#include "LevelSequenceActor.h"
#include "Engine/GameInstance.h"
#include "LevelSequencePlayer.h"
#include "Misc/CommandLine.h"
#include "Misc/FileHelper.h"
#include "Misc/Paths.h"
#include "Misc/App.h"
using namespace OfficeBP;

void UShiftWorld::OnWorldBeginPlay(UWorld& World)
{
    Super::OnWorldBeginPlay(World);
    if(!World.IsGameWorld() || World.GetNetMode()==NM_DedicatedServer ||
       !World.GetMapName().EndsWith(TEXT("LV_OfficeDualPlay")) ||
       FParse::Param(FCommandLine::Get(),TEXT("OfficePrototype")))return;
    for(TActorIterator<AShiftDirector> It(&World);It;++It)return;
    auto* D=World.SpawnActor<AShiftDirector>();
    if(D)D->Tags.AddUnique(TEXT("NightShiftStory"));
}

AShiftDirector::AShiftDirector()
{
    PrimaryActorTick.bCanEverTick=true;
    PrimaryActorTick.bStartWithTickEnabled=true;
    PrimaryActorTick.bTickEvenWhenPaused=true;
    PrimaryActorTick.TickGroup=TG_PostUpdateWork;
    bReplicates=false;
}
void AShiftDirector::BeginPlay()
{
    Super::BeginPlay();
    IsTest=FParse::Param(FCommandLine::Get(),TEXT("StoryQA"));
    // QA has its own rotating checkpoints and never consumes a player's unlocks.
    SaveKey=IsTest?TEXT("QA_TWY_Story"):TEXT("TWY_SixPages");
    SettingKey=IsTest?TEXT("QA_TWY_Settings"):TEXT("TWY_Settings");
    if(IsTest)
    {
        FString ID;
        if(FParse::Value(FCommandLine::Get(),TEXT("TestSlot="),ID)) {SaveKey+=ID; SettingKey+=ID;}
    }
}
void AShiftDirector::FindOffice()
{
    UWorld* W=GetWorld();
    Walker=Tagged(W,"DualWalker");Bot=Tagged(W,"DualRobot");Seat=Tagged(W,"DualHeroChair");
    Deploy=Tagged(W,"DualDeployment");Story=Tagged(W,"DualStory");Office=Tagged(W,"OfficeRealms");
    Router=Tagged(W,"DualPropClicks");Guide=Tagged(W,"OfficeRobotGuide");
    Desk=Tagged(W,"DualDeskCapture");Press=Tagged(W,"DualPress");Lead=Tagged(W,"OfficeLeadSurface");
    Eyes=Tagged(W,"GlassWatchSurface");
    if(auto* Actor=Cast<ALevelSequenceActor>(Tagged(W,"DualMeetingIntro"))) Sequence=Actor->GetSequencePlayer();
    for(TActorIterator<AActor> It(W);It;++It)
    {
        if(It->ActorHasTag("OfficeDoorUse"))
        {
            Doors.Add(*It);
            if(Flat(It->GetActorLocation(),FVector(-140,182,0))<16)DirectorDoor=*It;
        }
        if(It->ActorHasTag("OfficeLightUse"))Lamps.Add(*It);
        if(It->ActorHasTag("DualDeskArticle"))Articles.Add(*It);
        if(It->ActorHasTag("OfficeWorkCeiling")||It->ActorHasTag("OfficeDayCeiling")||
           It->ActorHasTag("OfficeMeetingCeiling")||It->ActorHasTag("OfficeRestroomCeiling")||
           It->ActorHasTag("OfficePrintCeiling")||It->ActorHasTag("OfficeDirectorCeiling"))Ceiling.Add(*It);
        if(It->GetClass()->GetFName()=="BP_ClickDrawer_C")
        {
            Drawers.Add(*It);
            if(FVector::Dist(It->GetActorLocation(),FVector(619.7,529.5,47.54))<4)ArchiveDrawer=*It;
        }
    }
    auto Sort=[](auto& A,auto& B){return A.GetActorLocation().X<B.GetActorLocation().X;};
    Doors.Sort(Sort); Lamps.Sort(Sort);
}
void AShiftDirector::Start()
{
    PC=UGameplayStatics::GetPlayerController(this,0);
    if(!PC || !PC->GetPawn())return;
    FindOffice();
    if(!Walker||!Deploy||!Bot||!Story||!Office||!Seat||!Sequence||!Desk||!Router)
    {
        if(++FrameDelay==10)UE_LOG(LogTemp,Error,TEXT("NightShift | Incomplete office bindings"));
        Doors.Reset();Lamps.Reset();Drawers.Reset();return;
    }
    Init=true;
    ReadFiles();
    SavedCamera=PC->GetViewTarget();
    FActorSpawnParameters Params;Params.SpawnCollisionHandlingOverride=ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
    Cam=GetWorld()->SpawnActor<ACameraActor>(FVector(744,390,160),FRotator::ZeroRotator,Params);
    Cam->GetCameraComponent()->bConstrainAspectRatio=false;
    Cam->Tags.Add("NightShiftLens");
    Set=GetWorld()->SpawnActor<AShiftScenery>(Params);
    Set->Install(this);
    ConfigureKeys();
    Overlay=CreateWidget<UShiftOverlay>(PC,UShiftOverlay::StaticClass());
    check(Overlay);
    Overlay->Owner=this;
    Overlay->AddToViewport(18000);
    ApplySettings(!Settings->FirstRun);
    if(Guide){Guide->SetActorTickEnabled(false);}
    Open(EPage::Main);
    ObserveCuts(true);
    PrintDebug(TEXT("Ready"));
    auto* TravelState=GetGameInstance()->GetSubsystem<UShiftChapterTravel>();
    if(TravelState->Retry)
    {
        Save=TravelState->Retry;
        TravelState->Retry=nullptr;
        ChapterPreview=true;
        RestoreCheckpoint();
    }
    else if(TravelState->NextChapter)
    {
        const int32 Next=TravelState->NextChapter;
        TravelState->NextChapter=0;
        ChooseChapter(Next);
    }
    else if(GetWorld()->URL.HasOption(TEXT("BackToCheckpoint")))RestoreCheckpoint();
    else if(FParse::Param(FCommandLine::Get(),TEXT("LateCoin")))
    {
        // Optional second-chapter shortcut. Consume once per game instance.
        // Escape to the regular menu stays there, and preview saves stay local.
        static TWeakObjectPtr<UGameInstance> PreviewInstance;
        if(PreviewInstance.Get()!=GetGameInstance())
        {
            PreviewInstance=GetGameInstance();
            ChooseChapter(2);
        }
    }
}
void AShiftDirector::EndPlay(const EEndPlayReason::Type Reason)
{
    ObserveCuts(false);
    if(PC&&KeyLayer)PC->PopInputComponent(KeyLayer);
    if(Overlay){Overlay->Owner=nullptr;Overlay->RemoveFromParent();}
    for(auto& C:Loops) if(IsValid(C.Value))C.Value->Stop();
    for(auto C:OneShots) if(IsValid(C))C->Stop();
    Super::EndPlay(Reason);
}
void AShiftDirector::ReadFiles()
{
    for(auto Suffix : {TEXT("_A"),TEXT("_B")})
    {
        if(!UGameplayStatics::DoesSaveGameExist(SaveKey+Suffix,0))continue;
        auto* Data=Cast<UShiftSave>(UGameplayStatics::LoadGameFromSlot(SaveKey+Suffix,0));
        if(Data&&Data->Current.Version>=1 && Data->Current.Version<=FShiftRun::CurrentVersion && Data->Current.Chapter>=1&&Data->Current.Chapter<=7&&
            Data->Current.Step<=EShift::Credits&&(!Save || Data->Revision>Save->Revision))Save=Data;
    }
    if(!Save)Save=NewObject<UShiftSave>(this);
    if(Save->Revision>0)UpgradeRecords();
    if(UGameplayStatics::DoesSaveGameExist(SettingKey,0))Settings=Cast<UShiftOptions>(UGameplayStatics::LoadGameFromSlot(SettingKey,0));
    if(!Settings)
    {
        Settings=NewObject<UShiftOptions>(this);
        if(auto* G=GEngine->GetGameUserSettings())
        {
            Settings->Quality=FMath::Clamp(G->GetOverallScalabilityLevel(),0,3);
            if(G->GetOverallScalabilityLevel()<0)Settings->Quality=2;
            Settings->Display=G->GetFullscreenMode()==EWindowMode::Windowed?0:G->GetFullscreenMode()==EWindowMode::WindowedFullscreen?1:2;
        }
    }
}
bool AShiftDirector::HasFile()const {return Save && Save->Revision>0;}
bool AShiftDirector::HasRecord(FName Name)const {return R.Know(Name);}
void AShiftDirector::RequestSave(float Delay){QueuedSave=QueuedSave>0?FMath::Min(Delay,QueuedSave):Delay;}
void AShiftDirector::CapturePose()
{
    if(!IsValid(Walker)||!IsValid(Bot)||!IsValid(PC)||R.Step<EShift::Drawer||Memory())return;
    int32 S=GetStage();
    if(!Memory()&&!Cinematic()&&R.SceneAction<0)
    {
        R.Chair=(S==6 || S==8 || S==5 || S==9);
        R.Dual=(S==5);
        R.Where=Here();R.Looking=PC->GetControlRotation();
        if(!R.Chair) {R.Stand=R.Where;R.StandRot=R.Looking;}
        else
        {
            auto P=GetStruct(Deploy,"HeroEntryPosition",R.Stand);
            if(!P.IsNearlyZero())R.Stand=P;
            R.StandRot=GetStruct(Deploy,"HeroEntryRotation",R.StandRot);
        }
        R.HasPose=true;
    }
    R.Holding=Flag(Deploy,"RobotCarried")||Number(Deploy,"RobotHandPhase")==1;
    R.Robot=BotPos();R.RobotRot=Bot->GetActorRotation();
    R.Booted=Flag(Deploy,"HasBooted")||R.Booted;
    R.Memo=Flag(Story,"MemoRead")||R.Memo;
    R.Stamps=Number(Story,"StampsTotal");R.Serial=Number(Story,"DocumentSerial");
    R.Paper=Number(Story,"DocumentPhase",5);R.PaperQuit=Flag(Story,"IsResignation");
    R.Drawers.Reset();
    for(auto D:Drawers)if(Flag(D,"DrawerOpen"))R.Drawers.Add(D->GetActorLocation());
    R.DoorMask=0;R.LampMask=0;
    for(int j=0;j<Doors.Num();++j)if(auto* Leaf=ReadObject<AActor>(Doors[j],"Subject");Leaf&&FMath::Abs(FMath::FindDeltaAngleDegrees(Leaf->GetRootComponent()->GetRelativeRotation().Yaw,Number(Doors[j],"ClosedYaw")))>35)R.DoorMask |= 1<<j;
    CaptureArticles();
}
void AShiftDirector::Store(bool Capture)
{
    if(!Save||ComingBack)return;
    if(Capture)CapturePose();
    Save->Current=R;Save->Revision++;
    if(!Save->Bookmarks.Contains(R.Chapter))Save->Bookmarks.Add(R.Chapter,R);
    for(auto C:R.Clues) Save->Seen.AddUnique(C);
    if(R.Finished) Save->Won=true;
    const FString Slot=SaveKey+((Save->Revision%2)?TEXT("_A"):TEXT("_B"));
    if(!ChapterPreview && !UGameplayStatics::SaveGameToSlot(Save,Slot,0))
    {
        Explain(TEXT("存档写入失败，请检查保存目录和剩余空间"),7);
        UE_LOG(LogTemp,Error,TEXT("NightShift | Save failed %s"),*Slot);
        return;
    }
    LastSaved=UIClock;QueuedSave=0;PrintDebug(TEXT("Checkpoint"));
}
namespace OfficeSet {void Prelude(AShiftDirector& G,float Dt);void JacketView(AShiftDirector& G,float Dt);}
void AShiftDirector::NewGame()
{
    R=FShiftRun(); R.ChapterTimes.Init(0.f,6); Current=R.Step; LastStamp=0; Lines.Reset();
    Open(EPage::Play);
    Shift(EShift::Envelope);
    PrintDebug(TEXT("New"));
}
void AShiftDirector::ChooseChapter(int32 Index)
{
    if(Index<1||Index>6||ComingBack||ExitPending)return;
    if(Page!=EPage::Main)
    {
        // Rebuild the original office and its Blueprint timers before jumping.
        GetGameInstance()->GetSubsystem<UShiftChapterTravel>()->NextChapter=Index;
        LeaveForMenu();
        return;
    }
    // The preview owns a fresh in-memory save. Use the normal office handoff
    // and chapter setup, without fabricating completed chapters or clues.
    ChapterPreview=true;
    Save=NewObject<UShiftSave>(GetGameInstance());
    FShiftRun Entry;
    Entry.Step=EShift::Pocket;
    Entry.Chapter=Index;
    Entry.Passed=true;
    Entry.Booted=true;
    Entry.Clock=Index==6?8:2;
    Entry.Paper=1;
    Entry.Robot=FVector(733,518,3.68);
    Entry.RobotRot=FRotator(0,-90,0);
    Restore(Entry);
    PendingChapter=Index;
}
void AShiftDirector::RestoreCheckpoint()
{
    if(!HasFile())return;
    Restore(Save->Current);
}
void AShiftDirector::Restore(const FShiftRun& From)
{
    FShiftRun Copy=From;
    R=Copy;R.Version=FShiftRun::CurrentVersion;Current=R.Step;Sanity=R.Focus;
    if(CheckingIn()&&R.Punching>0)R.Punching=.01f;
    ComingBack=true;
    Still=Playback=Interference=0;Listening=LastTuned=PlaybackSlot=Tried=-1;
    WaitingBadge=false; FocusHold=0;Seen=0;Caught=0;PendingChapter=0; LastEye=-1;
    Toast.Reset();Notice.Reset(); Note.Reset(); Picks.Reset(); Lines.Reset(); Motion.Reset(); Held.Reset();
    QueuedSave=0; Alert=0; Alarm=0; Capturing=false;InSight=-1;Busy=false;
    // Resume from a fresh instance at pause-menu restart. A full reload resets
    // Blueprint timers, paper animations and chair transitions deterministically.
    Open(EPage::Play);Opaque=1;
    UGameplayStatics::SetGamePaused(this,false);
    if(Current==EShift::Envelope)
    {
        ComingBack=false;Open(EPage::Play);Opaque=0;return;
    }
    if(Current==EShift::Interview)
    {
        if(R.Passed)
        {
            FMovieSceneSequencePlaybackParams P(FFrameTime(109),EUpdatePositionMethod::Jump);
            Sequence->SetPlaybackPosition(P);
        }
        ComingBack=false;Opaque=0;Open(EPage::Play);
        if(!Sequence->IsPlaying())Sequence->Play();
        return;
    }
    FinishIntro(true);
    RestoreTick=UIClock+.25;
}
void AShiftDirector::FinishIntro(bool Fast)
{
    IntroReady=true;WaitingBadge=false;
    if(Fast&&Sequence)
    {
        Sequence->GoToEndAndStop();
        if(auto* Subtitle=Tagged(GetWorld(),"OfficeIntroCaptions"))Call(Subtitle,"FinishDialogue");
    }
    PC->ResetIgnoreMoveInput();PC->ResetIgnoreLookInput();
    if(PC->GetPawn()!=Walker)PC->Possess(Cast<APawn>(Walker));
    PC->SetViewTarget(Walker);
    if(Guide)Guide->SetActorTickEnabled(false);
}
void AShiftDirector::LoadPose()
{
    if(!Flag(Office,"Ready") && UIClock-RestoreTick<7.f)return;
    Put(Deploy,"DeploymentStage",7);WriteFlag(Deploy,"HasBooted",R.Booted);WriteFlag(Deploy,"HasSatOnce",R.Step>=EShift::Trial);
    WriteFlag(Deploy,"RobotPickedOnce",R.Booted || R.Holding);
    WriteFlag(Deploy,"RobotEndingNow",false);WriteFlag(Deploy,"RobotNeedsFloor",false);
    WriteFlag(Deploy,"RobotCarried",false);Put(Deploy,"RobotHandPhase",0);
    SetStruct(Deploy,"HeroEntryPosition",R.Stand);
    SetStruct(Deploy,"HeroEntryRotation",R.StandRot);
    WalkTarget(R.HasPose?(R.Chair?R.Stand:R.Where):FVector(744,390,92),R.Chair?R.StandRot:R.Looking);
    Bot->DetachFromActor(FDetachmentTransformRules::KeepWorldTransform);
    Bot->SetActorLocationAndRotation(R.Robot,R.RobotRot,false,nullptr,ETeleportType::TeleportPhysics);
    Put(Bot,"DriveHeading",R.RobotRot.Yaw);WriteFlag(Bot,"DriveEnabled",false);
    WriteFlag(Story,"SplitOpen",R.Booted);WriteFlag(Story,"MemoRead",R.Memo);
    WriteFlag(Story,"Finished",false);Put(Story,"ReadAt",GetWorld()->GetTimeSeconds()+36000.);
    Put(Story,"StampsTotal",R.Stamps);LastStamp=R.Stamps;
    Put(Story,"DocumentSerial",R.Serial);Put(Story,"DocumentPhase",R.Paper==0||R.Paper==4?1:R.Paper);
    WriteFlag(Story,"IsResignation",R.PaperQuit);
    Put(Story,"SlideAlpha",R.Paper==5?0.:1.);
    if(R.Holding)
    {
        // Recreate the existing hand socket through the authored reach, never
        // spawn a duplicate robot when loading a mid-pickup checkpoint.
        WriteFlag(Deploy,"RobotPickedOnce",false);
        Put(Deploy,"RobotHandStart",GetWorld()->GetTimeSeconds());
        SetStruct(Deploy,"PickupSpot",R.Robot);Put(Deploy,"RobotHandPhase",1);
        WriteFlag(Deploy,"RobotCarryBusy",true);WriteFlag(Deploy,"RobotNeedsFloor",true);
        Bot->SetActorEnableCollision(false);
        if(auto* Arms=ReadObject<AActor>(Deploy,"DeploymentArms"))
        {
            Arms->DetachFromActor(FDetachmentTransformRules::KeepWorldTransform);
            Arms->SetActorHiddenInGame(false);
            if(auto* Rig=Arms->FindComponentByClass<USkeletalMeshComponent>())
            {
                Rig->SetVisibility(true,true);Rig->SetHiddenInGame(false,true);
                if(auto* Anim=ReadObject<UAnimationAsset>(Deploy,"ReachClip"))Rig->PlayAnimation(Anim,false);
            }
        }
        Call(Deploy,"ReachRobotHand");
    }
    if(R.Chair)
    {
        Call(Deploy,"GoToSeat");
        if(R.Dual && R.Booted){Put(Deploy,"DeploymentStage",6); Call(Deploy,"TakeControl");}
    }
    for(auto D:Drawers)
    {
        if(!R.Drawers.ContainsByPredicate([D](FVector X){return FVector::Dist(X,D->GetActorLocation())<1;}))continue;
        if(auto* Slide=ReadObject<USceneComponent>(D,"Slide"))
        {
            auto Pos=Slide->GetRelativeLocation(); Pos.X=31;
            Slide->SetRelativeLocation(Pos);WriteFlag(D,"DrawerOpen",true);
        }
    }
    for(int i=0;i<Doors.Num();++i)
    {
        AActor* Door=Doors[i];
        if(auto* Leaf=ReadObject<AActor>(Door,"Subject"))Leaf->GetRootComponent()->SetRelativeRotation(FRotator(0,Number(Door,(R.DoorMask&(1<<i))?"OpenYaw":"ClosedYaw"),0));
    }
    SetLighting(R.Clock);
    RestoreArticles();
    SetInnerPerception(R.Inside);
    ComingBack=false; Veil=1.f;Opaque=0; FrameDelay=0;
    if(ChapterPreview&&PendingChapter)
    {
        const int32 Next=PendingChapter;
        PendingChapter=0;
        PrepFlags();
        OpenChapter(Next);
        PC->SetViewTarget(Cam);
        PrintDebug(TEXT("Chapter preview"));
        return;
    }
    if(Memory()){PC->SetIgnoreMoveInput(true);PC->SetIgnoreLookInput(true);Set->BuildAct();PC->SetViewTarget(Cam);}
    if(Cinematic()||R.SceneAction>=0){PC->SetIgnoreMoveInput(true);PC->SetIgnoreLookInput(true);}
    if(Current==EShift::Flight || Current==EShift::Credits)
    {
        Set->PrepareEnding();

    }
    if(R.Holder>=0&&R.RobotState==2)RecoverBot(R.Holder);
    PrepFlags(); Open(EPage::Play);
    PrintDebug(TEXT("Resumed"));
}
void AShiftDirector::LeaveForMenu()
{
    if(ExitPending)return;
    ExitPending=true;
    UGameplayStatics::SetGamePaused(this,false);
    if(ResumeAfter&&ChapterPreview)
        GetGameInstance()->GetSubsystem<UShiftChapterTravel>()->Retry=Save;
    UGameplayStatics::OpenLevel(this,FName(TEXT("/Game/OfficePrototype/LV_OfficeDualPlay")),true,
       ResumeAfter&&!ChapterPreview?TEXT("BackToCheckpoint"):TEXT(""));
}
void AShiftDirector::WalkTarget(const FVector& Spot,FRotator Heading)
{
    if(!Walker)return;
    StopWalking();
    Walker->SetActorEnableCollision(true);
    Walker->SetActorLocation(Spot,false,nullptr,ETeleportType::TeleportPhysics);
    PC->SetControlRotation(Heading);
    if(PC->GetPawn()!=Walker)PC->Possess(Cast<APawn>(Walker));
    PC->SetViewTarget(Walker);
    PC->ResetIgnoreMoveInput();PC->ResetIgnoreLookInput();
}
void AShiftDirector::StopWalking()
{
    for(auto Obj:{Walker.Get(),Bot.Get()})
        if(APawn* P=Cast<APawn>(Obj))if(auto* M=P->GetMovementComponent())M->StopMovementImmediately();
}
int32 AShiftDirector::GetStage()const {return (int32)Number(Deploy,"DeploymentStage");}
bool AShiftDirector::Split()const {return GetStage()==5&&Flag(Story,"SplitOpen");}
bool AShiftDirector::Memory()const {return Studying();}
bool AShiftDirector::Cinematic()const{return Current==EShift::Interview||Current==EShift::Recognition||Current>=EShift::Flight||(Current==EShift::Answer&&(R.Has("Disengaging")||R.Reply));}
bool AShiftDirector::GameActive()const{return Init&&!ExitPending && Page==EPage::Play && !ComingBack;}
bool AShiftDirector::Guided()const{return Settings&&Settings->DetailedHelp;}
FName AShiftDirector::Id()const {return StaticEnum<EShift>()->GetNameByValue((int64)Current);}
FString AShiftDirector::SceneName()const {return StaticEnum<EShift>()->GetNameStringByValue((int64)Current);}
FVector AShiftDirector::Here()const{return Walker?Walker->GetActorLocation():FVector::ZeroVector;}
FVector AShiftDirector::BotPos()const{return Bot?Bot->GetActorLocation():FVector::ZeroVector;}
FVector AShiftDirector::EyeOffset()const{return Flag(Office,"PlayerInside")?GetStruct(Office,"ViewShift",FVector(0,0,-12288)):FVector::ZeroVector;}
bool AShiftDirector::Near(const FVector& Point,float Range)const{return Flat(Here(),Point)<=Range;}
void AShiftDirector::SetInnerPerception(bool Active)
{
    R.Inside=Active;
    if(Office) Call(Office,Active?"EnterInnerWorld":"ReturnToSurface");
}
void AShiftDirector::SetLighting(int32 Hour,bool PreviewOnly)
{
    if(Hour<1||Hour>8)return;
    if(!PreviewOnly)R.Clock=Hour;
    // The eight original streaming references remain untouched on disk.
    for(ULevelStreaming* Stream:GetWorld()->GetStreamingLevels())
    {
        if(!IsValid(Stream))continue;
        const FString P=Stream->GetWorldAssetPackageName();
        if(!P.Contains(TEXT("L_OfficeLight_")))continue;
        const bool Show=P.Contains(FString::Printf(TEXT("L_OfficeLight_%02d_"),Hour));
        // The next office preset must already be resident when the sit-down
        // finishes. Keep it entirely invisible up to the original story cue.
        const bool SeatLight=!PreviewOnly&&Hour==1&&P.Contains(TEXT("L_OfficeLight_02_"));
        if(Show||SeatLight)Stream->SetShouldBeLoaded(true);
        Stream->SetShouldBeVisible(Show);
    }
}
void AShiftDirector::StandUp()
{
    if(GetStage()==5){WriteFlag(Deploy,"StandAfterReturn",true);Call(Deploy,"GoToSeat");}
    else if(GetStage()==6) Call(Deploy,"RiseFromSeat");
    else if(GetStage()==11)Call(Deploy,"LeaveOtherChair");
}
void AShiftDirector::SetDual(bool Remote)
{
    if(Remote && GetStage()==6 && R.Holder<0) Call(Deploy,"TakeControl");
    if(!Remote && GetStage()==5)Call(Deploy,"GoToSeat");
}
namespace
{
    // Story direction runs in PostUpdateWork, after the player has cached a
    // view for this frame. At a cut the previous set can already be gone.
    // Publish the incoming lens once, without advancing modifiers a second time.
    void PublishCut(APlayerController* PC,AActor* Incoming)
    {
        if(!PC||!IsValid(PC->PlayerCameraManager)||!IsValid(Incoming)||PC->GetViewTarget()!=Incoming)return;
        FMinimalViewInfo Lens;
        Incoming->CalcCamera(0.f,Lens);
        PC->PlayerCameraManager->FillCameraCache(Lens);
        PC->PlayerCameraManager->SetGameCameraCutThisFrame();
    }
}
void AShiftDirector::SetCam(FVector Position,FRotator Rotation,float Field)
{
    if(!Cam||!PC)return;
    const bool Cut=PC->GetViewTarget()!=Cam||
        FVector::DistSquared(Cam->GetActorLocation(),Position-EyeOffset())>FMath::Square(4200.);
    Cam->SetActorLocationAndRotation(Position-EyeOffset(),Rotation);
    auto* Lens=Cam->GetCameraComponent();
    Lens->SetFieldOfView(Field);
    // The sea of paper and the mechanical theatres have their own exposure. Do not leak it back to
    // office lighting when replaying the story from the title page.
    const bool AtSea=Position.X>55000;
    auto& Finish=Lens->PostProcessSettings;
    Finish.bOverride_AutoExposureMinBrightness=AtSea;
    Finish.bOverride_AutoExposureMaxBrightness=AtSea;
    const bool Wheels=Memory()&&R.Chapter==1&&Position.Z<24;
    Finish.bOverride_AutoExposureBias=AtSea||Wheels;
    if(Wheels)
    {
        // Meter the tiny camera separately from the high desk camera.
        Finish.AutoExposureBias=-.89f;
        Lens->PostProcessBlendWeight=1.f;
    }
    if(AtSea)
    {
        Finish.AutoExposureMinBrightness=Finish.AutoExposureMaxBrightness=.41f;
        Finish.AutoExposureBias=0;
        Lens->PostProcessBlendWeight=1.f;
    }
    if(PC->GetViewTarget()!=Cam)PC->SetViewTarget(Cam);
    if(Cut)PublishCut(PC,Cam);
}
void AShiftDirector::ReturnView()
{
    if(!PC)return;
    AActor* Wanted=Walker;
    if(GetStage()==6)Wanted=ReadObject<AActor>(Deploy,"BootCam");
    if(GetStage()==5)Wanted=ReadObject<AActor>(Bot,"RouteCamera");
    if(!Wanted)Wanted=Walker.Get();
    const bool Returning=PC->GetViewTarget()!=Wanted;
    PC->SetViewTarget(Wanted);
    if(Returning)PublishCut(PC,Wanted);
    PC->ResetIgnoreLookInput();
    if(GetStage()==0||GetStage()==7)PC->ResetIgnoreMoveInput();
}
void AShiftDirector::PrintDebug(const TCHAR* Cause)
{
    UE_LOG(LogTemp,Display,TEXT("NightShift | %s c%d.%s save%d chair=%d remote=%d place=(%.0f,%.0f) robot=(%.0f,%.0f,%.1f) held=%d insight=%d records=%d inner=%d layer=%d"),
       Cause,R.Chapter,*SceneName(),Save?Save->Revision:0,GetStage(),Split(),Here().X,Here().Y,BotPos().X,BotPos().Y,BotPos().Z,R.Holder,R.Focus,R.Clues.Num(),Flag(Office,"PlayerInside"),R.Clock);
}

void AShiftDirector::HideLegacy(bool Full)
{
    // The original stamp mat and desk feed are retained. Only the prototype's
    // end card, dormant robot guide and duplicate dialogue overlay are retired.
    auto Hide=[](UObject* Ref,bool b)
    {
        if(auto* W=Cast<UUserWidget>(Ref))
        {
            if(b)W->SetVisibility(ESlateVisibility::Collapsed);
            else if(W->GetVisibility()==ESlateVisibility::Collapsed)
                W->SetVisibility(ESlateVisibility::HitTestInvisible);
        }
    };
    if(auto* W=ReadObject<UUserWidget>(Story,"DeskWidget"))
    {
        const bool Display=false;
        Hide(W,!Display);
        for(FName Prop: {FName("EndCard"),FName("CompletionText")})
            if(auto* C=ReadObject<UWidget>(W,Prop))C->SetVisibility(ESlateVisibility::Collapsed);
    }
    if(Guide)for(FName Field: {FName("Annotation"),FName("Hint"),FName("Widget")})Hide(ReadObject<UObject>(Guide,Field),true);
}
void AShiftDirector::UpdateView(float Dt)
{
    if(ComingBack || !PC || !PC->PlayerCameraManager)return;
    if(Memory())
    {
        PC->PlayerCameraManager->UnlockFOV();
        if(Desk)if(auto* C=Desk->FindComponentByClass<USceneCaptureComponent2D>())C->bCaptureEveryFrame=false;
        return;
    }
    auto* CM=PC->PlayerCameraManager.Get();
    // Keep the document, ink pad and paper pile in frame through both rounds.
    const bool Verify=OfficeCounter::Reading(*this);
    if(Verify)
    {
        if(!PadVisible)
        {
            const FVector Lens(652.5,400,127);
            const FVector Aim(627.1,393.8,78.03);
            Cam->SetActorLocationAndRotation(Lens,(Aim-Lens).Rotation());
            Cam->GetCameraComponent()->PostProcessBlendWeight=0;
            PC->SetViewTargetWithBlend(Cam,.55f,VTBlend_Cubic,0,true);
        }
        const double Aspect=Panel.X/FMath::Max(1.,Panel.Y);
        Cam->GetCameraComponent()->SetFieldOfView(FMath::RadiansToDegrees(2.*FMath::Atan(.598*FMath::Max(1.49,Aspect)/1.49)));
        PadVisible=true;
    }
    else if(PadVisible)
    {
        PadVisible=false;
        if(GetStage()==6)
            if(AActor* OldCamera=ReadObject<AActor>(Deploy,"BootCam"))
                PC->SetViewTargetWithBlend(OldCamera,.6f,VTBlend_Cubic,0,true);
    }
    PocketView(Dt);
    bool Overview=Memory()||Cinematic()||(GetStage()!=7&&GetStage()!=0)||Current==EShift::Envelope;
    if(!Overview && Page==EPage::Play)
    {
        if(!PrevLook.IsNearlyZero() && Flag(Router,"LookingAround"))
        {
            auto NewView=PC->GetControlRotation();
            auto Delta=(NewView-PrevLook).GetNormalized();
            if(FMath::Abs(Delta.Yaw)<65.f && FMath::Abs(Delta.Pitch)<65.f)
            {
                FRotator Tuned=(PrevLook+Delta*Settings->Sensitivity).GetNormalized();
                Tuned.Pitch=FMath::Clamp(Tuned.Pitch,-82.,82.);
                PC->SetControlRotation(Tuned);
            }
        }
        PrevLook=PC->GetControlRotation();
        const double Rate=Flat(Here(),LastPosition)/FMath::Max(.001f,Dt);
        Travel+=FMath::Min(Rate*Dt,15.)*.047f;
        Sway=FMath::FInterpTo(Sway,Settings->Bob&&Rate>15?1.f:0.f,Dt,7.f);
        // Only a very small change in breathing angle, independent of mouse gain.
        CM->SetFOV(Settings->Field+(Settings->Bob?.24f*FMath::Sin(Travel)*Sway:0.f));
    }
    else {CM->UnlockFOV();PrevLook=FRotator::ZeroRotator;}
    // The constrained sequence, the walker and the desk use different film
    // gates. Match the visible vertical span first, then ease to the player's
    // preferred field (or the authored seat lens) as the camera moves.
    if(Page==EPage::Play&&(Current==EShift::Interview||Current==EShift::Chair))
    {
        const int32 Gate=Current==EShift::Interview?1:GetStage()==10?3:2;
        const auto& View=CM->GetCameraCacheView();
        const auto* LocalPlayer=PC->GetLocalPlayer();
        const EAspectRatioAxisConstraint Axis=View.AspectRatioAxisConstraint.Get(
            LocalPlayer?LocalPlayer->AspectRatioAxisConstraint.GetValue():AspectRatio_MaintainYFOV);
        const bool LockX=Axis==AspectRatio_MaintainXFOV||(Axis==AspectRatio_MajorAxisFOV&&Panel.X>Panel.Y);
        float Film=FMath::Max(View.AspectRatio,.25f);
        if(LockX&&!View.bConstrainAspectRatio)Film=float(Panel.X/FMath::Max(1.,Panel.Y));
        if(Gate!=GuideGate)
        {
            FromGuideSpan=GuideSpan;
            GuideBlend=Gate>GuideGate&&GuideGate>0&&GuideSpan>0.f?0.f:1.f;
            GuideGate=Gate;
        }
        const float Span=FMath::Tan(.5f*FMath::DegreesToRadians(CM->GetFOVAngle()))/Film;
        GuideSpan=FMath::Lerp(FromGuideSpan,Span,FMath::SmoothStep(0.f,1.f,GuideBlend));
        if(GuideBlend<1.f)
        {
            CM->SetFOV(FMath::RadiansToDegrees(2.f*FMath::Atan(GuideSpan*Film)));
            GuideBlend=FMath::Min(1.f,GuideBlend+Dt/(Gate==3?.78f:.47f));
        }
    }
    else GuideGate=0;
    LastPosition=Here();
    if(Desk)
    {
        if(auto* Capture=Desk->FindComponentByClass<USceneCaptureComponent2D>())
        {
            bool Needed=Split() && !Memory()&&Page==EPage::Play&&Current>=EShift::Pilot;
            if(Capture->bCaptureEveryFrame!=Needed)Capture->bCaptureEveryFrame=Needed;
        }
    }
}
void AShiftDirector::Tick(float DeltaSeconds)
{
    Super::Tick(DeltaSeconds);
    if(ExitPending)return;
    if(!Init){Start();return;}
    float Wall=FMath::Clamp(float(FApp::GetDeltaTime()),.0001f,.12f);
    UIClock+=Wall;
    if(ComingBack)
    {
        if(UIClock>=RestoreTick)LoadPose();
        return;
    }
    if(!Overlay||!IsValid(PC))return;
    if(Set)
    {
        if(!Set->InsideReady&&(Page==EPage::Main||Current==EShift::Envelope))Set->PrimeInterior(false);
        if(auto* PrintLayer=Set->FindComponentByClass<UPostProcessComponent>())
        {
            const bool InBuilding=Current>=EShift::Interview&&Current<EShift::Flight;
            bool Active=InBuilding&&Page!=EPage::Recovery&&Page!=EPage::Inspect&&
                (!Memory()||R.Chapter==1);
            PrintLayer->bEnabled=Active;
            if(Active)
            {
                const bool Greeting=Current==EShift::Interview;
                const float Key0=Greeting?1.f:Current<=EShift::Rework?2.f:Current<EShift::Salary?3.f:4.f;
                auto& Prev=Set->Times.FindOrAdd("PrintStage",-1.f);
                if(Prev!=Key0)
                {
                    Prev=Key0;
                    if(auto* Ink=Set->Paints.FindRef("TrimInk").Get())
                        Ink->SetVectorParameterValue("Staging",FLinearColor(Greeting?1.f:0.f,Key0<3?1.f:0.f,Key0>=4?1.f:0.f));
                }
            }
        }
    }
    bool Block=IsBlocked();
    if(Block!=UiBlocks)
    {
        UiBlocks=Block;
        Overlay->SetVisibility(Block?ESlateVisibility::Visible:ESlateVisibility::HitTestInvisible);
        if(Block)
        {
            PC->SetShowMouseCursor(true);
            FInputModeGameAndUI Mode;
            Mode.SetLockMouseToViewportBehavior(EMouseLockMode::DoNotLock);
            Mode.SetHideCursorDuringCapture(false);
            PC->SetInputMode(Mode);
        }
        else
        {
            if(Router)Call(Router,"OpenPointer");
        }
    }
    if(Block && !PC->bShowMouseCursor)PC->SetShowMouseCursor(true);
    if(IsValid(Router) && Current!=EShift::Interview && !ComingBack)
    {
        bool Allow=!Block;
        if(Router->IsActorTickEnabled()!=Allow)Router->SetActorTickEnabled(Allow);
    }
    if(Overlay)Overlay->InvalidateLayoutAndVolatility();
    HideLegacy(Block && !WaitingBadge);
    if(Page==EPage::Play&&Current!=EShift::Envelope&&!WaitingBadge)
    {
        const float Dt=FMath::Clamp(DeltaSeconds,0.f,.125f);
        if(R.ChapterTimes.IsValidIndex(R.Chapter-1)&&Current!=EShift::Credits)R.ChapterTimes[R.Chapter-1]+=Dt;
        Clock+=Dt;R.Played+=Dt;R.Time+=Dt; SessionTime+=Dt;
        Alert=FMath::Max(0.f,Alert-Dt);Veil=FMath::Max(0.f,Veil-Dt*(Settings->Gentle?1.1f:2.f));
        HitFX=FMath::Max(0.f,HitFX-Dt);Flash=FMath::Max(0.f,Flash-Dt);
        ChapterTime=FMath::Max(0.f,ChapterTime-Dt);
        HitTime=FMath::Max(0.f,HitTime-Dt);
        if(!Lines.IsEmpty())
        {
            auto& L=Lines[0];
            if(L.Seconds>0)
            {
                if(!L.Key.IsNone())Sound(L.Key,1,ESoundBus::Dialogue);
                L.Seconds=-L.Seconds;
            }
            L.Seconds+=Dt;
            if(L.Seconds>=0) Lines.RemoveAt(0);
        }
        if(R.Memo||Flag(Story,"MemoRead"))
        {
            // Do not run the old two-minute auto-ending. The folded note is a
            // clue in the middle of this game and remains readable in the log.
            Put(Story,"ReadAt",GetWorld()->GetTimeSeconds()+36000.);
            WriteFlag(Story,"Finished",false);WriteFlag(Deploy,"RobotEndingNow",false);
        }
        Advance(Dt);
        if(!ExitPending&&Page==EPage::Play&&!Memory())Attention(Dt);
        if(ExitPending)return;
        if(Set)Set->Update(Dt);
        UpdateView(Dt);
        if(QueuedSave>0 && (QueuedSave-=Dt)<=0)Store();
        PrevStage=GetStage();
    }
    else
    {
        Alert=FMath::Max(0.f,Alert-Wall);
        OfficeSet::JacketView(*this,Wall);
        if(Page==EPage::Inspect)Margins::View(*this,Wall);
        if(Page==EPage::Play&&Current==EShift::Envelope)
        {
            if(R.ChapterTimes.Num())R.ChapterTimes[0]+=Wall;
            R.Time+=Wall;
            OfficeSet::Prelude(*this,Wall);
            if(R.Part==3&&R.Time>1.22f) Dispatch(0);
        }
    }
    UpdateAudio(Wall);
#if !UE_BUILD_SHIPPING
    if(IsTest)QaTick();
#endif
}
