#include "ShiftDirector.h"
#include "ShiftOffice.h"
#include "ShiftScenery.h"
#include "GameFramework/PlayerController.h"
#include "Camera/CameraActor.h"
#include "Camera/CameraComponent.h"
#include "GameFramework/PawnMovementComponent.h"
#include "Components/SceneComponent.h"
#include "Components/PrimitiveComponent.h"
#include "Components/SkeletalMeshComponent.h"
#include "Animation/AnimationAsset.h"
#include "Kismet/GameplayStatics.h"

using namespace OfficeBP;
#define Z(S) FString(TEXT(S))
#include "ShiftPaths.h"
using namespace OfficePaths;
void AShiftDirector::PlaceBot(bool Floor)
{
    Bot->DetachFromActor(FDetachmentTransformRules::KeepWorldTransform);
    Bot->SetActorEnableCollision(Floor);
    WriteFlag(Bot,"DriveEnabled",false);
    WriteFlag(Deploy,"RobotCarried",false);
    WriteFlag(Deploy,"RobotNeedsFloor",!Floor);
    WriteFlag(Deploy,"RobotEndingNow",false);
    WriteFlag(Deploy,"RobotCarryBusy",false);
    Put(Deploy,"RobotHandPhase",0);
    WriteFlag(Deploy,"RobotPickedOnce",true);
    if(Floor)
    {
        FVector At=R.ReturnPoint;
        if(At.IsNearlyZero())At=FVector(729,533,3.52);
        At.Z=3.52;
        Bot->SetActorLocationAndRotation(At,FRotator(0,90,0),false,nullptr,ETeleportType::TeleportPhysics);
        Put(Bot,"DriveHeading",90);WriteFlag(Bot,"CameraAcquired",false);
        WriteFlag(Deploy,"HasBooted",true);
    }
}
void AShiftDirector::BotTick(float Dt)
{
    if(Current==EShift::Lane)TuneReceiver(Dt);
    if(R.Holder>=0){RescueTick(Dt);return;}
    if(!Split()){Seen=0;Danger=-1;return;}
    FVector At=BotPos();
    if(Current==EShift::Pilot)
    {
        if(Flat(At,{729,287,0})<70 || (At.Y<305 && At.X<715))
        {
            FocusHold+=Dt;
            if(FocusHold>.5f){FocusHold=0;Shift(EShift::Lane);}
        }
        else FocusHold=0;
    }
    if(Current==EShift::Lane)
    {
        if(Flag(Story,"CollisionTriggered")&&!R.Has("Urgent"))
        {
            R.Flags.Add("Urgent");Sound("Warn",.42f);Explain(Z("左边的申请写着自愿离职。看看右边的字。"),4.7f);
        }
        if(Flag(Story,"MemoRead"))
        {
            R.Memo=true;R.Booted=true;
            if(!R.HeardNote)
            {
                R.HeardNote=true;RequestSave();
                if(NextSpool()>=0)Explain(Z("黄纸已经收好。分机里还留着她被剪掉的原话。"),5.f);
            }
            if(NextSpool()<0 && Playback<=.01f)Shift(EShift::Archive);
        }
    }
    if(Current==EShift::Archive && R.Time>1.4f && R.Memo && !R.Has("Noted"))
    {
        R.Flags.Add("Noted");Explain(Z("便签已存入记录。按 E 离座，去找窗边的档案。"),5.f);RequestSave();
    }
    Danger=-1;
    if(Current==EShift::Pilot)return;
    for(int i=0;i<Roster;++i)
    {
        if(R.RescueFlags&(1<<i))continue;
        if(Flat(At,FloorMarks[i])>68.f)continue;
        FVector From=Lookouts[i]+FVector(0,0,120);
        if(FVector::DotProduct((At-Lookouts[i]).GetSafeNormal2D(),(FloorMarks[i]-Lookouts[i]).GetSafeNormal2D())<.32)continue;
        FCollisionQueryParams Query(SCENE_QUERY_STAT(OfficeNotice),false,Bot);
        Query.AddIgnoredActor(Walker); Query.AddIgnoredActor(Set);
        FHitResult Obstruction;
        if(GetWorld()->LineTraceSingleByChannel(Obstruction,From,At+FVector(0,0,4),ECC_Visibility,Query) &&
            Obstruction.Distance<FVector::Dist(From,At)-15 && IsValid(Obstruction.GetActor()) && !Obstruction.GetActor()->ActorHasTag("DualChairTarget") &&
            !Obstruction.GetActor()->ActorHasTag("OccupiedChair"))continue;
        Danger=i;break;
    }
    Seen=(Danger<0?0.f:Seen+Dt);
    if(Danger>=0 && Seen>FMath::Max(.7f,Tuning()->Notice)*(Settings->Assist?1.8f:1.f))
    {
        RecoverBot(Danger);return;
    }
    if(At.Z<-.5 || At.Z>34 || FMath::Abs(At.X)>857 || FMath::Abs(At.Y)>706)
    {
        R.ReturnPoint=LastBot.Z>1&&LastBot.Z<7?LastBot:FVector(729,533,3.52);
        PlaceBot(true);SetDual(false);Explain(Z("小车回到最后一处平地。按 F 重新连接。"));
    }
    else LastBot=At;
}
void AShiftDirector::RecoverBot(int32 Holder)
{
    if(Holder<0||Holder>=Roster)return;
    bool Resume=R.RobotState==2;
    R.Holder=Holder;Seen=0;Danger=-1;
    if(Resume)
    {
        PlaceBot(false);
        Bot->SetActorLocationAndRotation(DisplaySpot[Holder],FRotator(0,Holder==0?-90:180,0),false,nullptr,ETeleportType::TeleportPhysics);
        return;
    }
    R.RobotState=1;R.RescueTime=0;R.Recover=0;Capturing=true;Motion.Reset();
    R.ReturnPoint=BotPos();
    R.Robot=R.ReturnPoint; // pickup begins at exactly the real pawn
    WriteFlag(Bot,"DriveEnabled",false);
    WriteFlag(Deploy,"RobotNeedsFloor",true);
    Bot->SetActorEnableCollision(false);
    StopWalking();
    for(FName K: {FName("HoldingW"),FName("HoldingA"),FName("HoldingS"),FName("HoldingD")})WriteFlag(Bot,K,false);
    Sound("Click");
    switch(Holder)
    {
        case 0:Say(Z("小满"),Z("谁的小玩偶呀？走，给你一颗糖。"));break;
        case 1:Say(Z("余姨"),Z("哎，这么小，当心被扫走。先放我车上。"));break;
        case 2:Say(Z("严主管"),Z("巡检的时候可不能看到这个。和废稿一起处理。"));break;
    }
    Store();PrintDebug(TEXT("Lift"));
}
void AShiftDirector::RescueTick(float Dt)
{
    if(R.Holder<0||R.Holder>=Roster)return;
    int I=R.Holder;
    R.RescueTime+=Dt;
    if(R.RobotState==1)
    {
        WriteFlag(Bot,"DriveEnabled",false);
        if(!Capturing)
        {
            Capturing=true;
            R.RescueTime=0;
            Bot->SetActorEnableCollision(false);
        }
        // The worker sees the trip through the robot's own eye. The same carry
        // curve positions the performer's palms in both streamed levels.
        if(auto* Lens=ReadObject<AActor>(Bot,"RouteCamera"))
        {
            if(PC->GetViewTarget()!=Lens)PC->SetViewTarget(Lens);
            FVector View=BotPos()+FVector(0,0,3.7);
            FVector Aim=(DisplaySpot[I]-BotPos()).GetSafeNormal2D();
            Lens->SetActorLocationAndRotation(View+Aim*5.6,FRotator(-14,Aim.Rotation().Yaw,0));
        }
        if(R.RescueTime>CarrySeconds(I))
        {
            Capturing=false;R.RobotState=2;R.RescueTime=0;
            Bot->SetActorLocationAndRotation(DisplaySpot[I],FRotator(0,I==0?-90:180,0),false,nullptr,ETeleportType::TeleportPhysics);
            WriteFlag(Deploy,"RobotNeedsFloor",true);
            if(GetStage()==5)StandUp();
            else {ReturnView();if(GetStage()==6)StandUp();}
            if(I==0) Say(Z("我"),Z("会议室的茶柜。等她转身，我就能把你接回来。"));
            if(I==1) Say(Z("余姨"),Z("厕所外面那面墙，贴着蓝布的是我的车。"));
            if(I==2) Say(Z("我"),Z("西边第一排，靠近打印室的废纸篓。碎纸还在里面。"));
            Sound(I==2?"Paper":"Latch");RequestSave(1.4f);PrintDebug(TEXT("SetDown"));
        }
        return;
    }
    if(GetStage()==5)StandUp();
    WriteFlag(Deploy,"RobotEndingNow",true);
    if(I==2 && R.RescueTime>27 && !R.Has("Overflow"))
    {
        R.Flags.Add("Overflow");
        Say(Z("余姨"),Z("碎纸机又卡了，我先给你把最下面那层抽出来了。"));
        R.Recover=FMath::Max(R.Recover,1.f);
        RequestSave();
    }
}
void AShiftDirector::ReturnBot()
{
    const int I=R.Holder;
    if(I<0||I>=Roster)return;
    if(Page!=EPage::Play)Open(EPage::Play);
    FName C[]={"Friend","Sweep","Shred"};
    Set->Times.Add("LiftedFrom",Clock);
    Set->Homes.Add("ReachOrigin",BotPos());
    Claim(C[I]);R.RescueFlags|=1<<I;R.RobotState=0;R.Holder=-1;
    R.RescueTime=0;R.Recover=0;Danger=-1;Seen=0;
    if(I==0) Say(Z("小满"),Z("那颗糖给你。她总说，今天的苦只吃今天的。"));
    if(I==1) Say(Z("余姨"),Z("这旧牌你认识？她工号没换过，职务倒换了好几回。"));
    if(I==2) Say(Z("严主管"),Z("……我只是想把那一页拿掉。别把她的名字撕了。"));
    WriteFlag(Deploy,"RobotEndingNow",false);
    WriteFlag(Deploy,"RobotNeedsFloor",false);
    WriteFlag(Deploy,"RobotCarried",false);
    WriteFlag(Deploy,"RobotPickedOnce",true);
    WriteFlag(Bot,"DriveEnabled",false);
    // A real reacquisition. Take it out by hand, then sit and lower it using E.
    Put(Deploy,"RobotHandStart",GetWorld()->GetTimeSeconds());
    Put(Deploy,"RobotHandPhase",1);
    WriteFlag(Deploy,"RobotCarryBusy",true);WriteFlag(Deploy,"RobotNeedsFloor",true);
    SetStruct(Deploy,"PickupSpot",BotPos());Bot->SetActorEnableCollision(false);
    if(auto* Hand=ReadObject<AActor>(Deploy,"DeploymentArms"))
    {
        Hand->DetachFromActor(FDetachmentTransformRules::KeepWorldTransform);
        Hand->SetActorHiddenInGame(false);
        if(auto* Skin=Hand->FindComponentByClass<USkeletalMeshComponent>())
        {
            Skin->SetVisibility(true,true);Skin->SetHiddenInGame(false,true);
            if(auto* Anim=ReadObject<UAnimationAsset>(Deploy,"ReachClip"))Skin->PlayAnimation(Anim,false);
        }
    }
    Call(Deploy,"ReachRobotHand");
    RequestSave(1.3f);
    Alert=0;
    PrintDebug(TEXT("Recovered"));
}
#undef Z


