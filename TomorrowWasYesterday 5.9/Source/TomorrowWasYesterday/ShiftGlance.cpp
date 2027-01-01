#include "ShiftGlance.h"
#include "ShiftAlbum.h"
#include "ShiftDraw.h"
#include "Camera/CameraComponent.h"

#define W(t) FString(TEXT(t))
namespace OfficePress {void SheetFinish(AShiftScenery&,bool);}
namespace Margins
{
constexpr int Folio=760;
void Objects(AShiftScenery& S,int Kind,bool Start,float Phase,float Clock);
int KindOf(FName Key)
{
    const FName Keys[]={"Pot","Notes","Late","Tape","Fish","PrintInk","ClockIn","Shelves","Loose"};
    for(int i=0;i<UE_ARRAY_COUNT(Keys);i++)if(Key==Keys[i])return i;
    return -1;
}
int Leaf(const AShiftDirector& G){return KindOf(G.InspectKey);}
bool Revisitable(const AShiftDirector& G,FName Key)
{
    // The journal is also available in the middle of puzzles. Never take over a
    // live study's scenery root or push the player's head out of a seated pose.
    return KindOf(Key)>=0 && G.R.Know(Key) && G.Set && G.Set->SceneKey<0 &&
        (G.GetStage()==0 || G.GetStage()==7) && !G.Split() && !G.Cinematic() &&
        !G.Memory() && G.R.RobotState!=1 && G.R.Holder<0;
}
void Revisit(AShiftDirector& G,int Row)
{
    const int Which=G.JournalPage*5+Row;
    if(G.BookTab || Row<0 || Row>4 || !G.R.Clues.IsValidIndex(Which))return;
    FName Tag=G.R.Clues[Which];
    if(!Revisitable(G,Tag))return;
    FString Heading,Caption;
    G.ClueText(Tag).Split(TEXT("|"),&Heading,&Caption);
    G.Inspect(Tag,W("旧物"),Heading,Caption);
    G.FromCasebook=true;
}
namespace
{
constexpr uint32 Ground[]={0x215975,0x934548,0xd67939,0x195862,0x3c6997,0x914840,0x1b596b,0x324467,0x194459};
constexpr uint32 Depth[]={0x133852,0x582d43,0x713b44,0x19394c,0x303b69,0x643747,0x213d63,0x232943,0x21364a};
void Underlay(AShiftScenery& S,int Page)
{
    Print B;
    const uint32 Pad=Ground[Page],Back=Depth[Page];
    B.Family=5;B.Block({0,0,-43},{5200,5200,27},0xb26343);
    B.Soft({0,0,-18},{672,938,24},47,Back,3);
    B.Soft({0,0,-4.4},{656,924,8.8},39,Pad,3);
    // Leather stitch is in the pad's local coordinates. Soft geometric contact
    // pools keep small moving paper parts distinct from the felt below.
    for(int Sign:{-1,1})
    {
        for(int j=-20;j<=20;j++){
            B.Family=0;B.Block({Sign*310.,j*20.,.2},{1.9,8.,.6},0xecae68);
        }
        B.Pen({-161.,Sign*390.,15},{93.,Sign*270.,15},10.6,Sign==1?Ruby:Gold,Sign<0?1:0);
        B.Pen({-204.,Sign*423.,15},{90.,Sign*308.,15},10.6,Sign==1?Gold:Enamel,1);
        B.Line({123,Sign*245.,11},{184,Sign*420.,11},4.,0xede3b5);
        if(Sign>0)
        {
            // One pair of heirloom prints; on the ledger they're already inside.
            if(Page!=1)
            {
                for(int i=0;i<2;i++)
                {
                    V P(173-i*51.,Sign*(386.-58*i),13+i*5.);
                    B.Local(P,Rot(0,i?5:-11,0));
                    B.Soft({},V(126,189,3.8),3,0xffdeab);B.Flat({0,0,2.3},177,95,i==0?16:17);
                }
                B.Local({167,365,20},Rot(90,13,0));B.Clip({},10,Jade);
            }
        }
        else
        {
            // A different folded swallow for every little discovery.
            B.Local({115,-333,11},Rot(0,43+Page*4.,0));
            B.Family=3;
            const uint32 Main=Cover(Page+2),Shade=Mix(Main,Dusk,.3f);
            V Beak(73,0,13),Keel(-9,0,-8.6),Head(45,0,35),Tail(-54,0,6);
            for(int u:{-1,1})
            {
                V Joint(18,22.*u,25),Hip(-21,11.*u,12),Tip(-29,81.*u,46),Fork(-86,19.*u,19);
                B.Triangle(Head,Beak,Keel,u>0?Honey:Amber);
                B.Triangle(Head,Keel,Joint,Shade);
                B.Triangle(Joint,Keel,Hip,Main);B.Triangle(Hip,Keel,Tail,Shade);
                B.Triangle(Hip,Tail,Fork,Main);B.Triangle(Tail,Joint,Head,Biscuit);
                B.Triangle(Tail,Hip,Joint,Gold);B.Triangle(Joint,Hip,Tip,Main);
                B.Triangle(Joint,Tip,V(-1,35.*u,16),Mix(Main,Cotton,.37f));
                B.Triangle(Tip,Hip,V(-1,35.*u,16),Shade);
            }
            B.Local({160,-350,12},Rot(90,34,0));B.Clip({},13,Gold);
            B.Local({100,-288,11},Rot(90,12,0));B.Clip({},10,Amber);
        }
        B.Local({});
        B.Tube({-214.,Sign*252.,0},{-214.,Sign*252.,21},38,27,0x31304c,0,42);
        B.Tube({-214.,Sign*252.,21},{-214.,Sign*252.,34},27,26,0xce7641,4,32);
        B.Loop({-214.,Sign*252.,33},23.5,2.6,Gold,32,4);
    }
    B.Family=0;
    B.Finish(S);
}
void Open(AShiftDirector& G,int Page)
{
    auto& S=*G.Set;
    S.FoldSet();
    S.SceneKey=Folio+Page;
    S.EchoRoot=MountActor(G.GetWorld(),"Returnables",S.Studio);
    if(!S.EchoRoot){S.FoldSet();return;}
    S.ChangeRoot(S.EchoRoot);
    UMaterialInterface* M=LoadObject<UMaterialInterface>(nullptr,TEXT("/Game/NightShift/Press/M_Margins.M_Margins"));
    if(!M){S.FoldSet();return;}
#if WITH_EDITOR
    if(M->IsCompiling())M->EnsureIsComplete();
#endif
    S.InkPass=UMaterialInstanceDynamic::Create(M,S.EchoRoot);
    S.Times.Add("EarlierEye",G.GetWorld()->bIsCameraMoveableWhenPaused?1.f:0.f);
    G.GetWorld()->bIsCameraMoveableWhenPaused=true;
    OfficePress::SheetFinish(S,true);
    for(FName N:{FName("AnyFace"),FName("Towards"),FName("Revealed"),FName("ReadTime"),FName("Sensed")})S.Times.Add(N,0);
    G.DragAmount=0;
    Underlay(S,Page);Objects(S,Page,true,0,0);
    S.ChangeRoot(&S);
}
bool Showing(const AShiftDirector& G)
{
    return G.Set&&G.Set->SceneKey>=Folio&&G.Set->SceneKey<=Folio+8;
}
}
void Return(AShiftDirector& G)
{
    if(!Showing(G))return;
    auto& S=*G.Set;
    G.GetWorld()->bIsCameraMoveableWhenPaused=S.Times.FindRef("EarlierEye")>0.f;
    G.ReturnView();
    if(G.Cam)G.Cam->GetCameraComponent()->PostProcessBlendWeight=0;
    S.FoldSet();
    G.PC->PlayerCameraManager->UpdateCamera(0.f);
}
void Toggle(AShiftDirector& G)
{
    if(!Showing(G))return;
    float& Want=G.Set->Times.FindChecked("Towards");
    Want=Want<.55f?1.f:0.f;
    G.Sound(Leaf(G)==6?"Latch":"Paper",.61f);
}
bool Read(const AShiftDirector& G)
{
    return G.FromCasebook || Leaf(G)<0 || (Showing(G) && G.Set->Times.FindRef("Revealed")>.5f);
}
void Confirm(AShiftDirector& G)
{
    if(Read(G)){G.Dismiss();return;}
    if(!Showing(G))return;
    if(G.Set->Times.FindRef("Towards")<.99f)
    {
        G.Set->Times.Add("Towards",1);
        G.Sound(Leaf(G)==6?"Latch":"Paper",.56f);
    }
}
void Scrub(AShiftDirector& G,float Delta)
{
    if(!Showing(G))return;
    float& Want=G.Set->Times.FindChecked("Towards");
    Want=FMath::Clamp(Want+Delta,0.f,1.f);
}
void View(AShiftDirector& G,float Dt)
{
    int Page=Leaf(G);
    if(!G.Set||Page<0)return;
    auto& S=*G.Set;
    if(!Showing(G))Open(G,Page);
    if(!S.EchoRoot||!S.InkPass)
    {
        // A broken art dependency must not strand the investigation.
        S.FoldSet();G.Dismiss();return;
    }
    S.ChangeRoot(S.EchoRoot);
    float& Clock=S.Times.FindChecked("ReadTime");Clock+=Dt;
    int Move=int(G.Held.Contains(EKeys::D)||G.Held.Contains(EKeys::Right))-int(G.Held.Contains(EKeys::A)||G.Held.Contains(EKeys::Left));
    if(Move)Scrub(G,Move*Dt*.94f);
    float& U=S.Times.FindChecked("AnyFace");
    float Want=S.Times.FindRef("Towards");
    const float Rates[]={1.08f,.91f,.85f,1.15f,.48f,.51f,.65f,.89f,.77f};
    U=FMath::FInterpConstantTo(U,Want,Dt,Move||G.MouseHeld?3.f:Rates[Page]);
    if(U>.88&&S.Times.FindRef("Revealed")==0)
    {
        G.Sound(Page==4?"Chime":"Click",.61f,ESoundBus::FX,1.12f);
        S.Times.FindChecked("Revealed")=1;
    }
    int Count=Page==5?17:Page==6?6:Page==4?4:0;
    if(Count>0)
    {
        int Last=int(S.Times.FindChecked("Sensed"));
        int Now=FMath::FloorToInt(U*Count+.11f);
        if(Now>Last)G.Sound(Page==5?"Stamp":"Latch",.28f,ESoundBus::FX,.79f+Now*.025f);
        S.Times.FindChecked("Sensed")=Now;
    }
    Objects(S,Page,false,U,Clock);
    // Keep the printed text at a constant physical scale across viewport aspects.
    double Wide=G.Panel.X/FMath::Max(1.,G.Panel.Y);
    float A=G.Settings->Gentle?0.f:1.f;
    float Lean=1-Blend(Clock,0,.7f);
    float Across=A*(Lean*79+FMath::Clamp(float((G.Pointer.X-800)/16),-27.f,27.f));
    float Up=A*FMath::Clamp(float((G.Pointer.Y-450)/13),-21.f,21.f);
    V Aim(-44,0,Page==0?54:34);
    V Eye=Aim+V(-206+Up-A*Lean*52,Across,621.+Lean*96*A);
    double Extent=(Page==1?867.:793.)*FMath::Max(1.,Wide/1.56);
    float Fov=FMath::RadiansToDegrees(2.*FMath::Atan(.5*Extent/V::Dist(Eye,Aim)));
    Grade(S,V::ZeroVector,.37f,Clock,{.26,-.33,1},1.06f);
    G.PC->PlayerCameraManager->UnlockFOV();
    G.SetCam(S.Studio+Eye,(Aim-Eye).Rotation(),Fov);G.PC->PlayerCameraManager->UpdateCamera(0);
    S.ChangeRoot(&S);
}
void Draw(AShiftDirector& G,FShiftDraw& D)
{
    int Page=Leaf(G);
    const TCHAR* Gesture[]={TEXT("挪开杯子"),TEXT("翻开借用簿"),TEXT("揭开两只碗"),TEXT("翻到背面"),TEXT("让末班车出发"),TEXT("推过印章"),TEXT("拨动分针"),TEXT("抽出夹页"),TEXT("拉开工资条")};
    const TCHAR* Short[]={TEXT("她总给每块污渍画一圈海岸。"),TEXT("她借给同事的半天假，到今天都没还。"),TEXT("两份面，只有一只碗空了。"),TEXT("她特意空出了签字栏。"),TEXT("日出前，东堤见。"),TEXT("这张纸连一个字都没有。"),TEXT("组长把打卡时间往后挪了六分钟。"),TEXT("原件还卡在打印室。"),TEXT("账号还是 0417，姓名那一格空了。")};
    if(Page<0)return;
    bool Revealed=Showing(G)&&G.Set->Times.FindRef("Revealed")>.5f;
    float Progress=Showing(G)?G.Set->Times.FindRef("AnyFace"):0;
    bool Opened=Showing(G)&&G.Set->Times.FindRef("Towards")>.5f;
    if(!G.Guided())
    {
        D.Region(61,287,110,1038,606);
        D.Touch(61,TEXT("_"),345,804,406,53,Opened);
        if(Read(G)||G.FromCasebook)D.Touch(0,TEXT("E"),845,804,406,53);
        return;
    }
    D.Rect(45,41,398,62,12,0x111f39,.89f);
    D.Word(G.PopupTitle,72,54,28,0xffe4af,0,true,1,340);
    D.Region(61,287,110,1038,606);
    D.Rect(288,725,1024,144,16,0x121b30,.95f);
    D.Word(Revealed?FString(Short[Page]):W("向右拖动物件  /  A D  前后查看"),800,741,25,Revealed?0xffdf92:0xcfe3e9,1,true,1,945);
    D.Rule(350,791,1250,791,0x5e6c81,3);
    D.Rule(350,791,350+900*Progress,791,0xf5b966,4);
    D.Oval(350+900*Progress,791,6,6,0xffe6a3);
    D.Button(61,Opened?W("放回原位  空格"):FString(Gesture[Page])+W("  空格"),345,804,406,53,true);
    D.Button(Read(G)?0:98,G.FromCasebook?W("回调查簿  E"):Revealed?W("收进记录  E"):W("暂时放下  右键"),845,804,406,53,false);
}
}
#undef W
