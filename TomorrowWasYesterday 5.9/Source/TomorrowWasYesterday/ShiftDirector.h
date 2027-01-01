#pragma once
#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Subsystems/WorldSubsystem.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "Blueprint/UserWidget.h"
#include "ShiftState.h"
#include "ShiftDirector.generated.h"

class ULevelSequencePlayer;
class UCameraComponent;
class ACameraActor;
class UAudioComponent;
class AShiftScenery;
class UShiftOverlay;
class USoundWave;
class FShiftDraw;

UCLASS()
class UShiftWorld : public UWorldSubsystem
{
    GENERATED_BODY()
public:
    virtual void OnWorldBeginPlay(UWorld& World) override;
};

// A one-use handoff across the office reload. Per game instance so simultaneous
// PIE sessions never borrow one another's selected chapter or playtest progress.
UCLASS()
class UShiftChapterTravel : public UGameInstanceSubsystem
{
    GENERATED_BODY()
public:
    int32 NextChapter=0;
    UPROPERTY(Transient) TObjectPtr<UShiftSave> Retry;
};
enum class EPage : uint8 { Play, Main, Options, Chapters, Pause, Journal, Confirm, Inspect, Sort, Recovery };
enum class ESoundBus : uint8 { FX, Dialogue, Music, Ambient };

struct FShiftTarget
{
    FVector Spot;
    FString Word;
    float Reach=145;
    int32 Id=0;
    bool Bot=false;
    FShiftTarget(FVector V,FString Name,float R=145,int32 Kind=0,bool Remote=false):Spot(V),Word(MoveTemp(Name)),Reach(R),Id(Kind),Bot(Remote){}
};

struct FShiftLine
{
    FString Name, Body;
    float Seconds=0;
    FName Key;
};

