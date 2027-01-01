#include "ShiftStudy.h"
#include "ShiftBook.h"
#include "Kismet/GameplayStatics.h"
#include "Engine/LevelStreamingDynamic.h"
#include "Engine/Level.h"
#include "Engine/World.h"
#include "Components/PrimitiveComponent.h"
#include "GameFramework/PlayerController.h"
#include "Engine/RectLight.h"
#include "Components/LocalLightComponent.h"
#include "EngineUtils.h"

using namespace OfficeSet;

namespace Notebook
{
FName SceneId(int Chapter)
{
    static const TCHAR* Chapters[]={TEXT("Office"),TEXT("Attention"),TEXT("HighShelf"),TEXT("LivingPlan"),
        TEXT("InOtherWords"),TEXT("LastWeight"),TEXT("TakeWing")};
    return Chapters[FMath::Clamp(Chapter,0,6)];
}
static FString SetPath(int I)
{
    return FString::Printf(TEXT("/Game/NightShift/Chapters/LV_%02d_%s"),I,*SceneId(I).ToString());
}
}


// Share a reversible fill-light override between the two desk captures.
// In chapter six the desk is visible during the return from the last page.
// From this particular desk the opaque back of the divider and two office
// walls occlude the west towers and the other bank of monitor lights. Keep
// contact shadows on the key over the desk and its monitor. The three
// overlapping east windows contribute blue fill without projecting three
// silhouettes of the same tissue box across the partition.
// No streaming visibility, lamp control flags or preset assets are changed.
void AShiftScenery::DeskSpill(bool DuringCapture)
{
    if(!DuringCapture)
    {
        for(auto& L:DeskOffscreen)if(auto* Light=L.Get())Light->SetVisibility(true);
        for(auto& L:DeskFill)if(auto* Light=L.Get())Light->SetCastShadows(true);
        DeskOffscreen.Reset();DeskFill.Reset();
        Times.Remove("DeskWarmAt");
        return;
    }
    if(!DeskOffscreen.IsEmpty()||!DeskFill.IsEmpty())return;
    // During the robot pass there are two views of the same eight monitors
    // and six spill rectangles. Keep their light and colour in both views,
    // but let the morning sun cast the shadows. Restrict the change to the
    // dim fill fixtures of the two known levels. FoldSet/EndPlay restore
    // exactly the components which were casting at the time of entry.
    if(ChapterSet==1)
    {
        ULevel* Morning=nullptr;
        for(auto* Stream:GetWorld()->GetStreamingLevels())
        {
            if(IsValid(Stream)&&Stream->IsLevelVisible()&&Stream->GetWorldAssetPackageName().EndsWith(TEXT("L_OfficeLight_02_LateMorning")))
            {
                Morning=Stream->GetLoadedLevel();
                break;
            }
        }
        if(!Morning)return;
        for(TActorIterator<ARectLight> It(GetWorld());It;++It)
        {
            if(It->IsHidden())continue;
            auto* L=Cast<ULocalLightComponent>(It->GetLightComponent());
            if(!L||!L->CastShadows||!L->IsVisible()||L->Intensity<=0.f||L->Intensity>65.f)continue;
            const float Z=L->GetComponentLocation().Z;
            const bool Screen=It->GetLevel()==GetLevel()&&FMath::IsNearlyEqual(L->AttenuationRadius,176.f,1.f)&&FMath::IsNearlyEqual(Z,107.f,1.f);
            const bool Overhead=It->GetLevel()==Morning&&FMath::IsNearlyEqual(L->AttenuationRadius,415.f,1.f)&&FMath::IsNearlyEqual(Z,313.f,1.f);
            if(!Screen&&!Overhead)continue;
            DeskFill.Add(L);L->SetCastShadows(false);
        }
        return;
    }
    ULevel* Night=nullptr;
    for(auto* Stream:GetWorld()->GetStreamingLevels())
    {
        if(IsValid(Stream)&&Stream->IsLevelVisible()&&Stream->GetWorldAssetPackageName().EndsWith(TEXT("L_OfficeLight_08_Night")))
        {
            Night=Stream->GetLoadedLevel();
            break;
        }
    }
    if(!Night)return;
    for(TActorIterator<ARectLight> It(GetWorld());It;++It)
    {
        if(It->IsHidden()||(It->GetLevel()!=Night&&It->GetLevel()!=GetLevel()))continue;
        ULocalLightComponent* L=Cast<ULocalLightComponent>(It->GetLightComponent());
        if(!L||!L->IsVisible()||!L->CastShadows||L->Intensity<=0.f)continue;
        const FVector P=L->GetComponentLocation();
        const float Range=L->AttenuationRadius;
        const bool Exterior=Range>5000.f;
        const bool InBank=It->GetLevel()==Night;
        const bool Out=InBank?(Exterior&&P.X<0.):(Range<200.f?P.X<440.:P.Y<0.||P.X<0.);
        if(Out)
        {
            DeskOffscreen.Add(L);L->SetVisibility(false);
        }
        else if(InBank?(Exterior||(P.Z>295.&&(P.Y<400.||P.X<330.)))
                       :(Range<200.f&&(P.Y<200.||P.X<580.)))
        {
            DeskFill.Add(L);L->SetCastShadows(false);
        }
    }
}
void AShiftScenery::LeaveChapter()
{
    if(DeskEye){DeskEye->bCaptureEveryFrame=false;DeskEye=nullptr;}
    if(Flow)Flow->SetTextureParameterValue("Desk",nullptr);
    Flow=nullptr;DeskLayer=nullptr;
    FoldSet();
    if(PageStream)
    {
        PageStream->SetShouldBeVisible(false);
        PageStream->SetShouldBeLoaded(false);
        PageStream->SetIsRequestingUnloadAndRemoval(true);
        PageStream=nullptr;
    }
    LoadingChapter=false;
    ChapterSet=-1;
}

