#include "ShiftPieces.h"
#include "ShiftPaths.h"
using namespace OfficeSet;
using namespace OfficePaths;
#define Z(A) FString(TEXT(A))

namespace Witness
{
    // A cut end runs out of each uniform, wound on the thing its owner saved.
    const V Spool[3]={{676,151,108},{-110,-122,111},{318,150,108}};
    const TCHAR* Names[]={TEXT("小满"),TEXT("余姨"),TEXT("严主管")};
    const TCHAR* Titles[]={TEXT("取出糖纸里的底片"),TEXT("揭下积灰的底片"),TEXT("抽出笔里的底片")};
    const FName Proofs[]={"SweetReel","DustReel","RedReel"};
    const uint32 Hue[]={0xfa885e,0x6bd9b8,0xe54557};
}
FString AShiftDirector::WitnessGoal()const
{
    if(R.Testimony==63||R.Has("Developed"))return Z("把三根线带到八号桌");
    for(int i=0;i<3;i++)
    {
        if(R.Testimony&(8<<i))continue;
        if(R.Testimony&(1<<i))return R.Inside?FString(Witness::Titles[i]):Z("眨眼，看一看同事身后的线");
        return R.Inside?Z("眨眼，回到同事能认出你的地方"):Z("找到")+FString(Witness::Names[i]);
    }
    return Z("回到八号桌");
}