UCLASS()
class AShiftDirector : public AActor
{
    GENERATED_BODY()
public:
    AShiftDirector();
    virtual void BeginPlay() override;
    virtual void Tick(float DeltaSeconds) override;
    virtual void EndPlay(const EEndPlayReason::Type Reason) override;
    UPROPERTY(BlueprintReadOnly,Category="Office") EShift Current=EShift::Envelope;
    UPROPERTY(BlueprintReadOnly,Category="Office") int32 Sanity=100;
    UFUNCTION(BlueprintCallable,Category="Office") void SetInnerPerception(bool Active);
    UFUNCTION(BlueprintCallable,Category="Office") void RestoreCheckpoint();
    UFUNCTION(BlueprintCallable,Category="Office") void OpenFileLog();
    UFUNCTION(BlueprintPure,Category="Office") bool HasRecord(FName Name) const;
    UPROPERTY(Transient) FShiftRun R;
    UPROPERTY(Transient) TObjectPtr<UShiftSave> Save;
    UPROPERTY(Transient) TObjectPtr<UShiftOptions> Settings;
    UPROPERTY(Transient) TObjectPtr<APlayerController> PC;
    UPROPERTY(Transient) TObjectPtr<UShiftOverlay> Overlay;
    UPROPERTY(Transient) TObjectPtr<AShiftScenery> Set;
    UPROPERTY(Transient) TObjectPtr<ACameraActor> Cam;
    UPROPERTY(Transient) TObjectPtr<AActor> Walker;
    UPROPERTY(Transient) TObjectPtr<AActor> Bot;
    UPROPERTY(Transient) TObjectPtr<AActor> Seat;
    UPROPERTY(Transient) TObjectPtr<AActor> Deploy;
    UPROPERTY(Transient) TObjectPtr<AActor> Office;
    UPROPERTY(Transient) TObjectPtr<AActor> Story;
    UPROPERTY(Transient) TObjectPtr<AActor> Guide;
    UPROPERTY(Transient) TObjectPtr<AActor> Router;
    UPROPERTY(Transient) TObjectPtr<AActor> Press;
    UPROPERTY(Transient) TObjectPtr<AActor> Desk;
    UPROPERTY(Transient) TObjectPtr<AActor> Lead;
    UPROPERTY(Transient) TObjectPtr<AActor> Eyes;
    UPROPERTY(Transient) TObjectPtr<AActor> DirectorDoor;
    UPROPERTY(Transient) TObjectPtr<AActor> ArchiveDrawer;
    UPROPERTY(Transient) TObjectPtr<ULevelSequencePlayer> Sequence;
    UPROPERTY(Transient) TArray<TObjectPtr<AActor>> Doors;
    UPROPERTY(Transient) TArray<TObjectPtr<AActor>> Lamps;
    UPROPERTY(Transient) TArray<TObjectPtr<AActor>> Drawers;
    UPROPERTY(Transient) TArray<TObjectPtr<AActor>> Articles;
    UPROPERTY(Transient) TArray<TObjectPtr<AActor>> Ceiling;
    UPROPERTY(Transient) TMap<FName,TObjectPtr<UAudioComponent>> Loops;
    UPROPERTY(Transient) TMap<FName,TObjectPtr<USoundWave>> Waves;
    UPROPERTY(Transient) TArray<TObjectPtr<UAudioComponent>> OneShots;
    UPROPERTY(Transient) TObjectPtr<AActor> SavedCamera;
    UPROPERTY(Transient) TObjectPtr<UInputComponent> KeyLayer;
    TMap<FName,ESoundBus> Buses;
    EPage Page=EPage::Main, Parent=EPage::Main, QuestionBack=EPage::Main;
    int32 Action=0, Cursor=0, Hover=-1, Selected=0, JournalPage=0, BookTab=0, OptionTab=0, FrameDelay=0;
    int32 LastStamp=0, LastEye=-1, Danger=-1, PrevStage=-1, InSight=-1, NPC=-1, TargetId=-1, PendingChapter=0;
    bool ChapterPreview=false;
    bool Init=false, ResumeAfter=false, WaitingBadge=false, ExitPending=false, InputLocked=false, PlayBehind=false, ComingBack=false;
    bool OpenEye=false, WatchSoon=false, Exposed=false, FreezeNPC=false, Capturing=false, IntroReady=false, MenuPress=false;
    bool Busy=false, UiBlocks=false, MouseHeld=false, PadVisible=false, LastInside=false, IsTest=false, CaptureSettings=false;
    float UIClock=0, Clock=0, Veil=0, LastSaved=-100, FocusHold=0, Alarm=0, Alert=0, Caught=0, Breath=0, ScreenTime=0, Contact=0;
    float HitFX=0, CueDelay=0, PointerAge=0, Travel=0, HitTime=0, LastPress=-1, DragAmount=0, Seen=0, ChapterTime=0, StoryStart=0;
    float LeaveDelay=0, TimeMark=0, Autumn=0, Sway=0, SessionTime=0, Flash=0, MemoryTime=0, Opaque=0, Ease=0, QueuedSave=0;
    double RestoreTick=0;
    float AskedUntil=0, LastGesture=-1.f;
    bool AskedForHelp()const{return Guided()||UIClock<AskedUntil;}
    FVector2D Pointer=FVector2D::ZeroVector, PointerDown=FVector2D::ZeroVector, Panel=FVector2D(1600,900);
    FVector LastPosition=FVector::ZeroVector, LastBot=FVector::ZeroVector;
    FRotator PrevLook=FRotator::ZeroRotator;
    float GuideSpan=0.f,FromGuideSpan=0.f,GuideBlend=1.f;
    int32 GuideGate=0;
    FString Toast, PopupTitle, PopupText, PopupTag, Question, Notice, HintLine, Note;
    FString SaveKey, SettingKey;
    TArray<FShiftLine> Lines;
    TArray<FShiftTarget> Targets;
    TSet<FKey> Held;
    TArray<int32> Picks;
    TArray<float> Motion;
    TArray<FString> Options;
    bool FromCasebook=false;
    FName InspectKey;
    TArray<FVector> Patrol;
    UPROPERTY(Transient) FString ObserverState;
    int32 GetStage() const;
    bool Split() const;
    bool Memory() const;
    bool Cinematic() const;
    bool InRange(const FShiftTarget& T) const;
    FVector EyeOffset() const;
    FVector Here() const;
    FVector BotPos() const;
    int32 ActiveTarget() const;
    int32 Chapter(EShift Step) const;
    bool HasFile() const;
    bool GameActive() const;
    bool Guided() const;
    bool UsesCursor() const;
    bool IsBlocked() const;
    bool Near(const FVector& Point,float Range) const;
    FName Id() const;
    FString Task() const;
    FString Tips() const;
    FString Title() const;
    FString SceneName() const;
    FString ChapterName(int32 ChapterId) const;
    FString ClueText(FName Key) const;
    FString GetOption(int32 Row) const;
    FString GetSetting(int32 Row) const;
    void Start();
    void FindOffice();
    void ReadFiles();
    void Store(bool Capture=true);
    void RequestSave(float Delay=.1f);
    void Restore(const FShiftRun& From);
    void FinishIntro(bool Fast);
    void LoadPose();
    void CapturePose();
    void NewGame();
    void LeaveForMenu();
    void ChooseChapter(int32 Index);
    void Open(EPage Next);
    void Confirm(int32 Choice,const FString& Text);
    void Accept(int32 Choice);
    void Dispatch(int32 Button);
    void MoveCursor(int32 Inc);
    void Back();
    void ChangeSetting(int32 Row,int32 Inc);
    void ApplySettings(bool Graphics);
    void ConfigureKeys();
    void Pressed(FKey K);
    void Released(FKey K);
    void PointerClick(FVector2D At,bool Down);
    void PointerMove(FVector2D At);
    void HideLegacy(bool Full);
    void UpdateView(float Dt);
    void PocketView(float Dt);
    bool CheckingIn() const;
    FString ClockTask() const;
    float AttendanceWindow() const;
    bool Protected() const;
    void SetTimecard(int Which);
    void DeskRoll();
    void TimeCheck(float Dt);
    float LastBeat=0,Charge=0;
    int32 NextSpool() const;
    void TuneReceiver(float Dt);

