#include "ShiftLateCoin.h"
#include "ProfilingDebugging/CsvProfiler.h"
#include "Engine/Canvas.h"
#include "Engine/Texture2D.h"
#include "GameFramework/Character.h"

namespace Notebook
{
void Book::Setup()
{
    T.Active=true;T.Ground=0;T.CheckDeck=0;T.Stage=0;
    T.Job.Init(0,9);T.Travel.Init(0.f,9);
    N.Slider.Init(0.f,20);N.Mark.Init(0,20);
    T.Place=T.Check=Ch==1?V(733,518,3.68):V::ZeroVector;
    N.Standby=T.Place;T.Yaw=Ch==1?-90.f:0.f;
    T.Track=Ch==1?T.Place+V(0,0,6.6):T.Place+V(-421,0,247);
    T.Aim=T.Place+V(148,0,144);
    N.Afoot=true;
    F.Seconds=0;
    T.Fade=0;
    if(Ch==1){G.R.Booted=true;N.Balance=N.Mask=1.f;}
    if(Ch==2)Late::FirstLoad(*this);
    if(Ch==4||Ch==6){N.Exit=1;N.ExitTime=0;}
    if(Ch==5){N.Exit=2;N.ExitTime=0;}
    if(Ch>=2)G.Sound("Wing",.39f);
}
void Book::Stow()
{
    // Take input and rendering away from the old dual-play prototype. Do not
    // modify any of its assets, maps, chair data or camera defaults.
    G.StopWalking();
    for(AActor* Actor:{G.Deploy.Get(),G.Story.Get(),G.Router.Get(),G.Bot.Get()})
        if(Actor)Actor->SetActorTickEnabled(false);
    if(G.Walker)G.Walker->SetActorEnableCollision(false);
    if(G.Bot)
    {
        G.Bot->SetActorEnableCollision(false);
        G.Bot->SetActorHiddenInGame(true);
        // A continue restores the shell and both independent wheel actors.
        // They belong to the robot too and may not obstruct its own sweep.
        TArray<AActor*> Attached;
        G.Bot->GetAttachedActors(Attached,true,true);
        for(auto* Part:Attached)if(IsValid(Part))
        {
            Part->SetActorEnableCollision(false);Part->SetActorHiddenInGame(true);
        }
        WriteFlag(G.Bot,"DriveEnabled",false);
    }
    if(auto Hands=ReadObject<AActor>(G.Deploy,"DeploymentArms"))Hands->SetActorHiddenInGame(true);
    WriteFlag(G.Story,"SplitOpen",false);
    WriteFlag(G.Story,"Pending",false);
    WriteFlag(G.Story,"CollisionTriggered",false);
    WriteFlag(G.Deploy,"RobotEndingNow",false);
    Put(G.Deploy,"DeploymentStage",7);
    if(G.Desk)if(auto* C=G.Desk->FindComponentByClass<USceneCaptureComponent2D>())C->bCaptureEveryFrame=false;
    G.HideLegacy(true);
    G.PC->PlayerCameraManager->UnlockFOV();
    G.PC->ResetIgnoreMoveInput();G.PC->ResetIgnoreLookInput();
    G.PC->SetIgnoreMoveInput(true);G.PC->SetIgnoreLookInput(true);
}
void Book::Count(FName Key0,const FString& Message)
{
    if(G.R.Clues.Contains(Key0))return;
    G.R.Clues.AddUnique(Key0);
    if(!Message.IsEmpty())G.R.Diary.AddUnique(Message);
    G.Sound("Wing",.46f);Save();
}
void Book::AdvanceStep(int Number)
{
    T.Stage=Number;N.BeatTime=0;N.Beat=Number;
    N.Idle=0;
    G.DragNode=-1;G.MarkProgress=0;
    G.Sound("Chime",.45f,ESoundBus::FX,.84f+Number*.116f);
    Save();
}
void Book::MarkPoint(V At,int Ground)
{
    T.Check=At;T.CheckDeck=Ground;
}
void Book::Recall(bool Watched)
{
    if(T.Pause>0||OnBook())return;
    T.Tries++;T.Pause=.39f;
    T.Place=T.Check;T.Ground=T.CheckDeck;T.Landing=-1;
    T.Speed=V::ZeroVector;T.Zoom=0;
    N.Afoot=true;N.Coyote=0;N.Bounce=0;N.Dive=0;N.Stuck=false;T.Buffer=0;
    T.Fly=false;T.Jumped=false;T.Latch=0;T.LookAhead=0;T.Pivot=V::ZeroVector;
    T.Track=T.Place+V(-406,0,236);
    T.Aim=T.Place+V(151,0,143);N.Risk=0;N.Warning=0;
    N.Idle=0;N.Breath=0;N.Walk=0;
    N.StopMotion=Watched?1.42f:.24f;
    G.DragNode=-1;G.MarkProgress=0;
    if(Ch==2)Late::Restore(*this);
    G.Sound(Watched?"Warn":"Wing",.51f);G.Held.Reset();
    Save();
}

void Book::Time(float Dt)
{
    N.Hours+=Dt;
    if(N.Join>0)
    {
        N.Join=FMath::Max(0.f,N.Join-Dt);
        if(N.Join>0)return;
    }
    if(OnBook()){Slide(Dt);return;}
    F.Seconds+=Dt;
    N.BeatTime+=Dt;
    T.Fade+=Dt;
    if(T.Fade>6.f)
    {
        T.Fade=0;
        if(T.Pause<=0&&N.Afoot&&!T.Fly)Save();
    }
    if(T.Pause>0){T.Pause=FMath::Max(0.f,T.Pause-Dt);return;}
    if(Ch==1){Surface(Dt);return;}
    N.Hint=FMath::Max(0.f,N.Hint-Dt);
    N.StopMotion=FMath::Max(0.f,N.StopMotion-Dt);
    if(N.Exit)N.ExitTime+=Dt;
    BuildPlan();
    if(!N.Exit&&!(Ch==2&&Late::Halt(N)))Move(Dt);
    else T.Speed=V::ZeroVector;
    switch(Ch)
    {
    case 2: TrailTime(Dt);break;
    case 3: DrawingTime(Dt);break;
    case 4: WordsTime(Dt);break;
    case 5: PalaceTime(Dt);break;
    case 6: EscapeTime(Dt);break;
    default:break;
    }
    if(!G.Memory()||G.R.Chapter!=Ch)return;
    Lens(Dt);
}
void Book::Stage(bool Build)
{
    CSV_SCOPED_TIMING_STAT_EXCLUSIVE(OfficeStaging);
    if(Build)DiaryArt();
    if(Ch==1)LookOffice(Build);
    else
    {
        BuildPlan();
        // Set the first authored lens underneath the opening diary. The
        // camera can be composed without advancing the story, player or clock.
        if(N.Join>0&&F.Seconds<=0&&(Ch==2||Ch==3||Ch==5))Lens(0.f);
        if(Build)
        {
            StartInk(S);
            Joinery B;
            B.Sky(39000.);
            B.Finish(S);
        }
        {
            CSV_SCOPED_TIMING_STAT_EXCLUSIVE(OfficeContactPass);
            if(Ch!=2)Inkwell(Build);
        }
        {
            CSV_SCOPED_TIMING_STAT_EXCLUSIVE(OfficePlatformPass);
            if(Ch!=2)ShapePlatforms(Build);
        }
        switch(Ch)
        {
        case 2:Trail(Build);break;
        case 3:Drawing(Build);break;
        case 4:Words(Build);break;
        case 5:Palace(Build);break;
        case 6:Escape(Build);break;
        default:break;
        }
        {
            CSV_SCOPED_TIMING_STAT_EXCLUSIVE(OfficeCharacterPass);
            Character(Build);
            if(Ch==2)Late::Album(*this,Build);else Compass(Build);
            ApplyGrade();
        }
        SceneCamera();
    }
}

void Book::Key(FKey Button)
{
    if(N.Join>0||!G.StoryReady())return;
    if(OnBook())
    {
        if(Go(Button)||Button==EKeys::Right||Button==EKeys::D)ReadJournal();
        return;
    }
    if(Ch==1)
    {
        if(Button==EKeys::J||Button==EKeys::Enter)Refill();
        if(Button==EKeys::E||Button==EKeys::SpaceBar)ClearRoom();
        if(Button==EKeys::Q)N.Hint=2.7f;
        return;
    }
    if(Locked())return;
    if(Ch==2&&Late::Good(N)&&Late::Halt(N)){Late::MonitorKey(*this,Button);return;}
    if(Button==EKeys::Q)
    {
        N.Hint=3.76f;T.AutoPan=0;G.DragAmount=0;G.MouseHeld=false;
        T.Pivot=V::ZeroVector;G.Sound("Paper",.34f);
        return;
    }
    if(Button==EKeys::R){Recall();return;}
    if(Button==EKeys::SpaceBar){BuildPlan();Leap();return;}
    if(Button==EKeys::E||Button==EKeys::Enter||Button==EKeys::J)
    {
        BuildPlan();
        switch(Ch)
        {
        case 2:TrailKey();break;
        case 3:DrawingKey();break;
        case 4:WordsKey();break;
        case 5:PalaceKey();break;
        case 6:EscapeKey();break;
        }
    }
}
void Book::Act(int32 Code)
{
    if(Code==90||Code==91||Code==92)Key(Code==92?EKeys::SpaceBar:EKeys::E);
    if(Code==93&&Ch==1)Refill();
}
bool Book::Pointer(V2 At,bool Down,bool Moving)
{
    if(OnBook()||N.Join>0)
    {
        if(Moving)
        {
            if(G.MenuPress&&G.MouseHeld&&V2::Distance(At,G.PointerDown)>17.)G.MarkProgress=FMath::Clamp((G.PointerDown.X-At.X)/590.,0.,.95);
            return true;
        }
        if(Down)
        {
            G.PointerDown=At;
            G.MenuPress=G.MouseHeld=At.X>561&&At.X<1493&&At.Y>67&&At.Y<860;
            G.MarkProgress=0;
        }
        else
        {
            bool Start=G.MenuPress&&(G.MarkProgress>.12||V2::DistSquared(At,G.PointerDown)<1137.);
            G.MouseHeld=G.MenuPress=false;G.MarkProgress=0;
            if(Start)ReadJournal();
        }
        return true;
    }
    if(Ch==1)
    {
        if(Moving)return true;
        if(Down)
        {
            // Accept the visible edge at press time. It keeps moving while
            // the button is held, so re-testing on release discards valid taps.
            G.PointerDown=At;G.MenuPress=OverWork(At);
            if(G.MenuPress)Refill();
        }
        else
        {
            if(!G.MenuPress&&V2::Distance(At,G.PointerDown)<21.)ClearRoom();
            G.MenuPress=false;
        }
        return true;
    }
    if(Ch==2&&Late::Good(N)&&Late::Click(*this,At,Down,Moving))return true;
    if(Ch==3&&Scribble(At,Down,Moving))return true;
    return false;
}

void Book::EchoAt(FShiftDraw& D,V P,bool Visible,const TCHAR* Symbol,float A,float Radius)
{
    if(!Visible||Locked()||!G.StoryReady())return;
    auto XY=D.Project((Ch==1?V::ZeroVector:S.Studio)+P);
    if(XY.X<64||XY.X>1536||XY.Y<60||XY.Y>855)return;
    if(Ch==3&&OverWork(XY))return;
    bool Focus=D.Region(FString(Symbol)==TEXT("_")?92:91,XY.X-54,XY.Y-54,108,108);
    D.Cue(Symbol,XY.X,XY.Y,G.Settings->Large?Radius*1.18f:Radius,Focus,A);
}
void Book::Whisper(FShiftDraw& D,const FString& What)const
{
    if(!What.IsEmpty()&&!OnBook()&&!N.Exit)D.Line(What,Ch==3?1126.:800.,785,G.Settings->Large?29:23,.97f,Ch==3?815:1143);
}
void Book::Draw(FShiftDraw& D)
{
    if(G.StoryReady())
    {
        if(Ch>1)BuildPlan();
        if(Ch==1)SplitOffice(D);
        if(Ch==3&&!OnBook())
            MaskedImage(D,N.Exit==5?float(1.-Inter(N.ExitTime,.02,.72)):1.f);
        if(Ch==6&&N.Exit&&(N.Join<=0||N.Exit==1))EscapeUI(D);
        if(!Locked()&&N.Join<=0)
        {
            if(Ch==2)TrailUI(D);
            if(Ch==3)DrawingUI(D);
            if(Ch==4)WordsUI(D);
            if(Ch==5)PalaceUI(D);
            if(Ch==6)EscapeUI(D);
        }
    }
    if(T.Pause>0)
    {
        float Fade=.6f*Blend(T.Pause,.01f,.36f);
        D.Haze(800,450,1480,810,Fade,Ch==6?0x514267:0xffdfab);
    }
    if(!G.StoryReady()||OnBook()||N.Join>0)PaintJournal(D);
}
}