bool AShiftDirector::StoryReady()const
{
    return Set&&Set->EchoRoot&&Set->ChapterSet==R.Chapter&&!Set->LoadingChapter;
}
void AShiftDirector::OpenChapter(int32 Number,bool Restart)
{
    if(Number<1||Number>6||!Set||!PC||!Save)return;
    if(!Studying())CapturePose();
    if(Studying()&&!Restart&&R.Chapter==Number)return;
    int Old=R.Chapter;
    int Failures=R.Sketch.Lost;
    float Spent=R.Sketch.Hours;
    if(R.ChapterTimes.Num()!=6)R.ChapterTimes.SetNumZeroed(6);
    if(Old!=Number&&R.ChapterTimes.IsValidIndex(Old-1))
        UE_LOG(LogTemp,Display,TEXT("Notebook | finished %d in %.2f seconds"),Old,R.ChapterTimes[Old-1]);
    if(Restart&&Number==1)
    {
        R.Flags.Remove("TinyBook");R.Memo=false;
        R.Clues.Remove("HalfBird");R.Clues.Remove("BlueThread");R.Clues.Remove("Sketch");
        R.Diary.Reset();
    }
    Selected=-1;DragNode=-1;MarkProgress=0;CrossPage=false;
    Current=R.Step=EShift(int(EShift::Attention)+Number-1);
    R.Chapter=Number;R.Time=R.Phase=R.ActionT=0;R.SceneAction=-1;R.Part=R.Score=R.Bits=0;
    R.Holder=-1;R.RobotState=0;R.Holding=R.Chair=R.Dual=false;R.Inside=false;
    R.Study={};R.Study.Id=Notebook::SceneId(Number);
    R.Sketch={};if(Restart){R.Sketch.Lost=Failures;R.Sketch.Hours=Spent;}
    Alert=ActionClock=StudyCooldown=0;StudyTip.Reset();StudyAction=-1;
    Alarm=Veil=0;Notice.Reset();Lines.Reset();Toast.Reset();Targets.Reset();Held.Reset();
    Hush();ResetFocus();StopWalking();
    WaitingBadge=OpenEye=WatchSoon=Exposed=false;Danger=-1;
    PC->ResetIgnoreMoveInput();PC->ResetIgnoreLookInput();PC->SetIgnoreMoveInput(true);PC->SetIgnoreLookInput(true);
    if(Number==1)SetLighting(2);
    if(Number==6)SetLighting(8);
    if(Number>1)Sound("Paper",.5f);
    Open(EPage::Play);
    Notebook::Book(*this).Setup();
    if(Number>1)R.Sketch.Join=.95f;
    StudyScene(true);
    Store(false);
    UE_LOG(LogTemp,Display,TEXT("Notebook | %d begin %s"),Number,*R.Study.Id.ToString());
}

