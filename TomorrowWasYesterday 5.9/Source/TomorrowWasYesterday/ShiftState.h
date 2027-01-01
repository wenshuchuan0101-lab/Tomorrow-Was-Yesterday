#pragma once
#include "CoreMinimal.h"
#include "GameFramework/SaveGame.h"
#include "ShiftState.generated.h"

// Values only append. Stored in chapter bookmarks and in the rolling checkpoint.
UENUM(BlueprintType)
enum class EShift : uint8
{
    Envelope, Interview, Drawer, Chair, Trial,
    Duty, BlueCopy, Rework,
    Pocket, Pilot, Lane, Archive,
    Dispatch, EchoPaper, Talent, EchoTalent, Borrow, EchoBorrow, Salary, EchoSalary,
    FirstBlink, Mouth, Duct, Bands, BreakRoom,
    Index, Clearance, Door, Recognition,
    Blind, Reverse, Untie, Answer,
    Attention, HighShelf, LivingPlan, InOtherWords, LastWeight, TakeWing,
    Flight, Credits
};

// A self-contained apparatus can be suspended without losing the active office step.
// The rules reconstruct the paper stack or moving scenery from saved player choices.
USTRUCT()
struct FOfficeTrip
{
    GENERATED_BODY()
    // Local coordinates of the miniature courier; never overwrite the office pawn.
    UPROPERTY() FVector Place=FVector::ZeroVector;
    UPROPERTY() FVector Speed=FVector::ZeroVector;
    UPROPERTY() FVector Check=FVector::ZeroVector;
    UPROPERTY() FVector Pivot=FVector::ZeroVector;
    UPROPERTY() FVector Track=FVector::ZeroVector;
    UPROPERTY() FVector Aim=FVector::ZeroVector;
    UPROPERTY() FVector Respite=FVector::ZeroVector;
    UPROPERTY() int32 Ground=-1;
    UPROPERTY() int32 Landing=-1;
    UPROPERTY() int32 CheckDeck=-1;
    UPROPERTY() int32 Carry=0;
    UPROPERTY() int32 Stage=0;
    UPROPERTY() int32 Score=0;
    UPROPERTY() int32 Picked=0;
    UPROPERTY() int32 Tries=0;
    UPROPERTY() float LastFloor=0;
    UPROPERTY() float Yaw=0;
    UPROPERTY() float Rail=0;
    UPROPERTY() float AutoPan=0;
    UPROPERTY() float Gait=0;
    UPROPERTY() float Buffer=0;
    UPROPERTY() float Spring=0;
    UPROPERTY() float Latch=0;
    UPROPERTY() float Braking=0;
    UPROPERTY() float Pause=0;
    UPROPERTY() float LookAhead=0;
    UPROPERTY() float Fade=0;
    UPROPERTY() float Zoom=0;
    UPROPERTY() bool Fly=false;
    UPROPERTY() bool Jumped=false;
    UPROPERTY() bool Active=false;
    UPROPERTY() TArray<int32> Job;
    UPROPERTY() TArray<float> Travel;
};

