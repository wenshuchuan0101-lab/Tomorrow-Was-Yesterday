#include "ShiftPieces.h"
#include "ShiftDraw.h"
using namespace OfficeSet;
#define Z(T) FString(TEXT(T))
namespace Payroll
{
    // Values are in the original plan. Physics remains on that plane in both
    // views. Camera, visible membrane and envelope sit on the inner elevation.
    const V Sockets[]={{621,388,107},{511,-115,129},{176,23,118},{270,541,111}};
    const V Shelter[]={{463,282,1.2},{468,-205,1.2},{192,276,1.2}};
    const V Hunter[]={{620,366,205},{498,-88,209},{176,11,212},{274,582,218}};
    const double Faces[]={-52.,61.,-77.,91.};
    constexpr uint32 Pale=0xffdfad,Blue=0x80ebd6;
}
bool AShiftDirector::CheckingIn()const
{
    return Current==EShift::BreakRoom&&R.PunchStage>=0&&R.PunchStage<3;
}
float AShiftDirector::AttendanceWindow()const
{
    const auto* Options0=Tuning();
    const int I=R.PunchStage;
    float Limit=I==0?Options0->Evacuate:I==1?Options0->Hide:Options0->DualAttendance;
    return FMath::Max(5.f,Limit)*(Settings->Assist?1.6f:1.f)+FMath::Min(6.f,R.Dismissals*1.65f);
}
FString AShiftDirector::ClockTask()const
{
    if(!CheckingIn())return {};
    int I=R.PunchStage;
    if(R.Punching<=0)
    {
        const TCHAR* const Line[]={TEXT("把工牌放在 08 的钟下，试着让空座签到"),TEXT("去会议室门旁，把第二张卡放进考勤钟"),TEXT("试试让一张工牌在两张桌子同时签到")};
        return FString(Line[I]);
    }
    if(R.Duplicate)return Z("退回通道。让钟给两张卡盖上同一时刻");
    if(I==2)return Z("绕到另一排工位，把副卡插到另一只钟下");
    return I==0?Z("离开琥珀色的圈，松开方向键等它打卡"):Z("穿过会议室的门，藏在墙后，松开方向键");
}
bool AShiftDirector::Protected()const
{
    if(!CheckingIn()||!Walker)return false;
    int Site=R.Duplicate?3:R.PunchStage;
    V P=Here(),From=Payroll::Hunter[Site];
    if(Site==1)
    {
        // No timer pretending the player is out of sight. Walk around the
        // partition. An open line through the door still counts as exposed.
        if(P.Y>-160 || P.X<362)return false;
        FCollisionQueryParams Q(SCENE_QUERY_STAT(ClockSight),false,Walker);
        Q.AddIgnoredActor(Set);Q.AddIgnoredActor(Bot);
        FHitResult Hit;
        V To=P+V(0,0,53);
        bool Wall=GetWorld()->LineTraceSingleByChannel(Hit,From,To,ECC_Visibility,Q)&&Hit.Distance+4<FVector::Dist(From,To);
        return Wall;
    }
    if(Site==2)return false;
    if(Site==3&&Flat(P,Payroll::Sockets[2])<151)return false;
    return Flat(P,Payroll::Sockets[Site])>(Site==3?155.:163.);
}
void AShiftDirector::DeskRoll()
{
    if(!CheckingIn())return;
    if(R.Punching<=0)
    {
        const TCHAR* const Options0[]={TEXT("放下 08 号工牌"),TEXT("放下会议卡"),TEXT("插入正卡")};
        Targets.Emplace(Payroll::Sockets[R.PunchStage],Options0[R.PunchStage],145,40);
    }
    else if(!R.Duplicate&&R.PunchStage==2)
    {
        Targets.Emplace(Payroll::Sockets[3],Z("插入副卡"),132,41);
    }
    else if(!Protected())
    {
        Targets.Emplace(Payroll::Shelter[R.PunchStage],R.PunchStage==1?Z("会议室墙后"):Z("退到圈外"),38,42);
    }
}
void AShiftDirector::SetTimecard(int Which)
{
    if(!CheckingIn()||Split()||GetStage()==6||Which==42)return;
    if(Which==41)
    {
        if(R.PunchStage!=2||R.Duplicate||R.Punching<=0)return;
        R.Duplicate=true;
        R.Punching=FMath::Min(R.Punching,AttendanceWindow()-4.5f);
        Sound("Paper");Explain(Z("副卡已到位，退到两只钟之间。"),2.1f);Store();
        return;
    }
    if(R.Punching>0)return;
    if(OpenEye||WatchSoon){Explain(Z("先等睫毛垂下，别让它看到是谁插的卡。"),2.4f);return;}
    Sound("Latch");
    R.LastCover=Here();R.Duplicate=false;R.Punching=.01f;R.Exposure=0;R.ClockEye=0;
    LastBeat=0;Charge=0;Alarm=0;Alert=0;
    Store();
}
void AShiftDirector::TimeCheck(float Dt)
{
    const int I=R.PunchStage;
    const float Delay=AttendanceWindow(),T=R.Punching+Dt;
    const float Safe=Settings->Assist?2.65f:1.75f;
    R.Punching=T;
    OpenEye=T>=Delay;
    WatchSoon=!OpenEye && T+2.7>=Delay;
    Exposed=!Protected();
    if(T>=Delay && T-Dt<Delay) Sound("Servo",.83f);
    if(T+2.7>=Delay && T+2.7-Dt<Delay) Sound("Warn",.57f);
    bool Running=Flat(Here(),LastPosition)>.31;
    if(OpenEye)
    {
        bool Wrong=Exposed || Running;
        Charge=Wrong?0:Charge+Dt;
        Alarm=Wrong?FMath::Clamp((T-Delay)/Safe,0.f,1.f):0;
        if(Charge>=.81f)
        {
            Sound("Stamp",.85f);
            R.Punching=0;R.Duplicate=false;R.Dismissals=0;R.PunchStage++;
            R.LastCover=Here();LastBeat=Clock;
            R.Exposure=Alarm=Charge=R.ClockEye=0;LastEye=-1;
            OpenEye=false;WatchSoon=false;Exposed=false;
            const FName Records[]={"PunchEight","PunchHall","PunchDouble"};
            Claim(Records[I]);
            if(I==0)Say(Z("我"),Z("我明明就站在这里。它却说我没有离过座。"));
            if(I==1)Say(Z("我"),Z("工牌在外头，我在墙后。它给姐姐算的工时，也是这样吗？"));
            if(I==2)
            {
                Say(Z("我"),Z("同一时刻，两张桌子，都是她的工号。"));
                Say(Z("余姨"),Z("去窗口领钱吧。记住，找那张只有一半的。"));
            }
            Store();return;
        }
        if(T>=Delay+Safe)
        {
            const bool Abandoned=I==2&&!R.Duplicate;
            R.Punching=0;R.Duplicate=false;Charge=0;LastBeat=0;Alarm=0;
            R.ClockEye=R.Exposure=0;LastEye=-1;
            OpenEye=false;WatchSoon=false;
            R.Attempts++;R.Dismissals++;
            Sound("Paper",.76f);
            if(!R.LastCover.IsNearlyZero()&&Flat(Here(),R.LastCover)>132)
            {
                Veil=.62f;WalkTarget(R.LastCover,(Payroll::Sockets[I]-R.LastCover-V(0,0,54)).Rotation());
            }
            Explain(Abandoned?Z("副卡还没插好。再试一次，钟给你多留了一点时间。"):
                    Running?Z("脚步声把它招来了。跑出范围就要停住。"):
                    I==1?Z("隔着门缝它还看得见。到墙后再停。"):Z("它认出了活人。再远离卡片一点。"),4.8f);
            Store();return;
        }
    }
    else {Charge=0;Alarm=0;}
}

