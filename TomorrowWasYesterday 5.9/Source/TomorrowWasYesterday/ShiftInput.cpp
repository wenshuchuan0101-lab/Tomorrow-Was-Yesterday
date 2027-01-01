#include "ShiftDirector.h"
#include "ShiftMenuLayout.h"
#include "ShiftGlance.h"
#include "ShiftOffice.h"
#include "ShiftCounter.h"
#include "ShiftForms.h"
#include "ShiftScenery.h"
#include "Components/InputComponent.h"
#include "Engine/Console.h"
#include "Engine/Engine.h"
#include "Engine/GameViewportClient.h"
#include "GameFramework/GameUserSettings.h"
#include "GameFramework/PlayerController.h"
#include "Kismet/GameplayStatics.h"
#include "Kismet/KismetSystemLibrary.h"
#include "LevelSequencePlayer.h"
#include "LevelSequenceActor.h"
#include "Camera/PlayerCameraManager.h"
#include "Blueprint/WidgetBlueprintLibrary.h"
#include "Engine/LocalPlayer.h"
#include "Misc/ConfigCacheIni.h"
using namespace OfficeBP;
namespace OfficeSet {void LeaveStation(AShiftDirector& G);void LeaveJacket(AShiftDirector& G);}
#define Z(Text) FString(TEXT(Text))