// The project hand graph solves each finger and drives the prop_grip socket.
// Retain that solution. Offset the wrist pair only, to rest above the lap,
// then clear the armrest before the last, mostly vertical lowering movement.
void AShiftDirector::PocketView(float Dt)
{
    int32 Phase=Number(Deploy,"RobotHandPhase");
    const bool AtSeat=GetStage()==6 && (Current==EShift::Pocket||Current==EShift::Lane||Current==EShift::Pilot||Current==EShift::Archive);
    auto* Seated=ReadObject<ACameraActor>(Deploy,"BootCam");
    auto* Arms=ReadObject<AActor>(Deploy,"DeploymentArms");
    const bool Standing=GetStage()==7&&Arms&&R.Holder<0&&(Phase==1||Phase==2)&&!Memory();
    auto* Body=Cast<APawn>(Walker);
    bool Bending=false;
    FVector Chest=FVector::ZeroVector;
    FRotator Incline=FRotator::ZeroRotator;
    if(Body&&Set->Times.Contains("LiftedFrom"))
    {
        const double T=Clock-Set->Times.FindRef("LiftedFrom");
        const FVector Rest=Body->GetPawnViewLocation();
        const FVector Spot=Set->Homes.FindRef("ReachOrigin");
        // Crouch for the wastebasket and lean over the tea counter. Keep the
        // actual chair, cart and shoulder locations, with no teleport on pickup.
        if(Standing&&T>=0&&T<1.32&&FVector::Dist(Spot,Rest)<214.)
        {
            double Lean=FMath::SmoothStep(.01,.48,T)*(1.-FMath::SmoothStep(.72,1.32,T));
            const double Range=FVector::Dist(Rest,Spot);
            FVector Offset=Spot-Rest;
            Offset=Offset.GetSafeNormal()*FMath::Max(0.,Range-48.);
            FCollisionQueryParams Q(SCENE_QUERY_STAT(OfficeBend),false,Walker);
            Q.AddIgnoredActor(Arms);Q.AddIgnoredActor(Bot);Q.AddIgnoredActor(Deploy);Q.AddIgnoredActor(Set);
            FHitResult Obstacle;
            if(GetWorld()->SweepSingleByChannel(Obstacle,Rest,Rest+Offset,FQuat::Identity,ECC_Camera,FCollisionShape::MakeSphere(7.),Q))
                Offset=Offset.GetSafeNormal()*FMath::Max(0.,double(Obstacle.Distance)-1.);
            Chest=Rest+Offset*Lean;
            const FRotator Idle=PC->GetControlRotation();
            Incline=Idle+((Spot-Chest).Rotation()-Idle).GetNormalized()*Lean;
            SetCam(Chest,Incline,Settings->Field);
            Bending=true;
        }
        else
        {
            if(PC->GetViewTarget()==Cam&&GetStage()==7)ReturnView();
            Set->Times.Remove("LiftedFrom");
        }
    }
    if(Standing&&Flag(Deploy,"RobotCarried")&&(Bending||PC->GetViewTarget()==Walker))
    {
        // Keep the artist's prop_grip and the finger animation. The original
        // pose rested on the seated lap, so it fell out of frame while standing.
        auto* ArmMesh=Arms->FindComponentByClass<USkeletalMeshComponent>();
        auto* Manager=PC->PlayerCameraManager.Get();
        if(Manager&&ArmMesh&&ArmMesh->DoesSocketExist("prop_grip"))
        {
            const FVector Eye=Bending?Chest:Manager->GetCameraLocation();
            const FRotator Aim=Bending?Incline:Manager->GetCameraRotation();
            const double Aspect=FMath::Clamp(Panel.X/FMath::Max(1.,Panel.Y),1.2,3.);
            const double Half=FMath::Tan(FMath::DegreesToRadians(Manager->GetFOVAngle()*.5));
            const FVector Palm(36.,5.2*Half,-13.5*Half/Aspect);
            const FVector AimAt=Eye+Aim.RotateVector(Palm);
            FCollisionQueryParams Q(SCENE_QUERY_STAT(OfficeHeld),false,Walker);
            Q.AddIgnoredActor(Arms);Q.AddIgnoredActor(Bot);Q.AddIgnoredActor(Deploy);Q.AddIgnoredActor(Set);
            FHitResult Hit;
            FVector Target=AimAt;
            if(GetWorld()->SweepSingleByChannel(Hit,Eye,AimAt,FQuat::Identity,ECC_Camera,FCollisionShape::MakeSphere(6.8f),Q))
                Target=Eye+(AimAt-Eye).GetSafeNormal()*FMath::Clamp(double(Hit.Distance)-.8,17.,(AimAt-Eye).Size());
            const FVector Grip=ArmMesh->GetSocketLocation("prop_grip");
            double Age=GetWorld()->GetTimeSeconds()-Number(Deploy,"RobotHandStart");
            const double Lift=Phase==2?1.:FMath::SmoothStep(0.,1.,(Age-.57)/.47);
            const FVector Track=FMath::Lerp(GetStruct(Deploy,"PickupSpot",Grip),Target,Lift)+FVector(0,0,8.*FMath::Sin(Lift*UE_DOUBLE_PI));
            if(FVector::DistSquared(Track,Grip)<190.*190.)
                Arms->AddActorWorldOffset(Track-Grip,false,nullptr,ETeleportType::TeleportPhysics);
            // Pickups can originate on three surfaces, each with a different
            // orientation. Settle its visor in the palms before walking away.
            if(Lift>.01&&Bot)
            {
                FQuat Q1=Aim.Quaternion()*FRotator(25.,8.,0.).Quaternion();
                Bot->SetActorRotation(FMath::QInterpTo(Bot->GetActorQuat(),Q1,Dt,12.f),ETeleportType::TeleportPhysics);
            }
        }
    }
    if(!AtSeat||!Seated||!Arms||Phase<1||Phase>4||R.Holder>=0||Memory())
    {
        if(PalmView&&PC->GetViewTarget()==Cam)
        {
            if(AtSeat&&Seated) PC->SetViewTargetWithBlend(Seated,.28f,VTBlend_Cubic,0,true);
            else if(GetStage()==5)ReturnView();
        }
        PalmView=false;CarryPhase=0;CarryElapsed=0;
        return;
    }
    auto PoseEase=[](double X){return FMath::SmoothStep(0.,1.,X);};
    if(CarryPhase!=Phase)CarryElapsed=0;
    CarryPhase=Phase;
    CarryElapsed+=Dt;
    float Elapsed=FMath::Max(0.,double(GetWorld()->GetTimeSeconds())-Number(Deploy,"RobotHandStart"));
    const double Duration=1.65;
    // Scrubbing is done by the existing graph with its own 'Get Game Time'.
    // Stretch only placing the robot from this chair; global time is unchanged.
    if(Phase==3||Phase==4)Put(Deploy,"RobotHandStart",Number(Deploy,"RobotHandStart")+Dt*(1.-1./Duration));
    const auto Base=Seated->GetActorLocation();
    const auto Aim=Seated->GetActorRotation();
    const double Fov=Seated->GetCameraComponent()->FieldOfView;
    const double Weight=Phase==1?PoseEase((Elapsed-.32)/.68):1.;
    const bool Lower=Phase>=3;
    double Turn=Lower?PoseEase((Elapsed+.035)/.73):0;
    FVector Eye=Base+FVector(9,-2,-4)*Weight+FVector(7,42,-33)*Turn;
    FRotator Look=Aim;
    Look.Yaw-=6.5*Weight;
    Look.Pitch-=5.3*Weight;
    const FVector Landing=GetStruct(Deploy,"RobotReleasePoint",FVector(729,533,3.52));
    auto Ground=(Landing-FVector(Eye)).Rotation();
    Ground.Pitch+=4.;
    Look=Look+(Ground-Look).GetNormalized()*Turn;
    SetCam(Eye,Look,FMath::Lerp(Fov,81.,Weight)+7.f*Turn);
    PalmView=true;
    if(Phase==1&&!Flag(Deploy,"RobotCarried"))return;
    auto* Mesh=Arms->FindComponentByClass<USkeletalMeshComponent>();
    if(!Mesh||!Mesh->DoesSocketExist("prop_grip"))return;
    FVector Grip=Mesh->GetSocketLocation("prop_grip");
    FVector Desired=Eye+Look.RotateVector(FVector(39,2,-9));
    if(Phase<=2)
    {
        const double Lift=Phase==2?1.:PoseEase((Elapsed-.54)/.48);
        HoldStart=FMath::Lerp(GetStruct(Deploy,"PickupSpot",Grip),Desired,Lift);
        HoldStart.Z+=5.7*FMath::Sin(Lift*UE_PI);
        Desired=HoldStart;
    }
    else if(Phase==3)
    {
        double A=PoseEase(Elapsed/.72);
        if(HoldStart.IsNearlyZero())HoldStart=GetStruct(Deploy,"RobotReleaseFrom",Grip);
        Desired=FMath::Lerp(HoldStart,Landing,A);
        double Arc=FMath::Sin(A*UE_PI);
        Desired+=FVector(-9,10,22)*Arc;
    }
    else
    {
        double Release=PoseEase((Elapsed-.72)/.35);
        Desired=Landing+FVector(-6,-20,43)*Release;
    }
    if(FVector::DistSquared(Desired,Grip)<180*180)
        Arms->AddActorWorldOffset(Desired-Grip,false,nullptr,ETeleportType::TeleportPhysics);
}