USTRUCT()
struct FShiftStudy
{
    GENERATED_BODY()
    UPROPERTY() FName Id;
    UPROPERTY() FOfficeTrip Trip;
    UPROPERTY() int32 Scene=0;
    UPROPERTY() int32 Tool=0;
    UPROPERTY() int32 Press=0;
    UPROPERTY() int32 Found=0;
    UPROPERTY() int32 Handling=0;
    UPROPERTY() TArray<int32> Moves;
    UPROPERTY() TArray<int32> State;
    UPROPERTY() bool Cleared=false;
    UPROPERTY() float Seconds=0;
};
// All changing data lives in the save, never on a streamed actor. One instance
// describes a particular chapter. Calendar pages also survive the return trip.
USTRUCT()
struct FSketchbook
{
    GENERATED_BODY()
    UPROPERTY() int32 Leaf=0;
    UPROPERTY() int32 TurnTo=0;
    UPROPERTY() float Turn=0.f;
    UPROPERTY() float Read=0.f;
    UPROPERTY() float Hours=0.f;
    UPROPERTY() float Idle=0.f;
    UPROPERTY() int32 Beat=0;
    UPROPERTY() float BeatTime=0.f;
    UPROPERTY() int32 LastBeat=-1;
    UPROPERTY() float Hint=0.f;
    UPROPERTY() float Join=0.f;
    UPROPERTY() float Walk=0.f;
    UPROPERTY() float Run=0.f;
    UPROPERTY() float Tint=0.f;
    UPROPERTY() bool Afoot=true;
    UPROPERTY() bool Stuck=false;
    UPROPERTY() float Coyote=0.f;
    UPROPERTY() float Bounce=0.f;
    UPROPERTY() float Dive=0.f;
    UPROPERTY() float Relax=0.f;
    UPROPERTY() float Load=0.f;
    UPROPERTY() float Rest=0.f;
    UPROPERTY() FVector Standby=FVector::ZeroVector;
    UPROPERTY() float Balance=1.f;
    UPROPERTY() float Mask=1.f;
    UPROPERTY() float Ink=-1.f;
    UPROPERTY() float Chime=0.f;
    UPROPERTY() float Coast=0.f;
    UPROPERTY() bool Taught=false;
    UPROPERTY() int32 Jobs=0;
    UPROPERTY() int32 Lost=0;
    UPROPERTY() float Still=0.f;
    UPROPERTY() int32 Found=0;
    UPROPERTY() float Range=0.f;
    UPROPERTY() int32 Locks=0;
    UPROPERTY() float Parallax=0.f;
    UPROPERTY() bool Aligned=false;
    UPROPERTY() int32 Pieces=0;
    UPROPERTY() float Incline=0.f;
    UPROPERTY() float TargetAngle=0.f;
    UPROPERTY() int32 Held=0;
    UPROPERTY() int32 Clamps=0;
    UPROPERTY() float Breath=0.f;
    UPROPERTY() int32 Warning=0;
    UPROPERTY() float Risk=0.f;
    UPROPERTY() int32 Threads=0;
    UPROPERTY() int32 Readiness=0;
    UPROPERTY() float StopMotion=0.f;
    UPROPERTY() int32 Exit=0;
    UPROPERTY() float ExitTime=0.f;
    UPROPERTY() bool OnFloor=false;
    UPROPERTY() TArray<float> Slider;
    UPROPERTY() TArray<int32> Mark;
};