void AShiftDirector::StudyScene(bool Build)
{
    if(!Studying()||!Set)return;
    int I=R.Chapter;
    if(I<1||I>6||R.Study.Id!=Notebook::SceneId(I))return;
    if(Build||Set->ChapterSet!=I)
    {
        Set->LeaveChapter();
        if(I==6)Set->PrimeFlight();
        Set->ChapterSet=I;
        Notebook::Book(*this).Stow();
        if(I>=2)
        {
            bool Okay=false;
            const auto Path=Notebook::SetPath(I);
            Set->PageStream=ULevelStreamingDynamic::LoadLevelInstance(this,Path,Set->Studio,FRotator::ZeroRotator,Okay);
            Set->LoadingChapter=true;
            Set->RequestedAt=UIClock;
            if(!Okay||!Set->PageStream)
                UE_LOG(LogTemp,Error,TEXT("Notebook | stream could not be opened: %s"),*Path);
        }
    }
    if(Set->LoadingChapter)
    {
        if(!Set->PageStream||!Set->PageStream->IsLevelVisible())
        {
            if(UIClock-Set->RequestedAt>12.)
            {
                // Guard an incomplete cook. Keep the normal retryable pause menu.
                if(StudyTip.IsEmpty())UE_LOG(LogTemp,Error,TEXT("Notebook | timed out loading %s"),*Notebook::SetPath(I));
                StudyTip=TEXT("场景未载入，请从暂停菜单重试");
            }
            return;
        }
        Set->LoadingChapter=false;
    }
    if(!Set->EchoRoot)
    {
        ULevel* Attach=I==1?GetLevel():Set->PageStream->GetLoadedLevel();
        if(!Attach)return;
        V Anchor=I==1?V::ZeroVector:Set->Studio;
        Set->EchoRoot=MountActor(GetWorld(),R.Study.Id,Anchor,Attach);
        if(!IsValid(Set->EchoRoot))return;
        Set->SceneKey=900+I;
        UE_LOG(LogTemp,Display,TEXT("Notebook | loaded %s in %s"),*R.Study.Id.ToString(),*Attach->GetPathName());
        Build=true;
    }
    Set->ChangeRoot(Set->EchoRoot);
    Notebook::Book(*this).Stage(Build);
    Set->ChangeRoot(Set);
}
void AShiftDirector::CloseEdition()
{
    if(!Memory()||R.Chapter!=6)return;
    R.Study={};R.Sketch={};Set->LeaveChapter();
    Alarm=0;Alert=0;Veil=0;
    Held.Reset();Lines.Reset();Hover=-1;MenuPress=false;
    PC->ResetIgnoreMoveInput();PC->ResetIgnoreLookInput();
    WriteFlag(Deploy,"HasBooted",false);
    Shift(EShift::Flight);
    Open(EPage::Play);
}
void AShiftDirector::StudyTime(float Dt)
{
    if(!StoryReady())return;
    ActionClock=FMath::Max(0.f,ActionClock-Dt);CueDelay=FMath::Max(0.f,CueDelay-Dt);
    Notebook::Book(*this).Time(Dt);
}
void AShiftDirector::StudyInput(FKey Button)
{
    if(StoryReady())Notebook::Book(*this).Key(Button);
}
void AShiftDirector::StudyHandle(int32 Code)
{
    if(StoryReady())Notebook::Book(*this).Act(Code);
}
void AShiftDirector::StudyPaint(FShiftDraw& Draw)
{
    Notebook::Book(*this).Draw(Draw);
}
bool AShiftDirector::BookPointer(FVector2D XY,bool Down,bool Move)
{
    return StoryReady()&&Notebook::Book(*this).Pointer(XY,Down,Move);
}
// Discontinued activities can no longer capture input, launch a board or
// claim a narrative reward. Keep the old project callback ABI.
void AShiftDirector::StudyHint(FString Text,float Time){StudyTip=MoveTemp(Text);CueDelay=Time;}
void AShiftDirector::StudyBegin(FName){}
void AShiftDirector::StudyDone(){}
void AShiftDirector::StudySetup(){}
void AShiftScenery::BuildAct(){Dir->StudyScene(true);}
void AShiftScenery::StageAct(float Dt){Dir->StudyScene(false);}