void FShiftDraw::PunchCard()
{
    auto& G=Game;
    const auto& R=G.R;
    float T=R.Punching;
    float W=G.AttendanceWindow();
    bool Hid=G.Protected();
    uint32 Color=Hid?0x79ead0:G.OpenEye?0xff7651:0xffc077;
    if(!G.Guided())
    {
        const uint32 Safe=Hid?0xc3ebdf:G.OpenEye?0xff9d72:0xffdc9f;
        Haze(1520,81,77,69,.56f);
        Eye(1520,81,23,Hid?.04f:G.OpenEye?1.f:G.WatchSoon?.5f:.22f,Safe);
        Arc(1520,81,32,-90,-90+360*(1-FMath::Clamp(T/W,0.f,1.f)),Safe,2.36f);
        return;
    }
    Rect(1129,43,412,108,11,0x112536,.96f);
    Word(FString::Printf(TEXT("出勤核验    %d / 3"),R.PunchStage+1),1151,59,21,0xffefcd,0,true);
    Word(Hid?Z("停步，等落印"):R.PunchStage==2&&!R.Duplicate?Z("还差副卡"):R.PunchStage==1?Z("向墙后走"):Z("远离钟面"),1521,55,24,Color,2,true);
    Box(1151,112,367,8,0x405567);
    Box(1151,112,367*FMath::Min(1.f,T/W),8,Color);
    for(int j=1;j<8;j++)Box(1151+367.*j/8,112,2,8,0x142e43);
    if(G.OpenEye&&!Hid)
    {
        Rect(619,199,362,54,9,0x7e4251,.95f);
        Word(Z("它要认出你了"),800,209,24,0xffeab7,1,true);
    }
}