USTRUCT()
struct FShiftRun
{
    GENERATED_BODY()
    UPROPERTY() EShift Step=EShift::Envelope;
    static constexpr int32 CurrentVersion=6;
    UPROPERTY() FSketchbook Sketch;
    UPROPERTY() TArray<float> ChapterTimes;
    UPROPERTY() int32 Version=CurrentVersion;
    UPROPERTY() FShiftStudy Study;
    UPROPERTY() int32 SceneAction=-1;
    UPROPERTY() float ActionT=0;
    UPROPERTY() TMap<FName,int32> PropsUsed;
    UPROPERTY() TMap<FName,int32> PropSteps;
    UPROPERTY() TMap<FName,bool> Circuits;
    UPROPERTY() TMap<FName,float> SwitchTilt;
    UPROPERTY() int32 Chapter=1;
    UPROPERTY() int32 Focus=100;
    UPROPERTY() int32 Holder=-1;
    UPROPERTY() int32 RescueFlags=0;
    UPROPERTY() int32 Testimony=0; // bits 0..2: consent, 3..5: optical negative collected
    UPROPERTY() int32 Switchboard=0; // six optically recorded phrases
    UPROPERTY() bool HeardNote=false;
    UPROPERTY() bool Reply=false; // a line is playing, keep its pose and time on resume
    UPROPERTY() int32 PunchStage=0;
    UPROPERTY() int32 Dismissals=0;
    UPROPERTY() float Punching=0;
    UPROPERTY() bool Duplicate=false;
    UPROPERTY() int32 Attempts=0;
    UPROPERTY() int32 Work=0;
    UPROPERTY() int32 Stamps=0;
    UPROPERTY() int32 Serial=0;
    UPROPERTY() int32 Paper=5;
    UPROPERTY() int32 Clock=1;
    UPROPERTY() int32 Part=0;
    UPROPERTY() int32 Score=0;
    UPROPERTY() int32 Bits=0;
    UPROPERTY() int32 Mistakes=0;
    UPROPERTY() int32 LinkMask=7;
    UPROPERTY() int32 DoorMask=0;
    UPROPERTY() int32 LampMask=0;
    UPROPERTY() int32 Tutorial=0;
    UPROPERTY() int32 RobotState=0;
    UPROPERTY() bool Inside=false;
    UPROPERTY() bool Passed=false;
    UPROPERTY() bool Booted=false;
    UPROPERTY() bool Memo=false;
    UPROPERTY() bool PaperQuit=false;
    UPROPERTY() bool Finished=false;
    UPROPERTY() bool HasPose=false;
    UPROPERTY() bool Holding=false;
    UPROPERTY() bool Chair=false;
    UPROPERTY() bool Dual=false;
    UPROPERTY() bool AlarmFree=true;
    UPROPERTY() bool ReadyToLeave=false;
    UPROPERTY() float Exposure=0;
    UPROPERTY() float Played=0;
    UPROPERTY() float Time=0;
    UPROPERTY() float Phase=0;
    UPROPERTY() float ClockEye=0;
    UPROPERTY() float RescueTime=0;
    UPROPERTY() float Recover=0;
    UPROPERTY() FVector Where=FVector(744,390,92);
    UPROPERTY() FRotator Looking=FRotator(-12,145,0);
    UPROPERTY() FVector Robot=FVector(634,518,80.5);
    UPROPERTY() FRotator RobotRot=FRotator(0,148,0);
    UPROPERTY() FVector Stand=FVector(744,390,92);
    UPROPERTY() FRotator StandRot=FRotator(0,145,0);
    UPROPERTY() FVector LastCover=FVector(744,390,92);
    UPROPERTY() FVector ReturnPoint=FVector::ZeroVector;
    UPROPERTY() TArray<int32> Tiles;
    UPROPERTY() TArray<int32> QuotaHistory;
    UPROPERTY() TArray<FName> Clues;
    UPROPERTY() TArray<FName> Flags;
    UPROPERTY() TArray<FString> Diary;
    UPROPERTY() TArray<FVector> Drawers;
    UPROPERTY() TMap<FString,FTransform> Props;
    bool Has(FName Key) const {return Flags.Contains(Key);}
    bool Know(FName Key) const {return Clues.Contains(Key);}
};
UCLASS()
class UShiftSave : public USaveGame
{
    GENERATED_BODY()
public:
    UPROPERTY() int32 Revision=0;
    UPROPERTY() FShiftRun Current;
    UPROPERTY() TMap<int32,FShiftRun> Bookmarks;
    UPROPERTY() TArray<FName> Seen;
    UPROPERTY() bool Won=false;
};
UCLASS()
class UShiftOptions : public USaveGame
{
    GENERATED_BODY()
public:
    UPROPERTY() int32 Quality=2;
    UPROPERTY() int32 Resolution=0;
    UPROPERTY() int32 Display=0;
    UPROPERTY() int32 Framerate=1;
    UPROPERTY() float Field=90;
    UPROPERTY() float Sensitivity=1;
    UPROPERTY() bool Bob=true;
    UPROPERTY() float Master=.78f;
    UPROPERTY() float Speech=1;
    UPROPERTY() float Music=.58f;
    UPROPERTY() float Ambience=.62f;
    UPROPERTY() float Effects=.91f;
    UPROPERTY() bool Subtitles=true;
    UPROPERTY() bool Assist=false;
    UPROPERTY() bool Gentle=false;
    // Older saves had a permanently visible task panel. Spoken objectives and
    // optional written directions can be enabled independently in this revision.
    UPROPERTY() bool DetailedHelp=false;
    UPROPERTY() bool Large=false;
    UPROPERTY() bool FirstRun=true;
};

UCLASS(Config=Game,DefaultConfig)
class UShiftTuning : public UObject
{
    GENERATED_BODY()
public:
    // Each event is charged once. Idling never drains Focus.
    UPROPERTY(Config,EditAnywhere,Category="Awareness") int32 Rejected=8;
    UPROPERTY(Config,EditAnywhere,Category="Awareness") int32 Alarm=4;
    UPROPERTY(Config,EditAnywhere,Category="Awareness") int32 Forgery=14;
    UPROPERTY(Config,EditAnywhere,Category="Awareness") int32 Echo=11;
    UPROPERTY(Config,EditAnywhere,Category="Awareness") int32 Witness=16;
    UPROPERTY(Config,EditAnywhere,Category="Watch") float Closed=10;
    UPROPERTY(Config,EditAnywhere,Category="Watch") float Warning=2.2f;
    UPROPERTY(Config,EditAnywhere,Category="Watch") float Open=6;
    UPROPERTY(Config,EditAnywhere,Category="Watch") float Grace=2.6f;
    UPROPERTY(Config,EditAnywhere,Category="Watch") float Notice=1.8f;
    UPROPERTY(Config,EditAnywhere,Category="Watch") float Evacuate=7.5f;
    UPROPERTY(Config,EditAnywhere,Category="Watch") float Hide=10.5f;
    UPROPERTY(Config,EditAnywhere,Category="Watch") float DualAttendance=15.5f;
    UPROPERTY(Config,EditAnywhere,Category="Organs") float Breathe=1;
    UPROPERTY(Config,EditAnywhere,Category="Organs") float EyeSpeed=1;
    UPROPERTY(Config,EditAnywhere,Category="Organs") float Contraction=1;
};
