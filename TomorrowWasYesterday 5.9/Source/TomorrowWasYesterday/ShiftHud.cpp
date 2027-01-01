#include "ShiftDraw.h"
#include "ShiftMenuLayout.h"
#include "ShiftGlance.h"
#include "ShiftOffice.h"
#include "ShiftCounter.h"
#include "ShiftPaths.h"
#include "ShiftScenery.h"
#include "ShiftPuzzle.h"
#include "GameFramework/PlayerController.h"
#include "Camera/PlayerCameraManager.h"
#include "LevelSequencePlayer.h"
#include "Components/SceneComponent.h"
using namespace OfficeBP;
#define Z(A) FString(TEXT(A))
FString AShiftDirector::Task()const
{
    if(WaitingBadge)return Z("接过工牌");
    if(R.RobotState==1)return {};
    if(R.Holder>=0)
    {
        if(R.Holder==0)return Near({446,-643,0},134)?Z("等小满望向窗外，取回小车"):Z("沿着纸燕子去会议室窗边");
        if(R.Holder==1)return R.Has("ClipKey")?Z("从布袋里取出小车"):Z("拉开清洁车上的铜扣");
        if(!R.Has("FusePulled"))return Z("拔掉纸篓旁的电源");
        return R.Has("BagLifted")||R.Has("Overflow")?Z("伸手接回小车"):Z("提起碎纸袋");
    }
    if(OpenEye&&UnsafeHand())return Z("停住，等它转过去");
    if(Flag(Deploy,"RobotCarried")&&GetStage()==7)return Z("带它回到八号椅");
    if(GetStage()==11)return Z("从座位起身");
    if(GetStage()==6&&(Current==EShift::BlueCopy||Current==EShift::Archive))return Z("离开座位");
    switch(Current)
    {
        case EShift::Drawer:return Z("拉开最上面的抽屉");
        case EShift::Chair:return Z("坐到八号工位");
        case EShift::Trial:case EShift::Duty:
            if(GetStage()!=6)return Z("回到八号椅");
            if(Current==EShift::Duty&&R.Work>0)return Z("等它背过身");
            return Number(Story,"DocumentPhase")==1?Z("盖在纸上的圆圈里"):Z("从左边取一张纸");
        case EShift::BlueCopy:return Z("去对面那一排取蓝色底联");
        case EShift::Rework:return Z("带底联回到自己的座位");
        case EShift::Pocket:
            if(GetStage()!=6)return Z("回八号工位坐下");
            return Flag(Deploy,"RobotCarried")?Z("把小车放到地上"):Z("拿起桌边的小车");
        case EShift::Pilot:case EShift::Lane:
            if(!Split())return GetStage()==6?Z("接通小车"):Z("回八号工位坐下");
            if(Current==EShift::Pilot)return Z("往椅脚外的亮环开");
            return NextSpool()<0?Z("去主管门下看折起的黄纸"):Z("在亮起的分机前停半秒");
        case EShift::Archive:return Split()?Z("离开工位"):Z("翻看窗边蓝色档案柜");
        case EShift::Dispatch:return Z("查看打印机的出纸口");
        case EShift::FirstBlink:return Z("等挂毯闭上眼睛，拉下流苏");
        case EShift::Mouth:return Z("把底联交给窗边的嘴");
        case EShift::Duct:return Z("跟着管线，去打印室接住退件");
        case EShift::Bands:return Z("松开八号椅的束带");
        case EShift::BreakRoom:return CheckingIn()?ClockTask():Z("去窗边拿那半张工资单");
        case EShift::Index:return Z("把工资单放在人事桌上");
        case EShift::Clearance:return WitnessGoal();
        case EShift::Door:return Here().X<-175?Z("把原件递到桌前"):Z("去主管办公室");
        case EShift::Blind:return Z("等镜头闭眼，把它转开");
        case EShift::Reverse:return Z("扳下窗边的退件杆");
        case EShift::Untie:return R.Has("Uplink")?Z("解开牵着姐姐的线"):Z("把小车接入桌底的电缆");
        case EShift::Answer:return Z("把纸燕子递给姐姐");
        default:return {};
    }
}
FString AShiftDirector::Tips()const{return Task();}
void FShiftDraw::Hud(){QuietHud();}
void AShiftDirector::Paint(FShiftDraw& D)
{
    if(!Init)return;
    if(Page==EPage::Main)D.Logo();
    else if(Page==EPage::Chapters||Page==EPage::Options||Page==EPage::Pause||Page==EPage::Confirm)
    {
        if(((Page==EPage::Chapters||Page==EPage::Options)&&Parent==EPage::Main)||
            (Page==EPage::Confirm&&QuestionBack==EPage::Main))D.City(UIClock);
        D.Box(0,0,1600,900,0x15233a,.63f);
        if(Page==EPage::Chapters)
        {
            D.Deck(332,61,936,763,Z("章节选择"));
            D.Word(Z("从哪一章开始？"),384,139,40,0x233e49,0,true);
            for(int i=0;i<6;i++)
            {
                FString N=FString::Printf(TEXT("0%d       %s"),i+1,*ChapterName(i+1));
                const auto B=ShiftMenu::Bounds(Page,i);
                D.Button(i,N,B.X,B.Y,B.W,B.H,Cursor==i);
            }
            const auto ReturnBox=ShiftMenu::Bounds(Page,98);
            D.Button(98,Z("返回"),ReturnBox.X,ReturnBox.Y,ReturnBox.W,ReturnBox.H,Cursor==98);
            D.Word(Z("第一章从双视角开始。选章体验不覆盖主线存档。"),390,760,19,0x5d605a);
        }
        else if(Page==EPage::Options)D.Settings();
        else if(Page==EPage::Pause)
        {
            D.Deck(520,99,560,700,ChapterPreview?Z("选章体验     /     P"):Z("暂时离岗     /     P"));
            D.Word(Title(),800,192,37,0x203744,1,true,1,490);
            const TCHAR* P[]={TEXT("继续游戏"),TEXT("章节选择"),TEXT("回到最近检查点"),TEXT("设置"),
                ChapterPreview?TEXT("结束体验并返回标题页"):TEXT("保存并返回标题页"),TEXT("退出游戏")};
            for(int i=0;i<ShiftMenu::Count(Page);i++)
            {
                const auto B=ShiftMenu::Bounds(Page,i);
                D.Button(i,P[i],B.X,B.Y,B.W,B.H,Cursor==i,ShiftMenu::Enabled(Page,i,HasFile()));
            }
            D.Word(FString::Printf(TEXT("第 %d 章     /     06"),R.Chapter),800,732,20,0x7c5144,1);
        }
        else
        {
            D.Deck(447,274,706,339,Z("需要确认"));
            D.Copy(Question,497,377,611,42,27,0x233d4a);
            const auto No=ShiftMenu::Bounds(Page,0),Yes=ShiftMenu::Bounds(Page,1);
            D.Button(0,Z("取消"),No.X,No.Y,No.W,No.H,Cursor==0);
            D.Button(1,Z("确认"),Yes.X,Yes.Y,Yes.W,Yes.H,Cursor==1,true,true);
        }
    }
    else if(Page==EPage::Journal){D.Box(0,0,1600,900,0x132338,.59f);D.Journal();}
    else if(Page==EPage::Inspect && Margins::Leaf(*this)>=0)Margins::Draw(*this,D);
    else if(Page==EPage::Inspect)
    {
        D.Box(0,0,1600,900,0x132338,.59f);D.Deck(325,157,950,585,PopupTag);
        D.Word(PopupTitle,389,257,41,0x233e49,0,true,1,821);
        D.Copy(PopupText,389,354,750,47,25,0x39444f);
        if(InspectKey=="Initial")D.Bird(1095,478,1.4,.5,0xe3ac67,0x925048);
        D.Button(0,Z("收好    /    E"),942,632,265,61,true);
        D.Word(Z("Tab    查看调查记录"),389,651,20,0x8e604b);
    }
    else if(Current==EShift::Envelope)D.Phone();
    else if(Current==EShift::Credits)
    {
        // Give the birds room to fly on. Keep the existing page durations
        // and button hit rectangle, and settle the matte before the type.
        const double U=R.Time;
        const float Shade=FMath::SmoothStep(0.f,.84f,float(U));
        const float Title=FMath::SmoothStep(.15f,.96f,float(U));
        D.Box(0,0,1600,49,0x111b2a,1.f-Shade);
        D.Box(0,853,1600,47,0x111b2a,1.f-Shade);
        D.Box(0,0,1600,900,0x132a3f,.64f*Shade);
        D.Word(Z("实习生007"),800,135,79,0xffedd3,1,true,Title);
        D.Word(Z("I N T E R N       0 0 7"),800,269,17,0xf0bc88,1,true,Title);
        D.Rule(565,333,1035,333,0xfacc92,1.7f,Title);
        const TCHAR* Credits[][4]={{TEXT("原作与美术方向"),TEXT("《实习生007》创作团队"),TEXT("场景与角色原型"),TEXT("原办公室工程及角色资产")},{TEXT("叙事、程序与技术美术协作"),TEXT("OpenAI Codex"),TEXT("原创器乐与环境声"),TEXT("OpenAI Sound")},{TEXT("使用工具"),TEXT("Unreal Engine 5.9     /     Blender"),TEXT("献给"),TEXT("每个没来得及下班的人")}};
        int K=FMath::Clamp(int(U/6.4f),0,2);
        const float InPage=float(U-K*6.4f);
        const float Copy=(K?FMath::SmoothStep(0.f,.32f,InPage):Title)
            *(K<2?1.f-FMath::SmoothStep(6.08f,6.4f,InPage):1.f);
        for(int i=0;i<4;i++)D.Word(Credits[K][i],800,396+i*62,i%2?31:21,i%2?0xffefd6:0xffbd88,1,i%2!=0,Copy);
        D.Button(0,Z("返回标题页"),660,760,280,63,true,true,false,.86f*Shade);
    }
    else
    {
        if(Current==EShift::Pocket&&R.Time<.36f)DissolveScenery(D,false);
        if(Memory())StudyPaint(D);
        else D.Hud();
        // Let the paper stock of the signed letter resolve into the bright
        // meeting table while the first two lighting/pose frames settle.
        if(Current==EShift::Interview&&R.Time<.49f&&!R.Passed&&!WaitingBadge)
        {
            const float A=1.f-FMath::SmoothStep(.09f,.49f,R.Time);
            D.Box(0,0,1600,900,0xe7c89f,A);
            D.Haze(1000,598,1212,827,.45f*A,0xffebc3);
        }
        if(Current==EShift::Flight || Current==EShift::Recognition || R.Has("Disengaging"))
        {
            D.Box(0,0,1600,49,0x111b2a); D.Box(0,853,1600,47,0x111b2a);
        }
    }
    if(Alert>0 && !Toast.IsEmpty() && (Page!=EPage::Play||Toast.Contains(Z("存档写入失败"))))
        D.Line(Toast,800,86,22,FMath::Min(1.f,Alert*4),1230);
    if(Veil>0||Opaque>0)
    {
        float A=FMath::Max(Opaque,Veil);
        if(Settings->Gentle)D.Box(0,0,1600,900,0x1a263e,A*.85f);
        else
        {
            D.Box(0,0,1600,455*A,0x1d2335);D.Box(0,900-455*A,1600,455*A,0x1d2335);
        }
    }
}
#undef Z
