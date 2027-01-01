#include "ShiftPieces.h"
#include "ShiftCounter.h"
#include "ShiftPaths.h"
#include "Components/PointLightComponent.h"
#include "GameFramework/PlayerController.h"

using namespace OfficeSet;
namespace
{
// Walkable centre lines were recorded in the existing room. These are not
// decals. Only the next bend is used to stage the flight of a single bird.
const V Junction[]={
    {-40,278,0},{153,278,0},{319,278,0},{478,278,0},{633,278,0},{742,278,0}, // 0..5
    {-42,-57,0},{164,-57,0},{327,-57,0},{490,-57,0},{611,-57,0},{742,-57,0}, // 6..11
    {-39,511,0},{55,615,0},{284,615,0},{482,615,0},{744,614,0}, // 12..16
    {69,-163,0},{69,-308,0},{68,-495,0},{-39,-523,0}, // 17..20
    {612,-199,0},{433,-219,0},{442,-397,0},{452,-571,0}, // 21..24
    {-137,-143,0},{-276,-180,0},{-305,-264,0},{-52,209,0}, // 25..28
    {-246,211,0},{-326,180,0},{-525,168,0},{-735,151,0},{-734,344,0}, // 29..33
    {743,398,0},{748,498,0},{741,185,0},{325,352,0},{264,220,0}, // 34..38
    {-39,87,0},{-58,573,0},{-304,303,0},{-273,384,0},{-572,365,0}, // 39..43
    {609,-139,0},{-711,423,0},{192,548,0}
};
constexpr int Edges[][2]={
    {0,1},{1,2},{2,3},{3,4},{4,5},{6,7},{7,8},{8,9},{9,10},{10,11},
    {0,12},{12,40},{40,13},{13,14},{14,15},{15,16},{6,39},{39,28},{28,0},
    {5,34},{34,35},{35,16},{5,36},{36,11},{2,37},{2,38},{6,17},{17,18},{18,19},{19,20},
    {10,44},{44,21},{21,22},{22,23},{23,24},{6,25},{25,26},{26,27},
    {28,29},{29,30},{30,31},{31,32},{32,33},{33,45},{30,41},{41,42},{33,43},{14,46}
};
bool InBay(const V& A){return A.Y<-245&&A.X>-219&&A.X<353;}
bool InSuite(const V& A){return A.X<-178&&A.Y>5;}
bool InRoom(const V& A){return A.X>360&&A.Y<-152;}
int Zone(V P)
{
    if(InBay(P))return 1;
    if(InSuite(P))return 2;
    if(InRoom(P))return 3;
    if(P.X<-222&&P.Y<-206)return 4;
    return 0;
}
V Landing(V From,V Destination,int Id,bool Device)
{
    if(Device)
    {
        // At floor height the long break between the island tables is unobstructed.
        if(Id==4&&From.Y>344)return {730,306,8};
        if(FMath::Abs(From.Y-279)>39 && FMath::Abs(Destination.X-From.X)>92)
            return {From.X,279,8};
        if(FMath::Abs(Destination.X-From.X)>49)return {Destination.X,278,8};
        return Destination;
    }
    if(Zone(From)==Zone(Destination) && Flat(From,Destination)<181)return Destination;
    V Goal=Destination;
    switch(Id)
    {
        case 1:case 2:case 14:Goal=Junction[34];break;
        case 3:Goal=Junction[37];break;
        case 15:case 6:Goal=Junction[40];break;
        case 7:case 13:Goal=Junction[20];break;
        case 11:Goal=Junction[39];break;
        case 12:Goal=Junction[46];break;
        case 16:Goal=Junction[38];break;
        case 17:Goal=Junction[4];break;
        case 18:Goal=Junction[28];break;
        case 19:case 27:Goal=Junction[30];break;
        case 20:Goal=Junction[29];break;
        case 21:Goal=Junction[32];break;
        case 22:case 23:case 38:Goal=Junction[33];break;
        case 24:Goal=Junction[41];break;
        case 25:Goal=Junction[43];break;
        case 26:Goal=Junction[31];break;
        case 31:case 34:Goal=Junction[36];break;
        case 32:case 35:Goal=Junction[25];break;
        case 33:case 36:Goal=Junction[38];break;
    }
    constexpr int N=UE_ARRAY_COUNT(Junction);
    auto Closest=[](V P)
    {
        int Best=0;double Gap=BIG_NUMBER;
        for(int i=0;i<UE_ARRAY_COUNT(Junction);++i)
        {
            const double Error=Flat(P,Junction[i])+(Zone(P)!=Zone(Junction[i])?110.:0.);
            if(Error<Gap){Best=i;Gap=Error;}
        }
        return Best;
    };
    int Start=Closest(From),End=Closest(Goal);
    if(Start==End && Flat(Goal,From)<92)return Destination;
    double Cost[N];int Next[N];bool Done[N]={};
    for(int i=0;i<N;i++){Cost[i]=1.e8;Next[i]=-1;}Cost[End]=0;
    for(int i=0;i<N;i++)
    {
        int A=-1;
        for(int j=0;j<N;j++)if(!Done[j]&&(A<0||Cost[j]<Cost[A]))A=j;
        if(A<0||Start==A)break;
        Done[A]=true;
        for(const auto& Edge:Edges)
        {
            int B=Edge[0]==A?Edge[1]:Edge[1]==A?Edge[0]:-1;
            if(B<0||Done[B])continue;
            const double Distance=Cost[A]+Flat(Junction[A],Junction[B]);
            if(Distance<Cost[B]){Cost[B]=Distance;Next[B]=A;}
        }
    }
    // Do not turn back to a node that was just passed.
    if(Next[Start]>=0)
    {
        const V A=Junction[Start], B=Junction[Next[Start]];
        const auto Span=(B-A).GetSafeNormal2D();
        if(Flat(From,A)<72||V::DotProduct(From-A,Span)>0)Start=Next[Start];
        if(Flat(From,Junction[Start])<63&&Next[Start]>=0)Start=Next[Start];
    }
    return Junction[Start]+V(0,0,130);
}
bool FacingPoint(APlayerController* PC,V P)
{
    auto* CM=PC?PC->PlayerCameraManager.Get():nullptr;
    if(!CM)return false;
    V Lens=CM->GetCameraRotation().UnrotateVector(P-CM->GetCameraLocation());
    return Lens.X>0&&FMath::Abs(Lens.Y)<Lens.X*.78&&FMath::Abs(Lens.Z)<Lens.X*.36;
}
}
void AShiftDirector::ResetFocus()
{
    FocusId=PromptId=-1;FocusValid=FocusNear=false;FocusChange=0;
    PhaseAge=StillHere=Rustle=0;Beacon=0;Survey=false;
    PointerDown3D=false;ClickSubject=-1;
}
int32 AShiftDirector::MainTarget()const
{
    int First=-1;
    double Best=1.e9;
    for(const auto& T:Targets)
    {
        if(T.Id>=50)continue;
        double D=Flat(T.Bot?BotPos():Here(),T.Spot);
        if(!InRange(T))D+=180.;
        if(Current==EShift::Clearance)
        {
            const bool Witness=T.Id>=31&&T.Id<=33;
            if(T.Id>=34&&T.Id<=36)D-=150;
            if((Witness&&R.Inside)||(!Witness&&!R.Inside&&T.Id!=17))D+=50;
        }
        if(T.Id==FocusId)D-=49;
        if(D<Best){Best=D;First=T.Id;}
    }
    return First;
}
bool AShiftDirector::WatchVisible()const
{
    return (Current>=EShift::Duty&&Current<=EShift::Rework)||
      (Current>=EShift::FirstBlink&&Current<=EShift::BreakRoom)||
      Current==EShift::Blind||(Current==EShift::Lane&&Split()&&R.Holder<0);
}
bool AShiftDirector::UnsafeHand()const
{
    if(Current==EShift::Duty)return false;
    if(Current==EShift::Rework&&GetStage()==6)return false;
    if(CheckingIn()&&R.Punching>0)return false;
    return OpenEye&&(Current==EShift::BlueCopy||Current==EShift::Rework||Current==EShift::FirstBlink||
        Current==EShift::Blind||(Current>=EShift::Mouth&&Current<=EShift::BreakRoom&&Exposed));
}
bool AShiftDirector::IsSignalAction()const
{
    return FocusNear&&FocusId>=0&&!UnsafeHand()&&R.SceneAction<0&&R.RobotState!=1
        &&!(FocusId==30&&R.Holder==0&&!OfficePaths::WindowSeat(R.RescueTime)&&!Settings->Assist)
        &&!(Current==EShift::Drawer&&Flag(ArchiveDrawer,"DrawerOpen"));
}