void AShiftScenery::Watchmaker(bool Assemble,float Dt)
{
    using namespace Payroll;
    constexpr uint32 Berry=0xa54358,Claret=0x692d51,Powder=0xe87f6d;
    auto& D=*Dir;
    const auto& R=D.R;
    if(Assemble)
    {
        // A time recorder, suspended like a heart. It has an iris instead of
        // a pivot, two alarm bells, ligaments for strings, and a punch for a foot.
        for(int I=0;I<4;I++)
        {
            FName N=K(TEXT("Pendulum"),I);
            auto* Rig=Root(N,Hunter[I],Rot(0,Faces[I],0));
            auto Place=[&](FName Name,FName Form,V Loc,V Size,uint32 Dye,Rot Tilt=Rot::ZeroRotator,float Shine=.33f)
            {Piece(Name,Form,Loc,Size,Dye,Tilt,Rig,Shine);};
            Place(NAME_None,"Bladder",{-8,0,0},{51,74,84},Berry);
            Place(NAME_None,"Roll",{3,0,0},{71,71,17},Cherry,{90,0,0});
            Place(NAME_None,"Disk",{11,0,0},{65,65,11},Butter,{90,0,0},.51f);
            Place(NAME_None,"Disk",{16,0,0},{59,59,6},0xfbd8a7,{90,0,0},.47f);
            Place(NAME_None,"Disk",{19,0,0},{44,44,4},0x6e3543,{90,0,0},.23f);
            for(int j=0;j<24;++j)
            {
                float Q=UE_PI*j/12;
                Place(NAME_None,"Loaf",{19,26*Wave(Q),26*FMath::Cos(Q)},{1.3f,j%2?.81:1.7,j%2?2.7:5.},j%6?Iron:Cherry,Rot(0,0,j*15.),.12f);
            }
            auto* Hand=Root(K(TEXT("ClockPointer"),I),{20,0,0},Rot::ZeroRotator,Rig);
            Piece(NAME_None,"Loaf",{.4,0,13.7},{1.84,2.15,32},0xc93044,Rot::ZeroRotator,Hand,.28f);
            Piece(NAME_None,"Tooth",{.4,0,31},{2.3,6.2,7.8},0xf85c4d,Rot::ZeroRotator,Hand,.49f);
            EyeRig(K(TEXT("PunchEye"),I),{22,0,0},Rot(-7,0,0),.824f,Rig);
            for(int j=-1;j<=1;j+=2)
            {
                Place(K(TEXT("Bell"),I,j+1),"Dome",{1,24.*j,34},{29,29,16},Powder,Rot(0,0,j*38));
                Place(NAME_None,"Loaf",{-2,21.*j,31},{6,6,24},Claret,Rot(0,0,j*38));
                Place(NAME_None,"Egg",{0,32.*j,46},{8,8,8},0xe2ad68);
                for(int k=0;k<4;k++)Place(NAME_None,"Petal",{-3,34.*j,11.-k*8.},{19.,8.,11.},k%2?Claret:Coral,Rot(59,8,15*j));
            }
            Flex(NAME_None,{{0,-12,33},{0,-15,45},{0,0,55},{0,15,45},{0,12,33}},2.26f,0xc85b62,.28f,0,0,Rig);
            Place(NAME_None,"Loaf",{0,0,-33},{34,43,19},Claret);
            Place(NAME_None,"Loaf",{0,0,-42},{26,33,7},0xffba80);
            FName Nest=K(TEXT("CardSlot"),I);
            auto* Foot=Root(Nest,Sockets[I],Rot(0,Faces[I],0));
            Piece(NAME_None,"Pillow",V(0,0,-9),V(31,44,21),Berry,Rot::ZeroRotator,Foot,.26f);
            for(int j=0;j<3;j++)
                Piece(NAME_None,"Loaf",V(0,0,-10.+j*5),V(24.+j*4,37.+j*4,4),j==1?Claret:Coral,Rot::ZeroRotator,Foot,.32f);
            Piece(NAME_None,"Frame",{0,0,2},{33,53,4},Butter,Rot::ZeroRotator,Foot,.34f);
            OfficePaper(K(TEXT("FirstSheet"),I),{1,0,4},Rot(0,92,0),23.6f,0xf9deb1,Foot);
            Piece(K(TEXT("PunchMark"),I),"Ring",{3,5,8},{12,12,.81},0xc2384e,Rot::ZeroRotator,Foot,.21f);
            // A tap from the desktop or a bracket into the wall anchors
            // the card slot rather than leaving its foot in midair.
            if(I==1)
            {
                Piece(NAME_None,"Loaf",{-15,-1,-14},{29,26,18},Claret,Rot::ZeroRotator,Foot,.24f);
                Piece(NAME_None,"Frame",{-19,0,-7},{9,41,52},Cherry,Rot(0,29,0),Foot,.22f);
            }
            else
            {
                Piece(NAME_None,"Roll",{0,0,-23},{17,17,22},Berry,Rot::ZeroRotator,Foot,.26f);
                Piece(NAME_None,"Disk",{0,0,77.1-Sockets[I].Z},{31,31,6},Claret,Rot::ZeroRotator,Foot,.25f);
            }
            Piece(K(TEXT("ClockStamp"),I),"Frame",V(0,0,0),V(24,33,7.3),Berry);
            for(int j=0;j<2;j++)
                Piece(K(TEXT("PunchLip"),I,j),"Rim",V::ZeroVector,V(31,37,8),j?Coral:Claret,Rot(90,0,0));
            Piece(K(TEXT("Cordon"),I),"Ring",{Sockets[I].X,Sockets[I].Y,.51},I==0?V(327,327,.56):V(311,311,.56),0xf09142,Rot::ZeroRotator,nullptr,.89f);
            GlowAt(K(TEXT("PunchLamp"),I),Hunter[I]+V(0,0,-49),0xff9262,32,140);
            for(int n=0;n<2;n++)
                Flex(K(TEXT("Chord"),I,n),{Hunter[I],Hunter[I]+V(0,0,53),V(Hunter[I].X+n*24,Hunter[I].Y,305)},5,Claret,.26f);
            Flex(K(TEXT("Piston"),I),{Hunter[I],Hunter[I]-V(0,0,40),Hunter[I]-V(0,0,53)},6.3f,Coral,.16f);
        }
        for(int I=0;I<3;I++)
        {
            auto* Mark=Root(K(TEXT("Lookout"),I),Shelter[I]);
            Piece(NAME_None,"Ring",{0,0,0},{74,74,.8},0x7ce0d4,Rot::ZeroRotator,Mark,.83f);
            for(int J=0;J<=1;++J)
            {
                Piece(NAME_None,"Loaf",{6,9.-J*18,0},{19,10,.82},Mint,Rot(0,8.-16*J,0),Mark,1.12f);
                Piece(NAME_None,"Egg",{-8,9.-J*18,0},{9,9,.9},Mint,Rot::ZeroRotator,Mark,1.12f);
            }
            Hide(K(TEXT("Lookout"),I),true);
        }
    }
    float Now=D.Clock;
    bool Checking=D.CheckingIn();
    bool Linger=D.LastBeat>0&&Now-D.LastBeat<1.6f;
    float U=R.Punching>0?R.Punching/D.AttendanceWindow():0;
    if(!Checking&&!Linger&&!Assemble&&Times.FindRef("InRoom")<=0)return;
    for(int I=0;I<4;I++)
    {
        const int Cycle=FMath::Min(2,I);
        bool Here=Checking&&R.PunchStage==Cycle;
        bool Done=Linger&&R.PunchStage==Cycle+1;
        const bool Active=Here||Done;
        bool Accepted=Done||(Here&&R.Punching>0&&(I<3||R.Duplicate));
        Hide(K(TEXT("Pendulum"),I),!Active);
        Hide(K(TEXT("CardSlot"),I),!Active);
        Hide(K(TEXT("PunchMark"),I),!Done);
        Hide(K(TEXT("FirstSheet"),I),!Accepted);
        Hide(K(TEXT("PunchLamp"),I),!Active);
        Hide(K(TEXT("Cordon"),I),!Accepted||I==1||Done||I==2&&!R.Duplicate);
        Hide(K(TEXT("ClockStamp"),I),!Active);
        Hide(K(TEXT("Piston"),I),!Active);
        for(int j=0;j<2;j++)
        {
            Hide(K(TEXT("PunchLip"),I,j),!Active);
            Hide(K(TEXT("Chord"),I,j),!Active);
        }
        if(I<3)Hide(K(TEXT("Lookout"),I),!Here||!Accepted||(I==2&&!R.Duplicate));
        if(!Active)continue;
        const V At=Hunter[I];
        const float S=Wave(.92f*Now+I);
        const V Float(9*S,5.4*Wave(.84f*Now),5.3*Wave(2*Now));
        const V Body=At+Float;
        V Gaze=D.Here()+V(0,0,55);
        float Tongue=Done?1.f-Blend(Now-D.LastBeat,0,.48f):R.Punching>0?Blend(R.Punching-D.AttendanceWindow(),.43f,.81f):0;
        const float Stress=Accepted?Blend(U,.7f,1):0;
        const float Alert=D.WatchSoon||D.OpenEye?1.f:0.f;
        V PickUp=Body-V(0,0,44);
        V End=FMath::Lerp(PickUp-V(0,0,10.),Sockets[I]+V(0,0,11),Tongue);
        double Tilt=FMath::Clamp(FMath::FindDeltaAngleDegrees(Faces[I],double((Gaze-Body).Rotation().Yaw)),-37.,37.);
        Pose(K(TEXT("Pendulum"),I),Float,Rot(-12+2*S,Tilt,5*Wave(Now)));
        Pose(K(TEXT("ClockPointer"),I),V::ZeroVector,Rot(0,0,Accepted?(Done?360.:360*FMath::Min(1.f,U)):11.*Wave(Now)));
        Pose(K(TEXT("ClockStamp"),I),End,Rot(0,Faces[I],0),V(1.+Tongue*.16,1.+Tongue*.05,1-Tongue*.24));
        Pose(K(TEXT("FirstSheet"),I),V((1-Blend(R.Punching,.01f,.47f))*23.*(!Done),0,0));
        MoveEye(K(TEXT("PunchEye"),I),D.OpenEye?1.f:D.WatchSoon?.52f:.065f,Gaze,.92f+.13f*Wave(1.8f*Now));
        for(int j=0;j<2;j++)
        {
            float Side=j?1.f:-1.f;
            auto C=K(TEXT("Chord"),I,j);
            V Start=Body+V(0.,14.*Side,14);
            Flex(C,{Start,Body+V(7*Wave(Now),23.*Side,48),V(At.X+21,At.Y+61.*Side,308)},4.8f,j?Cherry:Heel,.21f,.24f,Now*.71f+Side);
            Pose(K(TEXT("Bell"),I,2*j),V(0,0,2*Stress*Wave(25*Now)*Side),Rot(0,0,(4*Alert+Stress*14)*Wave(Now*21)*Side));
            Pose(K(TEXT("PunchLip"),I,j),End+V(0,0,6.+7*j),Rot(0,Faces[I],0),Same(.97+.12*Wave(2*Now+j)));
        }
        Flex(K(TEXT("Piston"),I),{PickUp+V(0,0,17),FMath::Lerp(PickUp,End,.46)+V(-.5,3.7*S,0),End},6.3f,Cherry,.29f,.31f,Now*1.3f);
    }
    Times.Add("InRoom",Checking||Linger?1.f:0.f);
}
#undef Z