    void ListenMark();
    float Still=0,Interference=0,Playback=0;
    int32 Listening=-1,LastTuned=-1,PlaybackSlot=-1,Tried=-1;
    FVector LastTx=FVector::ZeroVector;
    bool PalmView=false;
    float CarryElapsed=0;
    int32 CarryPhase=0;
    FVector HoldStart=FVector::ZeroVector;
    void SetCam(FVector Position,FRotator Rotation,float Field=58.f);
    void ReturnView();
    void SetLighting(int32 Hour,bool PreviewOnly=false);
    void StopWalking();
    void StandUp();
    bool PrimaryChair();
    void SetDual(bool Remote);
    void Shift(EShift To,bool SaveIt=true);
    void Claim(FName Key,int Cost=0);
    void Say(FString Who,FString Body,float Sec=3.8f,FName Audio=NAME_None,bool Record=true);
    void Explain(FString What,float Sec=3);
    void Inspect(FName Key,FString Tag,FString Header,FString Body);
    void Dismiss();
    void Advance(float Dt);
    void ProvideTargets();
    void TakeHerHand();
    void UpgradeRecords();
    void ResetFocus();
    void Attention(float Dt);
    void TouchObject(int32 ActionId);
    void TouchTime(float Dt);
    void RecoveryTargets();
    void RescueAction(int32 ActionId);
    int32 MainTarget()const;
    bool IsSignalAction()const;
    bool WatchVisible()const;
    bool UnsafeHand()const;
    void Hush();
    FVector FocusWorld=FVector::ZeroVector;
    FVector Attraction=FVector::ZeroVector;
    FVector RestView=FVector::ZeroVector;
    FRotator RestHeading=FRotator::ZeroRotator;
    int32 FocusId=-1,BeatIndex=-1,PromptId=-1,SeenPage=-1;
    float PhaseAge=0.f,StillHere=0.f,Beacon=0.f,Rustle=0.f,Directed=0.f,FocusChange=0.f;
    bool FocusValid=false,FocusNear=false,Survey=false,Guiding=false,PointerDown3D=false;
    FVector2D ClickOrigin=FVector2D::ZeroVector;
    int32 ClickSubject=-1;
    bool MatchClick(FVector2D Location,int Which)const;
    void PointPress(bool Down);
    void CallSound(FName Sample,FVector Position,float Strength=1,float Pitch=1);
    
