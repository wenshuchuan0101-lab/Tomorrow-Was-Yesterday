#include "ShiftDirector.h"
#include "ShiftOffice.h"
#include "ShiftScenery.h"
#include "ShiftPaths.h"
#include "LevelSequencePlayer.h"
#include "LevelSequenceActor.h"
#include "GameFramework/PlayerController.h"
#include "Camera/PlayerCameraManager.h"
#include "Components/SceneComponent.h"
#include "Components/PrimitiveComponent.h"
#include "Components/SkeletalMeshComponent.h"
#include "GameFramework/PawnMovementComponent.h"
#include "Kismet/GameplayStatics.h"
#include "Engine/SceneCapture2D.h"
#include "Engine/StaticMeshActor.h"
#include "Engine/LevelStreaming.h"
using namespace OfficeBP;
#define Z(Lit) FString(TEXT(Lit))

int32 AShiftDirector::Chapter(EShift Step)const
{
    if(Step<EShift::Attention)return 1;
    return FMath::Clamp(int(Step)-int(EShift::Attention)+1,1,6);
}
FString AShiftDirector::ChapterName(int32 I)const
{
    static const TCHAR* Names[]={TEXT(""),TEXT("注意力争夺"),TEXT("微缩办公室 · 追逐迟到的金币"),TEXT("图纸内外"),TEXT("言外之意"),TEXT("最后的重量"),TEXT("飞鸟")};
    return Names[FMath::Clamp(I,0,6)];
}
FString AShiftDirector::Title()const{return ChapterName(R.Chapter);}
FString AShiftDirector::ClueText(FName Key)const
{
    static const TMap<FName,FString> Texts={
       {"LateCoin",Z("迟到的金币|台灯下的信封里只有这一枚。姐姐说，发了工资就带我去坐小火车。")},
       {"LoftFound",Z("姐姐的图纸|她在最高的地方，给一只飞不动的鸟改图。")},
       {"Swallow",Z("最后的留言|姐姐林遥失联第 17 天。她总把车票折成燕子，左翼短一截。我们说好一起去看海。")},
       {"Pass",Z("实习证 08|周组长把 08 号桌给了我。背面粘着两层标签，去年有人用过。")},
       {"LightShow",Z("抽屉里的放映机|姐姐把借来的回形针弯成了小船、灯塔和燕子。很久以前家里停电，她就这样在墙上给我放电影。")},
       {"Initial",Z("夹层里的旧票|燕子翅尖少了一角。票背有姐姐的笔迹和一个编号 0417。她也坐过这里。")},
       {"Pair",Z("第一份签收|白联送人事，蓝联留工位。两张纸的编号应该相同。")},
       {"Rejected",Z("同一张退件|符合要求的 0417 也被退回。复核人和经办人不能相同，可这个部门只有我一个人。")},
       {"Carbon",Z("蓝色底联|补打人写的是林遥。第一次复核替小满签收，第二次就记成了她的工作。")},
       {"Relay",Z("缺口|姐姐画过一条藏在椅脚后的路。圆圈是路标，双横线标着通向主管室的退件槽。")},
       {"Low",Z("椅脚上的字|从地面才能看到修正带底下的字。桌号 08 转派到 05，原件送主管。")},
       {"ShellMorning",Z("桌腿上的分机|小满对着分机要了一天的假。录下来的不是请假，是姐姐答应帮忙的半句话。")},
       {"ShellNight",Z("夜间转接|林遥要的是一份退件。系统把座席空着的十七份电话也转给了她。")},
       {"ShellWitness",Z("被剪短的声音|她说「我来签收，不代签」。归档的磁带却停在「我来签」。最后的三个字还在余音里。")},
       {"Forgery",Z("未签的离职书|档案写着「自愿离职」。门底那张对折的黄纸上只有四个字，姐姐写的「我没签字」。")},
       {"Shelves",Z("重印单|系统把每次好心帮忙都当成了她的新岗位。到打印室找那份从来没印完的原件。")},
       {"Copy",Z("复印机的记忆|0417 的副本不像复印件。每一份都多出一格，要姐姐接手下一个人的活。")},
       {"Stone",Z("没有人的空位|小满想照顾家人。姐姐在筛选表里给她留了一行，替她补上缺勤。")},
       {"Help",Z("转交栏|「我来吧」原是姐姐对小满说的话，系统却把这句话写进了长期职责。")},
       {"Pay",Z("工资袋|加薪凭证的背面，是一笔比工资更长的加班时间。钱进了口袋，名字却变淡了。")},
       {"Lift",Z("最后一张奖状|任务拿得越多，名牌就升得越高。最后连升职的通知都是发给工号，不再写姓名。")},
       {"Blink",Z("第二层皮肤|两个镜头终于看见同一幅挂毯。垂下的流苏是睫毛，抬起时要停住。")},
       {"Verdict",Z("胃里的印章|批准件进记录，退件送回原位。把同一张表送回不同的嘴，就会让它们互相否决。")},
       {"Slip",Z("永久转寄|小满的假条没变，管线却把签收变成代办。最后连余姨的报修单都由林遥代签了。")},
       {"Vein",Z("送件管|打印室的管线按顺序收缩。每多一轮传递，权限右移一格，名字就少一个字。")},
       {"Quota",Z("座椅的刻度|她每多做一项，椅子的束带就紧一格。最后接住的是主管不肯签的那一份。")},
       {"PunchEight",Z("空座签到|把 08 的工牌留在桌上。人已经离开，钟却在出勤一栏盖了章。")},
       {"PunchHall",Z("隔着墙的签名|会议室里没人看得见那张卡。它照样替林遥签到。")},
       {"PunchDouble",Z("同一分钟|两头的工位在同一分钟记下她的出勤。她的工号同时替几个空位上班。")},
       {"Loose",Z("半张工资单|最上面那一栏没有姓名，只有权限。拆下来的细线绕向了主管室。")},
       {"File",Z("人事异动表|实习、代办、复核、主管。0417 没办离职，是被调去了签字层。")},
       {"SweetReel",Z("小满的糖片|那天小满在医院，林遥亲手替她上了夜班。玻璃纸里，第一行字还会跟着手走。")},
       {"DustReel",Z("余姨的灰底片|余姨追着姐姐出了会议室。没过几分钟，空桌上又多了一张签好名的单子。")},
       {"RedReel",Z("严主管的笔芯|他把自己的担保转给了她。后来，他把笔锁进抽屉，红字还在往下写。")},
       {"Developed",Z("没有签字的人|最早，工号跟着人走。后来，楼把她的签名缝在岗位上。要退那张任命，就要见到原件持有人。")},
       {"Seal",Z("临时代签|以经办人和原件持有人的身份退回最后一次任命，把原件当面交还。")},
       {"Bearer",Z("出示本人|足够大的工牌只会刷出下一层职位。走近了，最后一枚钉子压在她的照片上。原件收件人，林遥。")},
       {"Sister",Z("姐姐|她坐在所有线的尽头，手里还在折那只左翼短一点的燕子。")},
       {"Dark",Z("盲区|让三个监控端轮流看向彼此，大楼就再也看不见那张椅子。")},
       {"Backflow",Z("退还|原路退回审批，把那些本不属于她的工作还给每一个发出它的人。")},
       {"Rota",Z("轮班机|早、中、夜三个岗位，打卡的是同一个工号。我在滚筒上走了一遍，三个班次都跟着同一双脚。")},
       {"Lines",Z("三根神经|椅子底下有总机。别人按一次「转交」，她的手就会动一次。")},
       {"Refusal",Z("原路退回|把考勤、担保和职位都退给发出它们的部门。现在，姐姐的手可以自己停下了。")},
       {"Released",Z("空白的一栏|所有控制线都松了。最后一格，留给她自己写。")},
       {"Free",Z("一起走吧|她没有再替任何人签字。她选了靠窗的位置，窗外是我们要去的海。")},
       {"Friend",Z("小满的糖纸|小满说林遥总把糖放在她的杯子下面。那几天她在医院陪妈妈，所有晚班都被林遥接了。")},
       {"Sweep",Z("余姨的遗失物袋|余姨给她留了三张工牌。实习、代班、复核代理，工号都是 0417。")},
       {"Shred",Z("严主管的碎纸|他把一项不愿签的风险责任塞给了林遥。碎纸机吃不下订书钉，才留下红字。")},
       {"Pot",Z("杯底的海|有人用蓝墨水在水渍中画了小岛。姐姐小时候总给每个污点画上海岸。")},
       {"Notes",Z("借用簿|借订书机。借半天假。借她的工号。最后两行，没人填归还日期。")},
       {"Late",Z("夜班的便当|余姨留了两碗面，只收到一个空碗。主管那晚根本没回来。")},
       {"Tape",Z("未寄的便条|姐姐给组长留了一句「让她自己填吧」。背面的申请人一栏很干净。")},
       {"Fish",Z("折角的车次表|窗台上贴着路线。坐末班车到东堤，日出前，海鸟会先来。")},
       {"PrintInk",Z("试印页|复印机给一张空白纸打了十七个「已阅」。蓝色油墨还没干。")},
       {"ClockIn",Z("考勤夹|周组长把自己的打卡时间往后挪了六分钟。她在等最后一个赶车的孩子。")}
    };
    if(auto* T=Texts.Find(Key))return *T;
    return Z("工作记录|")+Key.ToString();
}
void AShiftDirector::Claim(FName Key,int Cost)
{
    if(R.Know(Key))return;
    R.Clues.Add(Key); R.Focus=FMath::Clamp(R.Focus-Cost,0,100);Sanity=R.Focus;
    FString A,B;ClueText(Key).Split(TEXT("|"),&A,&B);
    if(!A.IsEmpty()) {Note=A;HitFX=3.8f;Sound("Paper",.65f);}
    RequestSave(.16f);
}
void AShiftDirector::Say(FString Who,FString Body,float Sec,FName Audio,bool Record)
{
    if(Body.IsEmpty())return;
    if(Record) R.Diary.AddUnique(Who+TEXT("  ·  ")+Body);
    // Keep the underlying diary and every clue. Only cast members actually
    // involved in giving or returning a task speak. Asides remain in the book.
    if(Who==Z("我")||Who==Z("系统")||Who.Contains(Z("记忆"))||Who.Contains(Z("便签"))||
        Current==EShift::Flight || Memory() ||
        (R.Holder>=0 && Current!=EShift::Clearance) ||
        (Current==EShift::Lane && Listening>=0))return;
    if(Audio.IsNone())Audio=FName(*FString::Printf(TEXT("Line_%08X"),FCrc::StrCrc32(*Body)));
    Lines.Add({MoveTemp(Who),MoveTemp(Body),Sec,Audio});
}
void AShiftDirector::Explain(FString What,float Sec){Toast=MoveTemp(What);Alert=Sec;}
void AShiftDirector::Inspect(FName Key,FString Tag,FString Header,FString Body)
{
    FromCasebook=false;
    PopupTag=Tag; PopupTitle=Header;PopupText=Body;InspectKey=Key;Open(EPage::Inspect); Sound("Paper");
}
void AShiftDirector::Dismiss()
{
    FName K=InspectKey;InspectKey=NAME_None;
    if(FromCasebook){FromCasebook=false;Open(EPage::Journal);return;}
    Open(EPage::Play);
    if(!K.IsNone()) Claim(K);
    if(K=="Initial"&&Current==EShift::Drawer)Shift(EShift::Chair);
    if(K=="Carbon"&&Current==EShift::BlueCopy)Shift(EShift::Rework);
    if(K=="Shelves"&&Current==EShift::Archive)Shift(EShift::Dispatch);
    if(K=="Loose"&&Current==EShift::BreakRoom)Shift(EShift::Index);
    Store();
}
void AShiftDirector::HandOver()
{
    if(!WaitingBadge)return;
    WaitingBadge=false;R.Passed=true;Claim("Pass");Open(EPage::Play);
    UGameplayStatics::SetGamePaused(this,false);
    if(!Sequence->IsPlaying())Sequence->Play();
    Sound("Paper");Store();
}
void AShiftDirector::PrepFlags()
{
    if(Current>=EShift::Drawer && Guide){Guide->SetActorTickEnabled(false);WriteFlag(Guide,"FinishedGuide",true);}
    if(Studying())return;
    if(Current>=EShift::Flight)SetInnerPerception(false);
    if(DirectorDoor)
    {
        // This is the original pivot. Keep its hit target and hinge movement.
        Put(DirectorDoor,"DoorReadyAt",Current<EShift::Door?1.e7:0);
    }
}
void AShiftDirector::Shift(EShift To,bool SaveIt)
{
    const int OldChapter=R.Chapter;
    R.Step=To; Current=To; R.Chapter=Chapter(To);R.Part=R.Score=R.Bits=0;R.Time=R.Phase=0;
    R.SceneAction=-1;R.ActionT=0;Selected=-1;BeatIndex=-1;OpenEye=WatchSoon=Exposed=false;
    R.Tiles.Reset();Motion.Reset();Picks.Reset();Options.Reset();R.ReadyToLeave=false;
    ResetFocus();
    TargetId=-1;Danger=-1;Alarm=0;Alert=0;LastEye=-1; LastPress=-1;HitTime=0;
    if(OldChapter!=R.Chapter)
    {
        ChapterTime=4;
        R.ClockEye=0; R.Exposure=0;R.LastCover=Here();
        Sound("Click",.8f);
    }
    switch(To)
    {
        case EShift::Envelope: R.Clock=1; SetLighting(1);break;
        case EShift::Interview:break;
        case EShift::Chair:
            Say(Z("周组长"),Z("八号位。桌上那台小车是上个设计师留下的。"));break;
        case EShift::Pocket:
            SetLighting(2);break;
        case EShift::Flight:
            R.LinkMask=0;Claim("Free");Lines.Reset();R.Clock=7;SetLighting(7);Set->PrepareEnding();SetInnerPerception(false);StopWalking();
            PC->SetIgnoreMoveInput(true);PC->SetIgnoreLookInput(true);
            break;
        case EShift::Credits:
            R.Finished=true;Save->Won=true;break;
        default:break;
    }
    PrepFlags(); ProvideTargets();PrintDebug(TEXT("Enter"));
    if(SaveIt)Store();
}
bool AShiftDirector::InRange(const FShiftTarget& T)const
{
    FVector Origin=T.Bot?BotPos():Here();
    if(Flat(Origin,T.Spot)>T.Reach)return false;
    if(T.Bot)return Split();
    if(GetStage()==5||GetStage()==11)return false;
    if(GetStage()==6 && T.Id!=1 && T.Id!=2 && T.Id!=30)return false;
    if(T.Id>=50&&T.Id<60)return true;
    if(T.Spot.Y < -300)
    {
        if(T.Spot.X<-225 && (Origin.X>-240||Origin.Y>-213))return false;
        if(T.Spot.X>=-225 && T.Spot.X<360 && (Origin.Y>-246||Origin.X>360||Origin.X<-224))return false;
        if(T.Spot.X>=360 && (Origin.Y>-138||Origin.X<360))return false;
    }
    if(T.Spot.X < -325 && T.Spot.Y>0 && Origin.X>-142)return false;
    return true;
}
int32 AShiftDirector::ActiveTarget()const
{
    if(R.SceneAction>=0)return -1;
    int Primary=MainTarget();
    for(const auto& T:Targets)if(T.Id==Primary&&InRange(T))return Primary;
    int32 Best=-1; double Score=1.e9;
    for(const auto& T:Targets)
    {
        if(!InRange(T))continue;
        double D=Flat(T.Bot?BotPos():Here(),T.Spot);
        if(T.Id>=50)D+=92;
        if(D<Score){Score=D;Best=T.Id;}
    }
    return Best;
}
void AShiftDirector::ProvideTargets()
{
    Targets.Reset();
    if(Memory()||Cinematic()||Current==EShift::Envelope||R.RobotState==1)return;
    auto Add=[this](FVector Spot,const TCHAR* Name,float Radius=140,int32 Code=0,bool BotOnly=false){Targets.Emplace(Spot,Name,Radius,Code,BotOnly);};
    if(R.Holder>=0)
    {
        RecoveryTargets();return;
    }
    if(R.Booted&&Flag(Deploy,"RobotCarried")&&GetStage()==7)
    {
        Add({694.5,462,64},TEXT("08 号 · 坐下"),150,2);return;
    }
    switch(Current)
    {
    case EShift::Drawer:Add({647,529,47},TEXT("08 号桌 · 上层抽屉"),178,1);break;
    case EShift::Chair:case EShift::Trial:case EShift::Duty:case EShift::Rework:case EShift::Pocket:case EShift::Pilot:case EShift::Lane:
        if(Split())
        {
            if(Current==EShift::Pilot) Add({729,287,9},TEXT("椅脚下的黄线"),64,4,true);
            if(Current==EShift::Lane) ListenMark();
        }
        else if(GetStage()!=6)Add({694.5,462,64},TEXT("08 号 · 坐下"),150,2);
        break;
    case EShift::BlueCopy:Add({297,401,78},TEXT("蓝色底联"),124,3);break;
    case EShift::Archive: Add({-111,648,95},TEXT("人事留底柜"),144,6);break;
    case EShift::Dispatch:Add({-11,-593,112},TEXT("重印原件"),144,7);break;
    case EShift::FirstBlink:Add({-131,96,155},TEXT("触碰垂下的流苏"),113,11);break;
    case EShift::Mouth:Add({223,553,104},TEXT("验收退件"),129,12);break;
    case EShift::Duct:Add({-9,-586,116},TEXT("听传件管搏动"),143,13);break;
    case EShift::Bands:Add({684,454,77},TEXT("解除绩效扣"),137,14);break;
    case EShift::BreakRoom:
        if(CheckingIn()) DeskRoll();
        else Add({-127,644,118},TEXT("夹在管线里的半张纸"),142,15);
        break;
    case EShift::Index:Add({261,111,89},TEXT("还原异动履历"),135,16);break;
    case EShift::Clearance:FindWitnesses();break;
    case EShift::Door:
        if(Here().X>=-175)Add({-137,208,134},TEXT("刷代签证"),140,18);
        else Add({-404,246,104},TEXT("递还原件"),153,19);
        break;
    case EShift::Blind:
        if(!(R.Bits&1))Add({-250,66,148},TEXT("转开门侧探头"),117,20);
        if(!(R.Bits&2))Add({-753,114,154},TEXT("转开窗侧探头"),117,21);
        if(!(R.Bits&4))Add({-675,440,145},TEXT("转开柜侧探头"),127,22);
        break;
    case EShift::Reverse:Add({-746,356,113},TEXT("反向送件"),130,23);break;
    case EShift::Untie:
        if(!R.Has("Uplink")){Add({-742,355,86},TEXT("接通小车"),149,38);break;}
        if(!(R.Bits&1))Add({-306,336,110},TEXT("解开右侧牵引"),115,24);
        if(!(R.Bits&2))Add({-611,361,108},TEXT("松开左侧牵引"),118,25);
        if(!(R.Bits&4))Add({-473,220,103},TEXT("回收桌前连线"),120,26);
        break;
    case EShift::Answer:Add({-454,290,125},TEXT("和她说话"),161,27);break;
    default:break;
    }
}
#undef Z