// Start, shutter and obstruction are carried by the same world landmark in
// both views. No minimap, cutaway board, labels, or through-wall objective dots.
void AShiftDirector::Hush()
{
    FocusValid=FocusNear=Guiding=false;
    if(Set){Set->Hide("Waybill",true);Set->Hide("WaybillLow",true);}
}
void AShiftDirector::Attention(float Dt)
{
    if(!Set||!PC||!Walker||!PC->PlayerCameraManager)return;
    if(Cinematic()||Current<EShift::Drawer||Memory()||R.RobotState==1||R.SceneAction>=0||
        (GetStage()!=0&&GetStage()!=7&&!Split()))
    { Hush();return; }
    const int Which=MainTarget();
    const auto* T=Targets.FindByPredicate([&](const FShiftTarget& A){return A.Id==Which;});
    if(!T||Which<0){Hush();return;}
    const bool Small=T->Bot;
    const V P=Small?BotPos():Here();
    const bool Changed=Which!=FocusId||!FocusValid||SeenPage!=int(Current)||Survey!=R.Inside;
    if(Changed)
    {
        ResetFocus();FocusId=Which;SeenPage=int(Current);Survey=R.Inside;
        Directed=0;FocusChange=.27f;
        Rustle=Which==1?.68f:1.55f;
    }
    FocusWorld=T->Spot;
    if(Which==2)FocusWorld.Z=86;
    FocusValid=true;FocusNear=InRange(*T);
    if(Which==42)FocusNear=false;
    if(Which==4||Which==47||Which==5)FocusNear=Flat(P,FocusWorld)<35;
    V Point=FocusNear?FocusWorld:Landing(P,FocusWorld,Which,Small);
    if(Which==42)Point.Z=99;
    V Offset=Small?Set->Mount:EyeOffset();
    const V Eye=PC->PlayerCameraManager->GetCameraLocation();
    V Origin=Small?P+V(0,0,5):Here()+V(0,0,43);
    if(!FocusNear)
    {
        const double Limit=Small?74.:236.;
        if(Flat(P,Point)>Limit)Point=Origin+(Point-Origin).GetSafeNormal()*Limit;
        Point.Z=Small?10.:137.;
        if(Flat(P,Point)<35.&&Which!=42&&!Small)Point=FocusWorld;
    }
    PromptId=-1;
    const bool Arrived=FocusNear||Flat(Point,FocusWorld)<57;
    if(!Small&&!FocusNear)
    {
        if(Which!=18&&((InBay(P)&&!InBay(FocusWorld))||(!InBay(P)&&InBay(FocusWorld))) && Flat(P,{68,-247,0})<132)
        {
            PromptId=2;Point=V(69,-246,136);
            if(Doors.IsValidIndex(2))
                if(auto* Leaf=ReadObject<AActor>(Doors[2],"Subject"))
                    if(FMath::Abs(FMath::FindDeltaAngleDegrees(double(Leaf->GetRootComponent()->GetRelativeRotation().Yaw),Number(Doors[2],"ClosedYaw")))>43)
                        {PromptId=-1;Point=InBay(P)?V(68,-149,133):V(68,-375,133);}
        }
    }
    PhaseAge+=Dt;
    const double MotionRate=Small?Flat(BotPos(),LastTx):Flat(Here(),LastPosition);
    StillHere=MotionRate<.025?StillHere+Dt:0;
    const bool Asked=UIClock<AskedUntil;
    const bool NewHint=Asked&&AskedUntil-UIClock>=4.5f-Dt*1.3f;
    Rustle-=Dt;
    if(Rustle<0||NewHint)
    {
        if((!FocusNear||StillHere>5||Which==1||NewHint)&&!OpenEye&&!WatchSoon)
            CallSound(Which==1?"Drawer":Small?"Click":"Paper",Point+Offset,NewHint?.63f:Which==1?.32f:.21f,Small?1.14f:1.f);
        Rustle=8.15f;
    }
    if(!Small&&NewHint&&!Flag(Router,"LookingAround"))Directed=.68f;
    if(Directed>0&&!Small)
    {
        if(Flag(Router,"LookingAround")||Held.Contains(EKeys::LeftMouseButton))Directed=0;
        else
        {
            Directed-=Dt;
            auto Look=(Point+Offset-Eye).Rotation();Look.Pitch=FMath::Clamp(Look.Pitch,-48.,20.);Look.Roll=0;
            PC->SetControlRotation(FMath::RInterpTo(PC->GetControlRotation(),Look,Dt,7.f));
        }
    }
    FocusChange=FMath::Max(0.f,FocusChange-Dt);
    const bool Show=!Cinematic() && !WaitingBadge && !(Small&&R.Holder>=0) &&
        (!(OpenEye||WatchSoon)||Current==EShift::Lane) && !(Which==1&&Flag(ArchiveDrawer,"DrawerOpen"));
    const bool Follow=Show && !FocusNear && PhaseAge>.35f;
    const bool Chirp=Which==1||Which==2||Which==3||Which==6||Which==7||Which==15||Which==16||Which==17;
    Guiding=Follow||(Show&&FocusNear&&Chirp);
    V Aim=Point;
    if(Arrived||FocusNear)
    {
        Aim=FocusWorld+V(0,0,Small?6:14);
        if(Which==1)Aim=FocusWorld+V(7,0,3);
        if(Which==2)Aim={700,460,91};
    }
    const bool Low=Small;
    FName Name=Low?FName("WaybillLow"):FName("Waybill");
    Set->Hide(Low?FName("Waybill"):FName("WaybillLow"),true);
    if(!Set->Parts.Contains(Name))
    {
        Set->ChangeRoot(Set);
        Set->PaperBird(Name,V::ZeroVector,Low?5.36f:11.25f,0xffe09e,0xd85e33);
    }
    if(Changed || Flat(Attraction,Aim)>(Small?173:287))Attraction=Origin+V(0,0,Small?1:7);
    const V TravelDir=(Aim-Attraction).GetSafeNormal();
    // Let the wing appear above the prop first when the player has just
    // taken control. Never grow it immediately in front of the near plane.
    if(Changed&&FocusNear)Attraction=Aim;
    const V Before=Attraction;
    Attraction=FMath::VInterpConstantTo(Attraction,Aim,Dt,Small?86.f:296.f);
    const double Span=Flat(Attraction,Aim);
    bool Hidden=!Guiding||V::Dist(Attraction+Offset,Eye)<(Small?28:59);
    Set->Hide(Name,Hidden);
    if(!Hidden)
    {
        float Pace=FMath::Clamp(float(Span*.033),0.f,1.f);
        auto& Yaw=Set->Times.FindOrAdd("WaybillYaw");
        if(FMath::Abs(TravelDir.X)+FMath::Abs(TravelDir.Y)>.013&&V::Dist(Before,Attraction)>.02)
            Yaw=FMath::FixedTurn(Yaw,float(TravelDir.Rotation().Yaw),430*Dt);
        if(FocusNear)Yaw=FMath::FixedTurn(Yaw,float((Origin-Attraction).Rotation().Yaw)+24.f,240*Dt);
        const float Amplitude=Settings->Gentle?.32f:1.f;
        float H=Amplitude*(Low?.58f:1.32f)*(Wave(Clock*2.55f)+1.25f*Pace);
        const float Scale=FocusNear?.61f:Low?.98f:1.14f;
        Set->Pose(Name,Attraction+Offset+V(0,0,H),Rot(7+Pace*5,Yaw,7*Wave(Clock*1.76f)*Pace),Same(Scale));
        Set->Flap(Name,Clock*1.22f,(FocusNear?.38f:.78f)*Amplitude);
    }
    Beacon=FMath::FInterpTo(Beacon,Show&&PhaseAge>.31?1.f:0.f,Dt,8.f);
}
bool AShiftDirector::MatchClick(FVector2D Mouse,int Which)const
{
    if(Which<0||!FocusValid||!FocusNear||Which!=FocusId||!IsSignalAction()||Split())return false;
    int W,H;PC->GetViewportSize(W,H);if(W<=0||H<=0)return false;
    FVector2D Projected;
    if(!PC->ProjectWorldLocationToScreen(FocusWorld+EyeOffset(),Projected,true))return false;
    // Button is tied to the actual object. No "click anywhere" fall-through.
    const FVector2D Offset=FVector2D(Projected.X*1600./W,Projected.Y*900./H)-Mouse;
    if(FVector2D::Distance(Offset,{0,39})<26)return true;
    if(Which==1||Which==2||Which==18)return false; // use authored mesh hits for furniture
    if(Offset.Size()>39)return false;
    FVector From,Ray;
    if(!PC->DeprojectScreenPositionToWorld(Mouse.X*W/1600,Mouse.Y*H/900,From,Ray))return false;
    FCollisionQueryParams Test(SCENE_QUERY_STAT(HandTrace),false,Walker);
    Test.AddIgnoredActor(Set);
    FHitResult Block;From-=EyeOffset();
    double Len=V::DotProduct(FocusWorld-From,Ray);
    return Len>0&&!GetWorld()->LineTraceSingleByChannel(Block,From,From+Ray*FMath::Max(1.,Len-16),ECC_Visibility,Test);
}
void AShiftDirector::PointPress(bool Down)
{
    float MX,MY;int W,H;
    PC->GetViewportSize(W,H);
    if(W<=0||H<=0||!PC->GetMousePosition(MX,MY)){PointerDown3D=false;return;}
    FVector2D At(MX*1600./W,MY*900./H);
    if(Down)
    {
        PointerDown3D=MatchClick(At,FocusId);ClickSubject=FocusId;ClickOrigin=At;
        return;
    }
    const bool Click=PointerDown3D&&Page==EPage::Play&&!IsBlocked()&&!Flag(Router,"LookingAround")&&
        FVector2D::Distance(At,ClickOrigin)<7.&&ClickSubject==FocusId&&MatchClick(At,ClickSubject);
    PointerDown3D=false;
    if(Click)Interact(ClickSubject);
}