    void AnswerBeat(float Dt);

    void FindWitnesses();
    void TakeNegative(int32 Which);
    FString WitnessGoal()const;
    void Interact(int32 Which);
    void HandOver();
    void DeskKey(bool Stamp);
    void WorkDone(bool Correct);
    void Watch(float Dt);
    void CaughtMoving();
    void RecoverBot(int32 Holder);
    void RescueTick(float Dt);
    void ReturnBot();
    void BotTick(float Dt);
    void PlaceBot(bool Floor);
    void BeginEcho(EShift Next);
    void CaptureArticles();
    void RestoreArticles();
    bool Studying()const{return !R.Study.Id.IsNone();}
    void StudyBegin(FName Event);
    void StudyDone();
    void StudySetup();
    void StudyHandle(int32 N);
    void StudyInput(FKey K);
    void StudyTime(float Dt);
    void StudyHint(FString Txt,float Time=3.2f);
    void StudyPaint(FShiftDraw& Draw);
    void StudyScene(bool Build);
    void OpenChapter(int32 Number,bool Restart=false);
    void CloseEdition();
    bool StoryReady()const;
    bool BookPointer(FVector2D XY,bool Down,bool Move=false);
    bool CrossPage=false;
    FVector2D Nib=FVector2D::ZeroVector,StrokeStart=FVector2D::ZeroVector;
    int32 DragNode=-1;
    float MarkProgress=0;
    bool StrokeBack=false;
    int32 MarkDirection=1;
    float ActionClock=0,StudyCooldown=0;
    int32 StudyAction=-1;
    FString StudyTip;
    TArray<int32> Arrangement;
    void EndEcho();
    void SetupPuzzle();
    void Puzzle(int32 Choice);
    void PuzzleTick(float Dt);
    void PuzzleAction(FKey K);
    void ShowPuzzle();
    void DrawPuzzle(FShiftDraw& D);
    void PocketPuzzle(int32 Choice);
    void EndBeat(float Dt);
    void Resolve(FName Key);
    void PrepFlags();
    void Finish();
    void Sound(FName Cue,float Gain=1.f,ESoundBus Bus=ESoundBus::FX,float Pitch=1.f);
    void Bed(FName Slot,FName Cue,float Gain,ESoundBus Bus);
    void UpdateAudio(float Delta);
    void Paint(FShiftDraw& Draw);
    void ObserveCuts(bool Enable);
    void HoldScenery();
    void DissolveScenery(FShiftDraw& Draw,bool Title);
    UPROPERTY(Transient) TObjectPtr<class UTextureRenderTarget2D> LastShot;
    TSharedPtr<struct FShiftHoldFrame,ESPMode::ThreadSafe> DissolveFrame;
    void PrintDebug(const TCHAR* Cause);
    void WalkTarget(const FVector& Spot,FRotator Heading);
    float GainFor(ESoundBus Bus) const;
    const UShiftTuning* Tuning() const {return GetDefault<UShiftTuning>();}
#if !UE_BUILD_SHIPPING
    void QaTick();
    int32 QaCommand=-1;
#endif
};

UCLASS()
class UShiftOverlay : public UUserWidget
{
    GENERATED_BODY()
public:
    UPROPERTY(Transient) TObjectPtr<AShiftDirector> Owner;
    virtual int32 NativePaint(const FPaintArgs& Args,const FGeometry& Geo,const FSlateRect& Clip,FSlateWindowElementList& Out,int32 Layer,const FWidgetStyle& Style,bool bParentEnabled) const override;
    virtual FReply NativeOnMouseButtonDown(const FGeometry&,const FPointerEvent&) override;
    virtual FReply NativeOnMouseButtonUp(const FGeometry&,const FPointerEvent&) override;
    virtual FReply NativeOnMouseMove(const FGeometry&,const FPointerEvent&) override;
    virtual FReply NativeOnMouseWheel(const FGeometry&,const FPointerEvent&) override;
};