#define Z(Lit) FString(TEXT(Lit))

namespace
{
bool IsAjar(AActor* Pivot)
{
    auto* Door=ReadObject<AActor>(Pivot,"Subject");
    return Door && FMath::Abs(FMath::FindDeltaAngleDegrees((double)Door->GetRootComponent()->GetRelativeRotation().Yaw,Number(Pivot,"ClosedYaw")))>35;
}
}
void AShiftDirector::Interact(int32 Which)
{
    if(R.SceneAction>=0||R.Reply||Memory()||Cinematic())return;
    if(Which>=31&&Which<=37){TakeNegative(Which);return;}
    if(Which>=60&&Which<=66)
    {
        const FName Ids[]={"Pot","Notes","Late","Tape","Fish","PrintInk","ClockIn"};
        FString A,B;ClueText(Ids[Which-60]).Split(TEXT("|"),&A,&B);
        Inspect(Ids[Which-60],Z("办公室  /  有人留下的东西"),A,B);return;
    }
    if(Which>=50&&Which<53)
    {
        const FString People[]={Z("小满"),Z("余姨"),Z("严主管")};
        const FString Before[]={Z("别动那个小纸袋。她说回来还要把糖分完。"),Z("鞋上那块纸帮我带过来。别看它小，上面常常有名字。"),Z("有问题走流程。你替别人答应过一次，再推就难了。")};
        const FString After[]={Z("她没有走。你把写着‘代’的那行往光底下照。"),Z("别擦正面，看看背面的旧胶，前头还贴过两张。"),Z("那张担保是我让她签的。我也怕丢饭碗。")};
        if(Current==EShift::Clearance && !R.Has("Developed")&&!(R.Testimony&(8<<(Which-50))))
        {TakeNegative(31+Which-50);return;}
        Say(People[Which-50],R.Memo?After[Which-50]:Before[Which-50]);return;
    }
    switch(Which)
    {
    case 1:
        if(!Flag(ArchiveDrawer,"DrawerOpen"))
        {
            Call(ArchiveDrawer,"UseDrawer");Sound("Drawer");R.Part=1;
            RequestSave(.65f);return;
        }
        if(R.SceneAction<0)TouchObject(1);return;
    case 2:PrimaryChair();return;
    case 3:
        if(OpenEye){Sound("Warn",.24f); return;}
        TouchObject(3);return;
    case 4:case 5:return;
    case 6:TouchObject(6);return;
    case 7:StudyBegin("LiftHouse");return;
    case 40:case 41:case 42:SetTimecard(Which);return;
    case 11:case 12:case 13:case 14:case 15:case 23:
        if(OpenEye && (Exposed||Which==11)){Sound("Warn",.29f);return;}
        TouchObject(Which);return;
    case 16:case 17:TouchObject(Which);return;
    case 18:
        if(!R.Has("InPerson")){R.Flags.AddUnique("InPerson");Claim("Bearer");Sound("Latch",.68f);}
        if(!IsAjar(DirectorDoor))
        {
            Put(DirectorDoor,"DoorReadyAt",0);Call(DirectorDoor,"SwingDoor");Sound("Drawer");R.Flags.AddUnique("DoorPermitted");
        }
        Explain(Z("往里走，把原件放上她的桌子。"));RequestSave(.65f);return;
    case 19:Shift(EShift::Recognition);return;
    case 20:case 21:case 22:
        if(OpenEye){Explain(Z("眼睑闭合时才能扳动镜头。"));Alert=1.9f;return;}
        R.Bits|=1<<(Which-20); R.LastCover=Here();Sound("Servo"); R.ClockEye=Tuning()->Closed*.58f;
        if(R.Bits==7){Shift(EShift::Reverse);return;}
        Explain(Z("镜头转向了另一个镜头。"));Store();break;
    case 38:if(Current==EShift::Untie&&!R.Has("Uplink"))StudyBegin("Cable");return;
    case 24:case 25:case 26:
    {
        if(OpenEye&&Exposed){Sound("Warn",.31f);return;}
        R.Bits|=1<<(Which-24); R.LinkMask=7&~R.Bits;Sound("Snap");R.LastCover=Here();
        if(R.Bits==7){CapturePose();Shift(EShift::Answer);return;}
        Store();
        Explain(Z("一根线松开了。"));break;
    }
    case 27:TakeHerHand();return;
    case 30:case 43:case 44:case 45:RescueAction(Which);return;
    default:break;
    }
}
void AShiftDirector::DeskKey(bool Stamp)
{
    if(Page!=EPage::Play||!Story||Current<EShift::Trial)return;
    const int Phase=Number(Story,"DocumentPhase");
    if(Stamp)
    {
        if(Phase==1)
        {
            if(!ReadObject<AActor>(Story,"PressTarget"))Assign(Story,"PressTarget",Tagged(GetWorld(),"Article_press_file"));
            Call(Story,"TryStamp");
        }
        else if(Phase!=4)Explain(Phase==0?Z("先等文件停稳"):Z("点一下纸摞，或按空格取一张"),1.7f);
        return;
    }
    if(Phase==5 || (Phase==2&&GetWorld()->GetTimeSeconds()-Number(Story,"StampStartedAt")>.58))
    {
        Call(Story,"BeginDocument"); Sound("Paper",.6f);
    }
    else if(Phase==1)Explain(Z("核对编号后，按 J 盖章或 X 退回"),1.6f);
}
void AShiftDirector::WorkDone(bool Stamped)
{
    if(Current<EShift::Trial||Current>EShift::Rework)return;
    if(GetStage()!=6&&GetStage()!=5)return;
    if(!Stamped)
    {
        if(Number(Story,"DocumentPhase")!=1){Explain(Z("先把文件送到框里。"));return;}
        Put(Story,"DocumentPhase",5);Put(Story,"SlideAlpha",0);Sound("Paper");
    }
    if(!Stamped){Sound("Paper",.48f);RequestSave();return;}
    HitTime=1.33f;Alarm=0;
    if(Current==EShift::Trial){Shift(EShift::Duty);return;}
    if(Current==EShift::Duty){R.Work=1;RequestSave(.65f);return;}
    if(Current==EShift::Rework){R.Work=0;Shift(EShift::Pocket);return;}
}
void AShiftDirector::Watch(float Dt)
{
    if(CheckingIn()&&R.Punching>0){TimeCheck(Dt);return;}
    const bool Normal=Current>=EShift::Duty && Current<=EShift::Rework;
    const bool Remote=Current==EShift::Lane&&Split() && R.Holder<0;
    const bool Beast=(Current>=EShift::FirstBlink&&Current<=EShift::BreakRoom)||Current==EShift::Blind;
    if(!Normal&&!Remote&&!Beast)
    {
        OpenEye=false;WatchSoon=false;Exposed=false;R.Exposure=0;Alarm=0;return;
    }
    const UShiftTuning* T=Tuning();
    const float Pause=FMath::Max(2.5f,T->Closed)*(Beast?.57f:1.f)*(Settings->Assist?1.5f:1.f);
    const float Warning=FMath::Max(T->Warning,1.65f);
    const float Window=FMath::Clamp(T->Open*(Beast?.48f:.57f),2.5f,6.f);
    float Cycle=Pause+Warning+Window;
    R.ClockEye=FMath::Fmod(R.ClockEye+Dt,Cycle);
    WatchSoon=R.ClockEye>=Pause&&R.ClockEye<Pause+Warning;OpenEye=R.ClockEye>=Pause+Warning;
    const int Phase=OpenEye?2:WatchSoon?1:0;
    const int Pulse=WatchSoon?FMath::Clamp(int((R.ClockEye-Pause)*3.f/Warning),0,2):-1;
    if(Pulse>=0&&Pulse!=BeatIndex)Sound("Click",.65f,ESoundBus::FX,.88f+.145f*Pulse);
    BeatIndex=Pulse;
    if(Phase!=LastEye)
    {
        if(LastEye>=0)Sound(Phase==2?"Warn":"Servo",Phase==1?.57f:.38f);
        LastEye=Phase;
        if(Phase==1 && !R.Has("WatchReady"))
        {
            R.Flags.Add("WatchReady");Explain(Z("琥珀色在转动，红色亮起时留在座位上。"),3.6f);
        }
        if(Phase==0)
        {
            R.Exposure=0;Alarm=0;
            if(Beast && GetStage()!=6 && !Split()) R.LastCover=Here();
        }
    }
    if(!OpenEye)
    {
        Exposed=false;R.Exposure=0;Alarm=0;
        if(!WatchSoon&&Beast&&!Split()&&FMath::Fmod(R.ClockEye,2.f)<Dt) R.LastCover=Here();
        return;
    }
    FVector P=Here();
    bool Moved=Flat(P,LastPosition)>.35f && !Split() && GetStage()!=6;
    bool Working=(GetStage()==6||GetStage()==5);
    bool Unsafe=false;
    Exposed=false;
    if(Normal)
    {
        Exposed=!Working;
        Unsafe=!Working&&Moved;
    }
    if(Remote)
    {
        // Surface camera watches the paperwork, not the robot's low route.
        Unsafe=Number(Story,"DocumentPhase")==1 && R.ClockEye>Pause+Warning+2.1f;
    }
    if(Beast)
    {
        TArray<FVector> Watchers;
        if(Current==EShift::Blind)
        {
            if(!(R.Bits&1))Watchers.Add({-250,66,148});
            if(!(R.Bits&2))Watchers.Add({-753,114,154});
            if(!(R.Bits&4))Watchers.Add({-675,440,145});
        }
        else Watchers={{-118,96,160},{-119,298,259},{752,273,190},{-5,-555,171}};
        FCollisionQueryParams Q(SCENE_QUERY_STAT(ShiftSight),false,Walker);
        Q.AddIgnoredActor(Bot);Q.AddIgnoredActor(Set);
        for(auto W:Watchers)
        {
            if(Flat(W,P)>970)continue;
            // The office BP keeps all collision on this shared plane.
            FHitResult Hit;
            if(!GetWorld()->LineTraceSingleByChannel(Hit,W,P+FVector(0,0,28),ECC_Visibility,Q)||Hit.Distance>=FVector::Distance(W,P)-18)
            {Exposed=true;break;}
        }
        Unsafe=Moved&&Exposed;
        if(!Exposed&&Moved)R.LastCover=P;
    }
    if(Unsafe)
    {
        R.Exposure+=Dt;
        if(R.Exposure<.23f)Alarm=.18f;
    }
    else R.Exposure=FMath::Max(0.f,R.Exposure-Dt*2.35f);
    float Grace=FMath::Max(.72f,T->Grace*.39f)*(R.AlarmFree?1.28f:1.f)*(Settings->Assist?1.83f:1.f)*(Beast?.71f:1.f);
    Alarm=FMath::Clamp(R.Exposure/Grace,0.f,1.f);
    if(Alarm>=1)CaughtMoving();
}
void AShiftDirector::CaughtMoving()
{
    R.ClockEye=0;R.Exposure=0;Alarm=0;R.Attempts++;Sound("Warn");
    if(R.AlarmFree)
    {
        R.AlarmFree=false; Explain(Z("第一次只警告。灯熄灭后再行动。"),4);
        Say(Z("周组长"),Z("我替你挡了一次。看镜头的灯，它转过来之前会先响。"));
        RequestSave();return;
    }
    if(!R.Has("FirstSanction"))
    {
        R.Focus=FMath::Max(0,R.Focus-Tuning()->Alarm);R.Flags.Add("FirstSanction");Sanity=R.Focus;
    }
    if(Current==EShift::Lane||GetStage()==6){Explain(Z("盖章台亮起黄色待办。下一份签收后会消掉。"));WriteFlag(Story,"Pending",true);return;}
    if(GetStage()==0||GetStage()==7)
    {
        FVector Safe=R.LastCover;
        if(Current<EShift::Pocket)Safe=R.Stand;
        if(!Safe.IsNearlyZero()){Veil=.54f;WalkTarget(Safe,PC->GetControlRotation());}
    }
    Explain(Z("退到上一个遮挡处，已经做过的事情仍然有效。"),3.4f);RequestSave();
}
void AShiftDirector::Advance(float Dt)
{
    if(Current==EShift::Interview)
    {
        const float T=Sequence->GetCurrentTime().AsSeconds();
        if(!R.Passed && T>1.739f && T<4.7f)
        {
            WaitingBadge=true; Open(EPage::Play);PrintDebug(TEXT("Awaiting handoff"));return;
        }
        if(!Sequence->IsPlaying() && R.Time>1.1f)
        {
            if(!R.Passed){R.Passed=true;Claim("Pass");}
            FinishIntro(false);Shift(EShift::Chair);
        }
        return;
    }
    if(Current==EShift::Answer&&R.Reply){AnswerBeat(Dt);return;}
    if(Cinematic()){EndBeat(Dt);return;}
    if(Memory()){StudyTime(Dt);return;}
    if(R.SceneAction>=0){TouchTime(Dt);return;}
    if(DirectorDoor)Put(DirectorDoor,"DoorReadyAt",1.e7);
    const int Stage=GetStage();
    if(Current==EShift::Chair&&Stage==6)
    {
        Shift(EShift::Pocket);
        return;
    }
    if(Current==EShift::Pocket)
    {
        if(Flag(Deploy,"RobotCarried")&&!R.Has("Palm")){R.Flags.AddUnique("Palm");RequestSave(.65f);}
        if(Stage==5&&Flag(Story,"SplitOpen"))
        {
            OpenChapter(1);return;
        }
    }
    if(Stage!=PrevStage&&(Stage==6||Stage==7))RequestSave(.52f);
    if((Stage==7||Stage==0)&&(Here().Z<10||Here().Z>233||FMath::Abs(Here().X)>875||FMath::Abs(Here().Y)>734))
        WalkTarget(FVector(744,390,92),FRotator(-17,147,0));
    if((Stage==7||Stage==6||Stage==0)&&!Flag(Deploy,"RobotCarryBusy")&&!QueuedSave)RequestSave(13.8f);
    ProvideTargets();
}
#undef Z