void AShiftDirector::FindWitnesses()
{
    if(R.Testimony==63||R.Has("Developed"))
    {Targets.Emplace(V(617,399,89),TEXT("把三根线绕在旧工牌上"),138,17,false);return;}
    for(int i=0;i<3;++i)
    {
        if(R.Testimony&(8<<i))continue;
        const bool Spoke=(R.Testimony&(1<<i))!=0;
        if(Spoke)Targets.Emplace(Witness::Spool[i],Witness::Titles[i],136,34+i,false);
        else Targets.Emplace(HomeBase[i]+V(0,0,i==1?153:113),Witness::Names[i],148,31+i,false);
    }
}
void AShiftDirector::TakeNegative(int32 Which)
{
    if(Current!=EShift::Clearance||R.Has("Developed"))return;
    if(Which<31||Which>36)return;
    const int i=(Which-31)%3;
    if(R.Testimony&(8<<i))return;
    if(R.Testimony&(1<<i))
    {
        if(!R.Inside){SetInnerPerception(true);Veil=.36f;Sound("Servo");ResetFocus();RequestSave();return;}
        R.Testimony|=8<<i;
        const TCHAR* Subtitle[]={TEXT("糖纸一格一格的。每格里都有个小小的她。"),
         TEXT("灰上有脚印，走出去了。桌子上还在写。"),TEXT("笔都没动，这芯里怎么还有那么长一卷？")};
        Sound("Snap",.62f);Say(Z("我"),FString(Subtitle[i]));
        Claim(Witness::Proofs[i]);
        if(R.Testimony==63){Claim("Developed");R.Flags.AddUnique("Developed");}
    }
    else
    {
        if(R.Inside){SetInnerPerception(false);Veil=.36f;Sound("Servo");ResetFocus();RequestSave();return;}
        // A new spoken interview takes precedence over nearby traversal asides.
        // Prior lines remain available in the investigation notebook.
        Lines.Reset();
        const bool Aided=(R.RescueFlags&(1<<i))!=0;
        FString Greeting[]={
         Aided?Z("喂，小玩具的主人。你也爱吃橘子糖吗？"):Z("糖给你。她压在我杯底的。边上这半颗，给她留着。"),
         Aided?Z("你从我车上拿东西的时候，别以为我没看见。"):Z("这点灰我故意没擦。踩在上面的两个人，一个是我。"),
         Aided?Z("纸篓里的碎片你见过了。担保是我推给她的。"):Z("你盯着我的笔干什么？那份担保，是我转给她的。")};
        const TCHAR* Detail[]={
         TEXT("那晚我在医院，她坐到我的位子上。嚼得可响了，电话里我都听得见。"),
         TEXT("我把小林送出会议室。再一回头，空桌上那张表，自己签上了名。"),
         TEXT("至于后面的字……笔我锁了三天。你倒是说说看，谁在写？")};
        Say(FString(Witness::Names[i]),Greeting[i],3.5f);
        Say(FString(Witness::Names[i]),FString(Detail[i]),4.8f);
        R.Testimony|=1<<i;
        Sound("Paper",.38f);
    }
    ProvideTargets();RequestSave();
}
void AShiftScenery::WitnessSpools(bool Build,float Dt)
{
    for(int i=0;i<3;++i)
    {
        FName Lock=K(TEXT("WitnessReel"),i);
        uint32 Hue=Witness::Hue[i];
        if(Build)
        {
            auto* Mount0=Root(Lock,Witness::Spool[i],Rot(0,i==1?8:i==0?47:82,0));
            // Spindle and perforated record. The film appears only once the
            // player has heard the other person's side of the conversation.
            auto Add=[&](FName Shape,V Loc,V Size,uint32 Col,Rot Angle=Rot::ZeroRotator,float Glow=.35f)
            { Piece(NAME_None,Shape,Loc,Size,Col,Angle,Mount0,Glow); };
            Add("Roll",{0,0,0},{10,10,5},Wine,Rot(90,0,0));
            for(int Sign:{-1,1})
            {
                Add("Disk",{2.6*Sign,0,0},{13,13,.7},Hue,Rot(90,0,0),.47f);
                Add("Ring",{3.*Sign,0,0},{12.45,12.45,.54},Butter,Rot(90,0,0),.78f);
                Add("Ring",{3.2*Sign,0,0},{5.9,5.9,.45},Cherry,Rot(90,0,0));
                for(int j=0;j<6;++j)
                {
                    double A=j*UE_PI/3;
                    Add("Disk",{3.*Sign,4.24*Wave(A),4.24*FMath::Cos(A)},{1.78,1.78,.46},Wine,Rot(90,0,0));
                }
                if(i==0)Add("Ruffle",{0,9.*Sign,0},{7,7.9,6.5},Rose,Rot(0,37*Sign,0));
            }
            if(i==1)
            {
                Add("Frame",{-2,0,-10},{1.2,11.4,9.4},0xefd5a7);
                Add("Frame",{-1.3,2,-9.6},{.5,4,5.6},Marine);
                for(int j=0;j<3;++j)Add("Frame",{-1.3,-2.4,-8.-j*1.25},{.51,2.8,.55},Cherry);
            }
            if(i==2)
            {
                Add("Roll",{3.9,0,-1},{1.55,1.55,20},0x8d1936,Rot(0,0,-39));
                Add("Roll",{3.9,5.94,6.34},{1.7,1.7,5},0xffbd6f,Rot(0,0,-39));
            }
            for(int j=0;j<6;++j)
            {
                Add("Loaf",{0,-5,1.-j*2.8},{5.2,.35,3.1},0x461d41,Rot(0,0,j*1.8));
                Add("Frame",{0,-5.2,1.-j*2.8},{3.9,.16,2.1},Hue);
            }
            const V End=HomeBase[i]+V(i==1?9:-14,0,i==1?119:94);
            const V Start=Witness::Spool[i];
            FName FilmLine=K(TEXT("WitnessFilament"),i);
            Flex(FilmLine,{Start,Start+V(0,-5,5),FMath::Lerp(Start,End,.57)+V(3,2,-7),End},.66f,Hue,.73f,.18f);
            Hide(FilmLine,true);Hide(Lock,true);
            continue;
        }
        bool Want=Dir->Current==EShift::Clearance&&(Dir->R.Testimony&(1<<i))&&!(Dir->R.Testimony&(8<<i));
        float& Gain=Times.FindOrAdd(Lock);
        Gain=FMath::Clamp(Gain+(Want?1.65f:-2.5f)*Dt,0.f,1.f);
        Hide(K(TEXT("WitnessFilament"),i),Gain<=.04f);
        Hide(Lock,Gain<=.001f);
        if(Gain<=.001f)continue;
        float T=Dir->Clock+i,Show=Smooth(Gain);
        Pose(Lock,V(0,0,2.7*Wave(T*2)-10*(1-Show)),Rot(9*Wave(T*.87f),17*Wave(T),28*Wave(T*.9f)),Same(.05+Show*1.43));
    }
}
#undef Z