void AShiftDirector::ConfigureKeys()
{
    KeyLayer=NewObject<UInputComponent>(PC,TEXT("NightShiftBindings"));
    KeyLayer->Priority=32000;KeyLayer->RegisterComponent();
    for(FKey K:{EKeys::P,EKeys::Escape,EKeys::Tab,EKeys::F1,EKeys::F,EKeys::E,EKeys::J,EKeys::Q,EKeys::X,EKeys::R,
        EKeys::SpaceBar,EKeys::Left,EKeys::Right,EKeys::Up,EKeys::Down,EKeys::Enter,EKeys::BackSpace,
        EKeys::One,EKeys::Two,EKeys::Three,EKeys::Four,EKeys::Five,EKeys::Six,EKeys::Seven,EKeys::Eight,
        EKeys::W,EKeys::A,EKeys::S,EKeys::D,EKeys::LeftMouseButton,EKeys::RightMouseButton,EKeys::M,EKeys::LeftShift})
    {
        for(EInputEvent What:{IE_Pressed,IE_Released})
        {
            FInputKeyBinding B(FInputChord(K),What);
            B.bExecuteWhenPaused=true;
            B.bConsumeInput=K!=EKeys::W && K!=EKeys::A && K!=EKeys::S && K!=EKeys::D &&
                K!=EKeys::LeftMouseButton && K!=EKeys::RightMouseButton && K!=EKeys::One &&
                K!=EKeys::Two&&K!=EKeys::Three&&K!=EKeys::Four&&K!=EKeys::Five&&K!=EKeys::Six&&K!=EKeys::Seven&&K!=EKeys::Eight;
            B.KeyDelegate.GetDelegateWithKeyForManualSet().BindUObject(this,What==IE_Pressed?&AShiftDirector::Pressed:&AShiftDirector::Released);
            KeyLayer->KeyBindings.Add(MoveTemp(B));
        }
    }
    PC->PushInputComponent(KeyLayer);
}
bool AShiftDirector::UsesCursor()const
{
    return Page!=EPage::Play || OfficeCounter::Reading(*this) || WaitingBadge || Current==EShift::Envelope || Memory() || Current>=EShift::Flight;
}
bool AShiftDirector::IsBlocked()const
{
    return R.SceneAction>=0 || UsesCursor()||Cinematic()||ComingBack || R.RobotState==1;
}
void AShiftDirector::Open(EPage Next)
{
    if(ExitPending || !PC)return;
    if(Next==EPage::Play)OfficeSet::LeaveJacket(*this);
    if(Page==EPage::Inspect&&Next!=Page)Margins::Return(*this);
    Page=Next;Cursor=0;Hover=-1;ScreenTime=UIClock;MouseHeld=false;MenuPress=false;
    if(Page==EPage::Chapters&&PendingChapter>0)Cursor=FMath::Clamp(PendingChapter-1,0,5);
    PointerAge=UIClock;
    const bool Pause=Page!=EPage::Play || Current==EShift::Envelope || WaitingBadge;
    if(Pause)
    {
        StopWalking();
        // Pausing itself suspends movement. Flushing here would turn a held key
        // into a new press as the next page opens.
        if(Bot)for(FName N:{FName("HoldingA"),FName("HoldingW"),FName("HoldingS"),FName("HoldingD")})WriteFlag(Bot,N,false);
    }
    if(!ComingBack)UGameplayStatics::SetGamePaused(this,Pause);
    if(Overlay)
    {
        UiBlocks=IsBlocked();
        Overlay->SetVisibility(UiBlocks?ESlateVisibility::Visible:ESlateVisibility::HitTestInvisible);
        if(UiBlocks)
        {
            PC->SetShowMouseCursor(true);
            FInputModeGameAndUI In;
            In.SetHideCursorDuringCapture(false);
            In.SetLockMouseToViewportBehavior(EMouseLockMode::DoNotLock);
            PC->SetInputMode(In);
        }
        else
        {
            PC->SetShowMouseCursor(true);
            if(Router){Router->SetActorTickEnabled(true);Call(Router,"OpenPointer");}
        }
    }
}
void AShiftDirector::OpenFileLog()
{
    if(Page==EPage::Journal){Open(EPage::Play);return;}
    if(Page!=EPage::Play||Current<EShift::Drawer||Current>=EShift::Flight)return;
    BookTab=0;JournalPage=FMath::Max(0,R.Clues.Num()-1)/5;
    Open(EPage::Journal);
}
void AShiftDirector::Confirm(int32 Choice,const FString& Text)
{
    Action=Choice;Question=Text;QuestionBack=Page;Open(EPage::Confirm);
}
void AShiftDirector::Accept(int32 Choice)
{
    switch(Choice)
    {
        case 1:NewGame();break;
        case 2:ResumeAfter=true;LeaveForMenu();break;
        case 3:if(!ComingBack&&Current!=EShift::Interview&&!WaitingBadge&&Current<EShift::Flight)Store();LeaveForMenu();break;
        case 4:UKismetSystemLibrary::QuitGame(this,PC,EQuitPreference::Quit,false);break;
        case 5:ChooseChapter(PendingChapter);break;
        default:Open(QuestionBack);break;
    }
}
void AShiftDirector::Back()
{
    switch(Page)
    {
        case EPage::Play:
            if(Current==EShift::Credits){Finish();return;}
            if(Current==EShift::Flight && R.Time>24){Shift(EShift::Credits);return;}
            Open(EPage::Pause);break;
        case EPage::Main:Confirm(4,Z("确认离开办公室？"));break;
        case EPage::Options:ApplySettings(true);Open(Parent);break;
        case EPage::Chapters:PendingChapter=0;Open(Parent);break;
        case EPage::Confirm:Open(QuestionBack);break;
        case EPage::Inspect:
            if(Margins::Read(*this))Dismiss();
            else{InspectKey=NAME_None;Open(EPage::Play);}
            break;
        case EPage::Journal:case EPage::Pause:Open(EPage::Play);break;
        default:break;
    }
}
void AShiftDirector::MoveCursor(int32 Inc)
{
    int32 N=ShiftMenu::Count(Page);
    if(Page==EPage::Options)N=OptionTab==0?7:OptionTab==1?5:5;
    if(Page==EPage::Journal)
    {
        int Total=BookTab==0?R.Clues.Num():R.Diary.Num();
        int Count=BookTab==0?5:8;
        JournalPage=FMath::Clamp(JournalPage+Inc,0,FMath::Max(0,Total-1)/Count);
    }
    if(N)
    {
        if(Cursor==98)Cursor=Inc>0?N-1:0;
        Cursor=(Cursor+Inc+N)%N;
        if(!ShiftMenu::Enabled(Page,Cursor,HasFile()))Cursor=(Cursor+Inc+N)%N;
    }
    Hover=-1;
    Sound("Click",.34f);
}
void AShiftDirector::Dispatch(int32 Button)
{
    if(Button<0||ComingBack||ExitPending)return;
    Sound("Click",.55f);
    if(Button==98){Back();return;}
    if(Button==99){OpenFileLog();return;}
    switch(Page)
    {
    case EPage::Main:
        if(Button==0)
        {
            if(HasFile()) Confirm(1,Z("从第一天重新开始？当前主线进度会更新。"));
            else NewGame();
        }
        if(Button==1) {if(HasFile())RestoreCheckpoint();else Explain(Z("暂时没有入职记录"));}
        if(Button==2){Parent=Page;Open(EPage::Chapters);}
        if(Button==3){Parent=Page;OptionTab=0;Open(EPage::Options);}
        if(Button==4)Confirm(4,Z("确认退出游戏？"));
        break;
    case EPage::Pause:
        if(Button==0)Open(EPage::Play);
        if(Button==1){Parent=Page;Open(EPage::Chapters);Cursor=FMath::Clamp(R.Chapter-1,0,5);}
        if(Button==2 && HasFile())Confirm(2,Z("回到最近一次归档的位置？"));
        if(Button==3){Parent=Page;OptionTab=0;Open(EPage::Options);}
        if(Button==4)Confirm(3,ChapterPreview?Z("结束本次体验，返回标题页？主线存档不变。"):Z("保存当前进度，返回标题页？"));
        if(Button==5)Confirm(4,ChapterPreview?Z("退出游戏？本次选章体验的进度不会保留。"):Z("退出游戏？将保留最近的自动存档。"));
        break;
    case EPage::Confirm: if(Button==1) Accept(Action);else Open(QuestionBack);break;
    case EPage::Chapters:
        if(Button<6)
        {
            if(Parent==EPage::Pause)
            {
                PendingChapter=Button+1;
                const FString Label=ChapterName(PendingChapter);
                Confirm(5,ChapterPreview?FString::Printf(TEXT("从「%s」开头体验？当前试玩进度将清除。"),*Label):
                    FString::Printf(TEXT("进入「%s」？主线保留到最近一次存档。"),*Label));
            }
            else ChooseChapter(Button+1);
        }
        break;
    case EPage::Options:
        if(Button>=60 && Button<=62){OptionTab=Button-60;Cursor=0;}
        else if(Button==59)Back();
        else ChangeSetting(Button%10,Button>=20&&Button<30?-1:1);
        break;
    case EPage::Journal:
        if(Button==10||Button==11){BookTab=Button-10;JournalPage=FMath::Max(0,(BookTab==0?R.Clues.Num():R.Diary.Num())-1)/(BookTab==0?5:8);}
        if(Button>=20&&Button<=24)Margins::Revisit(*this,Button-20);
        if(Button==12||Button==13)MoveCursor(Button==12?-1:1);
        break;
    case EPage::Play:
        if(WaitingBadge){HandOver();break;}
        if(Current==EShift::Envelope)
        {
            R.Part++;R.Time=0;Sound("Paper");
            if(R.Part>3)
            {
                OfficeSet::LeaveStation(*this);
                Claim("Swallow");Shift(EShift::Interview);Open(EPage::Play);
                if(!Sequence->IsPlaying()) Sequence->Play();
            }
            else if(R.Part<3)Store();
            break;
        }
        if(Memory())StudyHandle(Button);
        if(Current==EShift::Credits&&R.Time>1)Finish();
        break;
    case EPage::Inspect:
        if(Button==61&&Margins::Leaf(*this)>=0)Margins::Toggle(*this);else Margins::Confirm(*this);
        break;
    default:break;
    }
}
void AShiftDirector::Pressed(FKey K)
{
    if(ExitPending||ComingBack||!Init)return;
    if(Held.Contains(K))return;
    Held.Add(K);
    if(K==EKeys::F1 && (Page==EPage::Play||Page==EPage::Inspect||Page==EPage::Sort||Page==EPage::Recovery))
    {
        Settings->DetailedHelp=!Settings->DetailedHelp;
        AskedUntil=0;Alert=0;
        ApplySettings(false);
        Sound("Paper",.31f);
        return;
    }
    if(K==EKeys::Q){AskedUntil=UIClock+4.5f;Rustle=0;}
    if(K!=EKeys::LeftMouseButton&&K!=EKeys::RightMouseButton)LastGesture=UIClock;
    if(K==EKeys::LeftMouseButton||K==EKeys::RightMouseButton)
    {
        if(K==EKeys::LeftMouseButton && Page==EPage::Play&&!IsBlocked())PointPress(true);
        if(K==EKeys::RightMouseButton&&Page!=EPage::Play)Back();
        return;
    }
    if(K==EKeys::Escape||K==EKeys::P||K==EKeys::BackSpace)
    {
        if(K==EKeys::P && Page==EPage::Main)return;
        Back();return;
    }
    if(K==EKeys::Tab)
    {
        if(Page==EPage::Options){Dispatch(60+((OptionTab+1)%3));return;}
        if(Page==EPage::Journal){Back();return;}
        if(Page==EPage::Play)OpenFileLog();
        return;
    }
    int32 Digit=K==EKeys::One?0:K==EKeys::Two?1:K==EKeys::Three?2:K==EKeys::Four?3:K==EKeys::Five?4:K==EKeys::Six?5:K==EKeys::Seven?6:K==EKeys::Eight?7:-1;
    if(Page!=EPage::Play)
    {
        if(Page==EPage::Inspect&&Margins::Leaf(*this)>=0)
        {
            if(K==EKeys::SpaceBar)Margins::Toggle(*this);
            else if(K==EKeys::E||K==EKeys::Enter)Margins::Confirm(*this);
            return;
        }
        if(Page==EPage::Options && (K==EKeys::A||K==EKeys::D||K==EKeys::Left||K==EKeys::Right)){ChangeSetting(Cursor,K==EKeys::Left||K==EKeys::A?-1:1);return;}
        if(Page==EPage::Journal&&Digit>=0&&Digit<5){Margins::Revisit(*this,Digit);return;}
        if(Page==EPage::Journal && (K==EKeys::W||K==EKeys::S||K==EKeys::Up||K==EKeys::Down)){Dispatch(10+(1-BookTab));return;}
        if(K==EKeys::Up||K==EKeys::W||K==EKeys::Left||K==EKeys::A){MoveCursor(-1);return;}
        if(K==EKeys::Down||K==EKeys::S||K==EKeys::Right||K==EKeys::D){MoveCursor(1);return;}
        if(Digit>=0 && Page!=EPage::Confirm){Dispatch(Digit);return;}
        if(K==EKeys::Enter||K==EKeys::SpaceBar||K==EKeys::E){Dispatch(Cursor);return;}
        return;
    }
    if(Current==EShift::Envelope || WaitingBadge || Current==EShift::Credits)
    {
        if(K==EKeys::Enter||K==EKeys::E||K==EKeys::SpaceBar)Dispatch(0);
        return;
    }
    if(Cinematic()||R.RobotState==1||R.SceneAction>=0)return;
    if(Memory()){StudyInput(K);return;}

    if(K==EKeys::M&&Current>=EShift::FirstBlink&&Current<EShift::Door)
    {
        if(!Split()&&Current>=EShift::Index)
        {
            SetInnerPerception(!R.Inside);Veil=.45f;Sound("Servo");RequestSave();
        }
        else Explain(Z("压着眼睑的东西还没有松开"));
        return;
    }
    if(K==EKeys::J || K==EKeys::X || K==EKeys::SpaceBar)
    {
        if((GetStage()==6||GetStage()==5) && Current>=EShift::Trial)
        {
            if(K==EKeys::X)WorkDone(false);else DeskKey(K==EKeys::J);return;
        }
        if(K==EKeys::SpaceBar&&ActiveTarget()>=0){Interact(ActiveTarget());return;}
    }
    if(K==EKeys::F)
    {
        if(GetStage()==5){SetDual(false);return;}
        if(GetStage()==6&&R.Holder<0&&R.Booted){SetDual(true);return;}
        if(ActiveTarget()>=0){Interact(ActiveTarget());return;}
    }
    if(K==EKeys::R)
    {
        if(R.Holder>=0){Explain(Task(),5);return;}
        if(Split()&&R.Booted)
        {
            // Recovery is local to the remote. Keep the worker, clues and office intact.
            Bot->SetActorLocationAndRotation(FVector(729,533,3.52),FRotator(0,90,0),false,nullptr,ETeleportType::TeleportPhysics);
            Put(Bot,"DriveHeading",90); WriteFlag(Bot,"CameraAcquired",false);
            Explain(Z("遥控端已回到椅边"));RequestSave();return;
        }
    }
    if(K!=EKeys::E)return;
    if(OfficeCounter::Reading(*this))
    {
        if(Current==EShift::Duty&&R.Work>0)return;
        if(Current==EShift::Rework){StandUp();return;}
        DeskKey(Number(Story,"DocumentPhase")==1);return;
    }
    if(ReadObject<AActor>(Deploy,"RobotModal") && Flag(ReadObject<AActor>(Deploy,"RobotModal"),"IsOpen"))
    {
        auto* Screen=ReadObject<AActor>(Deploy,"RobotModal");
        if(!Call(Screen,"CloseView"))WriteFlag(Screen,"IsOpen",false);
        return;
    }
    if(Flag(Deploy,"RobotCarryBusy"))return;
    if(GetStage()==5){if(Current==EShift::Lane&&ActiveTarget()>=0)Interact(ActiveTarget());else StandUp();return;}
    if(GetStage()==11){StandUp();return;}
    if(Flag(Deploy,"RobotCarried"))
    {
        if(GetStage()!=6&&Near(Seat->GetActorLocation(),150)&&Current>=EShift::Pocket){PrimaryChair();return;}
        Call(Deploy,"RefreshRobotAction");
        if(Flag(Deploy,"RobotCanPlace")){Call(Deploy,"UseRobotKey");Sound("Click");RequestSave(1.18f);}
        else Explain(Z("前方放不下，转向空地再放"));
        return;
    }
    if(GetStage()==6 && Current>=EShift::Pocket&&R.Holder<0&&!Flag(Deploy,"HasBooted"))
    {
        Call(Deploy,"RefreshRobotAction");
        if(Flag(Deploy,"RobotCanPickUp")){Call(Deploy,"UseRobotKey");Sound("Click");RequestSave(1.12f);return;}
    }
    if(GetStage()==6){StandUp();return;}
    if(GetStage()!=7&&GetStage()!=0)return;
    int32 T=ActiveTarget();
    if(T>=0){Interact(T);return;}
    if(InSight>=0){Interact(50+InSight);return;}
    if(R.Holder<0&&Current>=EShift::Pocket)
    {
        Call(Deploy,"RefreshRobotAction");
        if(Flag(Deploy,"RobotCanPickUp")){Call(Deploy,"UseRobotKey");RequestSave(1.15f);return;}
    }
    if(Near(Seat->GetActorLocation(),153)&&Current>=EShift::Chair){PrimaryChair();return;}
    AActor* Closed=nullptr;float Best=146;
    for(auto D:Doors)if(Flat(Here(),D->GetActorLocation())<Best){Best=Flat(Here(),D->GetActorLocation());Closed=D;}
    if(Closed)
    {
        if(Closed==DirectorDoor&&Current<EShift::Door){Explain(Z("这张卡只给实习生开门"));return;}
        Call(Closed,"SwingDoor");Sound("Drawer"); RequestSave(1.3f);return;
    }
    Explain(Task());
}
void AShiftDirector::Released(FKey K)
{
    Held.Remove(K);
    if(K==EKeys::LeftMouseButton&&PointerDown3D)PointPress(false);
}
void AShiftDirector::PointerClick(FVector2D At,bool Down)
{
    Pointer=At;
    if(ShiftMenu::Count(Page))
    {
        Hover=ShiftMenu::Hit(Page,At,HasFile());
        if(Hover>=0)Cursor=Hover;
    }
    if(Page==EPage::Play&&Memory()&&BookPointer(At,Down))return;
    if(Page==EPage::Play&&OfficeCounter::Reading(*this))
    {
        Hover=OfficeCounter::Point(*this,At);
        if(Down)
        {
            MouseHeld=MenuPress=true;PointerDown=At;Selected=Hover;return;
        }
        const bool Click=MenuPress&&MouseHeld&&Hover==Selected&&FVector2D::Distance(At,PointerDown)<13.;
        MenuPress=MouseHeld=false;Selected=-1;
        if(Click)
        {
            if(Hover==301)DeskKey(false);
            else if(Hover==302)DeskKey(true);
            else if(Hover==303)WorkDone(false);
        }
        return;
    }
    if(Down){DragAmount=0;MouseHeld=true;PointerDown=At;Action=Page==EPage::Confirm?Action:Hover;MenuPress=true;Selected=Hover;return;}
    MouseHeld=false;
    if(!MenuPress)return;
    MenuPress=false;
    if(Hover==Selected && Hover>=0)Dispatch(Hover);
    else if(WaitingBadge&&FVector2D::Distance(At,FVector2D(862,504))<280)HandOver();
}
void AShiftDirector::PointerMove(FVector2D At)
{
    if(ShiftMenu::Count(Page)&&!At.Equals(Pointer,.01))
    {
        const int32 Row=ShiftMenu::Hit(Page,At,HasFile());
        if(Row>=0)Cursor=Row;
    }
    if(Page==EPage::Play&&Memory()&&BookPointer(At,MouseHeld,true)){Pointer=At;PointerAge=UIClock;return;}
    if(Page==EPage::Play&&MouseHeld&&Memory()&&R.Chapter>1)
    {
        const FVector2D Motion0=At-Pointer;
        DragAmount+=FMath::Min(93.f,float(Motion0.Size()));
        if(DragAmount>=5.f)
        {
            MenuPress=false;auto& P=R.Study.Trip.Pivot;
            P.X=FRotator::NormalizeAxis(P.X+FMath::Clamp(Motion0.X,-83.,83.)*.176*Settings->Sensitivity);
            P.Y=FMath::Clamp(P.Y-FMath::Clamp(Motion0.Y,-60.,60.)*.13*Settings->Sensitivity,-31.,42.);
        }
    }
    if(Page==EPage::Play&&MouseHeld&&OfficeCounter::Reading(*this)&&FVector2D::Distance(At,PointerDown)>=13.)MenuPress=false;
    if(Page==EPage::Inspect&&Margins::Leaf(*this)>=0&&MouseHeld&&Selected==61)
    {
        DragAmount+=FMath::Abs(float(At.X-Pointer.X));
        if(DragAmount>6.)
        {
            MenuPress=false;
            Margins::Scrub(*this,float(At.X-Pointer.X)/323.f);
        }
    }
    Pointer=At;PointerAge=UIClock;
}
bool AShiftDirector::PrimaryChair()
{
    if(!Near(Seat->GetActorLocation(),155)||GetStage()==6 ||GetStage()==5)return false;
    if(GetStage()!=0&&GetStage()!=7)return false;
    SetStruct(Deploy,"HeroEntryPosition",Here());SetStruct(Deploy,"HeroEntryRotation",PC->GetControlRotation());
    SetStruct(Deploy,"HeroStandingEye",PC->PlayerCameraManager->GetCameraLocation()-EyeOffset());
    Assign(Deploy,"SeatHit",Seat);Assign(Router,"LastClickedChair",Seat);
    Call(Deploy,"ClickChair");
    if(GetStage()==7||GetStage()==0)Call(Deploy,"GoToSeat");
    RequestSave(1.12f);return true;
}
#undef Z
