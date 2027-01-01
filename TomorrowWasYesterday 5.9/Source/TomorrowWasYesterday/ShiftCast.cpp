#include "ShiftPieces.h"
#include "ShiftTravelMesh.h"
#include "ShiftPaths.h"
#include "Animation/AnimSingleNodeInstance.h"
#include "Animation/AnimSequence.h"
#include "Engine/SkeletalMesh.h"
#include "Materials/MaterialInstanceDynamic.h"
using namespace OfficeSet;
using namespace OfficePaths;
namespace
{
    const TCHAR* CastID[]={TEXT("Man"),TEXT("Yu"),TEXT("Yan"),TEXT("Yao")};
    FName Character(int I,bool Shadow)
    {
        return FName(FString(CastID[I])+(Shadow?TEXT("Inner"):TEXT("Day")));
    }
    V PalmCenter(USkeletalMeshComponent* Model)
    {
        if(!Model)return V::ZeroVector;
        V P=V::ZeroVector;int N=0;
        for(const TCHAR* Name:{TEXT("hand_L"),TEXT("hand_R"),TEXT("hand.L"),TEXT("hand.R"),TEXT("middle_01_L"),TEXT("middle_01_R"),TEXT("middle.01.L"),TEXT("middle.01.R")})
        {
            if(Model->GetBoneIndex(Name)==INDEX_NONE)continue;
            P+=Model->GetSocketLocation(Name);N++;
        }
        if(N>0)return P/N+Model->GetForwardVector()*4;
        return Model->GetComponentTransform().TransformPosition({37,0,105});
    }
}
USkeletalMeshComponent* AShiftScenery::ActorBody(FName Name,const FString& Path,FVector Pos,FRotator Aim,USceneComponent* Parent)
{
    FString ObjectName=TEXT("SK_")+Path;
    bool Swallow=Path==TEXT("Apricot")||Path==TEXT("Lagoon");
    bool Registry=Path==TEXT("Registry");
    FString Prefix=Registry?TEXT("/Game/NightShift/Registry/"):Swallow?TEXT("/Game/NightShift/Flight/"):TEXT("/Game/NightShift/Cast/");
    auto* Skin=LoadObject<USkeletalMesh>(nullptr,*(Prefix+ObjectName+TEXT(".")+ObjectName));
    if(!Skin){UE_LOG(LogTemp,Error,TEXT("NightShift | Missing cast %s"),*ObjectName);return nullptr;}
    const bool Staged=Name=="LittleSister"||Name=="Promise";
    USkeletalMeshComponent* C=Staged?NewObject<UShiftTravelMesh>(Scope):NewObject<USkeletalMeshComponent>(Scope);
    C->SetSkeletalMesh(Skin);
    C->SetRelativeLocationAndRotation(Pos,Aim);
    C->SetAnimationMode(EAnimationMode::AnimationSingleNode);
    C->VisibilityBasedAnimTickOption=EVisibilityBasedAnimTickOption::AlwaysTickPoseAndRefreshBones;
    C->SetCastShadow(true);
    C->SetComponentTickEnabled(true);
    if(auto* Fabric=LoadObject<UMaterialInterface>(nullptr,Swallow?TEXT("/Game/NightShift/Flight/M_Plumage.M_Plumage"):(Scope==EchoRoot&&SceneKey>=902)?TEXT("/Game/NightShift/Six/M_PastelCast.M_PastelCast"):TEXT("/Game/NightShift/Color/M_Commuter.M_Commuter")))
    {
        bool Inner=Scope==InnerRoot;
        UMaterialInstanceDynamic* Layer=UMaterialInstanceDynamic::Create(Fabric,this);
        Layer->SetVectorParameterValue("Tint",Inner?FLinearColor(.81f,.89f,1.f):FLinearColor(.93f,.99f,1.f));
        Layer->SetScalarParameterValue("Glow",Inner?34.f:.42f);
        Layer->SetScalarParameterValue("Diffuse",Inner?.56f:.84f);
        Layer->SetScalarParameterValue("Edge",.21f);
        if(Scope==EchoRoot&&!Swallow&&!Registry)
        {
            if(SceneKey>=902&&SceneKey<=906)C->SetVisibleInRayTracing(false);
            Layer->SetVectorParameterValue("Tint",FLinearColor(1.07f,1.022f,1.09f));
            Layer->SetScalarParameterValue("Diffuse",.0007f);
            Layer->SetScalarParameterValue("Specular",.015f);
            Layer->SetScalarParameterValue("Glow",1.16f);
            Layer->SetScalarParameterValue("Edge",.14f);
        }
        if(Registry)
        {
            Layer->SetScalarParameterValue("Specular",.07f);
            Layer->SetScalarParameterValue("Glow",36.f);
            Layer->SetScalarParameterValue("Diffuse",.34f);
            Layer->SetVectorParameterValue("BounceAxis",FLinearColor(.18f,-.71f,.52f));
            Layer->SetVectorParameterValue("Tint",FLinearColor(.94f,.89f,1.f));
            C->SetBoundsScale(1.36f);
        }
        if(Swallow)
        {
            bool Seaside=Scope==EchoRoot;
            Layer->SetScalarParameterValue("WarmBird",Path==TEXT("Apricot")?1.f:0.f);
            Layer->SetScalarParameterValue("Glow",Seaside?1.07f:8.2f);
            C->SetBoundsScale(2.5f);
        }
        for(int i=0;i<C->GetNumMaterials();++i)C->SetMaterial(i,Layer);
    }
    if(!Registry&&!Swallow&&Scope==this&&Path!=TEXT("Yao")&&Path!=TEXT("Rin"))
    {
        // Day staff only. Use local portrait fill to avoid direct light
        // clipping a saturated red bun to yellow against the office windows.
        if(auto* Portrait=LoadObject<UMaterialInterface>(nullptr,TEXT("/Game/NightShift/Press/M_Atrium.M_Atrium")))
            for(int i=0;i<C->GetNumMaterials();++i)C->SetMaterial(i,Portrait);
    }
    Track(C,Name,Parent);
    if(Staged||Name=="OneAtTheTop")C->SetComponentTickEnabled(false);
    Performers.Add(Name,C);
    return C;
}
void AShiftScenery::Perform(FName Name,FName Clip,float Time,float Rate,bool Loop)
{
    USkeletalMeshComponent* Model=Performers.FindRef(Name);
    if(!Model)return;
    UAnimationAsset* Record=Clips.FindRef(Clip);
    if(!Record)
    {
        FString N=TEXT("AN_")+Clip.ToString();
        FString Prefix=(Clip=="Pressure"||Clip=="Disengage")?TEXT("/Game/NightShift/Registry/"):(Clip=="Headwind"||Clip=="Horizon")?TEXT("/Game/NightShift/Flight/"):TEXT("/Game/NightShift/Cast/");
        Record=LoadObject<UAnimSequence>(nullptr,*(Prefix+N+TEXT(".")+N));
        if(!Record)return;
        Clips.Add(Clip,Record);
    }
    auto* Staged=Cast<UShiftTravelMesh>(Model);
    if(Staged)Staged->StagePose(Clip);
    bool Change=CurrentClips.FindRef(Name)!=Clip;
    if(Change)
    {
        CurrentClips.Add(Name,Clip);
        Model->PlayAnimation(Record,Loop);
    }
    if(auto* Controller=Model->GetSingleNodeInstance())
    {
        Controller->SetPlaying(false);
        const float Length=FMath::Max(.001f,Controller->GetLength());
        const float Desired=Loop?FMath::Fmod(FMath::Max(0.f,Time)*Rate,Length):FMath::Clamp(Time*Rate,0.f,Length);
        Controller->SetPosition(Desired,false);
        if(Staged)
        {
            // The director runs after the normal component tick. Evaluate
            // immediately so the sole contacts use this frame's platform.
            Staged->TickAnimation(0.f,false);
            Staged->RefreshBoneTransforms();
        }
        else if(Name=="OneAtTheTop"||Clip=="HoldEast"||Clip=="HoldWest"||Clip=="ReachEast"||Clip=="ReachWest")
        {
            // The cords and the linked wrists must use this frame's pose.
            // In particular the outgoing bridge actors evaluate in the same
            // phase as the two office actors on the opposite side of the cut.
            Model->TickAnimation(0.f,false);
            Model->RefreshBoneTransforms();
        }
        else if(Change)Model->RefreshBoneTransforms();
    }
}
void AShiftScenery::CastOffice()
{
    bool Dark=Scope==InnerRoot;
    // Use both authored sets. Preserve the original attachment hierarchy of
    // the existing basket, its contents and the cursor targets at runtime.
    const V Plane=Dark?Mount:FVector::ZeroVector;
    for(TActorIterator<AActor> It(GetWorld());It;++It)
    {
        AActor* Existing=*It;
        if(!Existing->GetRootComponent()||Existing->GetAttachParentActor()||Existing==this)continue;
        V Local=Existing->GetActorLocation()-Plane;
        if(V::Dist(Local,V(-476,-119.27,0))<.5)
        {
            // The corner of the couch left less than the width of a capsule
            // between the upholstery and the print-room corner.
            Existing->GetRootComponent()->SetMobility(EComponentMobility::Movable);
            Existing->AddActorWorldOffset(V(-46,0,0));
        }
        if(Flat(Local,V(165,165,0))<9.0&&Local.Z>0.1&&Local.Z<28.1)
        {
            Existing->GetRootComponent()->SetMobility(EComponentMobility::Movable);
            BinParts.AddUnique(Existing);
            Homes.Add(Existing->GetFName(),Existing->GetActorLocation());
        }
    }
    for(int i=0;i<4;++i)
    {
        FName Key0=Character(i,Dark);
        const V Where=i==3?V(-462,387,0):HomeBase[i];
        float Yaw=i==1?7.f:i==3?-90.f:180.f;
        auto* Model=ActorBody(Key0,FString(CastID[i])+(Dark?TEXT("Veil"):TEXT("")),Where,Rot(0,Yaw,0));
        if(!Model)continue;
        if(i==3)
        {
            if(Dark)Boss=Model;else Finch=Model;
            Model->SetHiddenInGame(true);
        }
        if(Dark&&i!=3)
        {
            auto* Body=Performers.FindRef(Character(i,false)).Get();
            if(Body)Model->SetLeaderPoseComponent(Body);
        }
        else Perform(Key0,i==1?"Brush":"Office",i*1.12f);
    }
    if(!Dark)
    {
        for(TActorIterator<AActor> I(GetWorld());I;++I)
        {
            if(!I->ActorHasTag("DualChairTarget") || I->GetActorLocation().Z<-100)continue;
            V At=I->GetActorLocation();
            if(Flat(At,HomeBase[0])<6||Flat(At,HomeBase[2])<6||Flat(At,V(-462,387,0))<5)
            {
                if(!I->Tags.Contains("OccupiedChair"))I->Tags.Add("OccupiedChair");
                Objects.Add(*I);
                Homes.Add(I->GetFName(),I->GetActorLocation());
                I->Tags.Remove("DualChairTarget");
            }
        }
    }
    auto* Mop=Root(Dark?"BrushShadow":"BrushTool",HomeBase[1],Rot::ZeroRotator);
    Piece(NAME_None,"Roll",{0,0,69},{2.8,2.8,143},Dark?Cherry:0xb17955,Rot::ZeroRotator,Mop,.21f);
    Piece(NAME_None,"Roll",{0,0,140},{3.9,3.9,14},Marine,Rot::ZeroRotator,Mop,.21f);
    Piece(NAME_None,"Tablet",{0,0,5},{11,38,6},Dark?Cherry:Marine,Rot::ZeroRotator,Mop,.21f);
    Piece(NAME_None,"Ruffle",{0,0,1.8},{14,39,5},Dark?Coral:0x75c1bd,Rot::ZeroRotator,Mop,.21f);
    if(Dark)WitnessSpools(true);
    if(!Dark)
        UE_LOG(LogTemp,Display,TEXT("NightShift | Bound %d office performers, %d chairs reserved"),Performers.Num(),Objects.Num());
}


void AShiftScenery::AnimateStaff(float Dt)
{
    AShiftDirector& D=*Dir;auto& R=D.R;
    D.InSight=-1;
    WitnessSpools(false,Dt);
    const bool Watch=D.Split();
    const bool Seeking=R.Holder>=0;
    float& Tray=Times.FindOrAdd("WasteSlide");
    if(R.Holder==2)
        Tray=R.RobotState==2?1.f:Blend(R.RescueTime,Arrival(2)-.72f,Arrival(2)+.13f);
    else Tray=FMath::Max(0.f,Tray-Dt*.64f);
    for(AActor* Bin:BinParts)if(IsValid(Bin))
    {
        V At=Homes.FindRef(Bin->GetFName())+V(0,59*Tray,0);
        if(!Bin->GetActorLocation().Equals(At,.001f))Bin->SetActorLocation(At);
    }
    // The seated body turns to notice the robot and the swivel rolls out first.
    for(int i=0;i<3;i++)
    {
        const bool Taking=R.Holder==i;
        FName Who=Character(i,false),Dark=Character(i,true);
        auto* Model=Performers.FindRef(Who).Get();
        if(!Model)continue;
        V Home=HomeBase[i],Pos=Home;
        Rot H0(0,i==1?7.f:180.f,0),Angle=H0;
        FName Action=i==1?"Brush":"Office";
        float Film=D.Clock*(i==0?1.02f:i==1?.88f:.84f)+1.12f*i;
        bool Loop=true;
        float& Back=Times.FindOrAdd(K(TEXT("Retrace"),i));
        float& Withdraw=Times.FindOrAdd(K(TEXT("PushChair"),i));
        bool GoingBack=!Taking&&Back>0;
        const V Shelf=DisplaySpot[i],Destination=Counter[i];
        const float T=R.RescueTime,End=Arrival(i);
        V Spot=R.ReturnPoint;Spot.Z=0;
        V PickUp=Spot-(Spot-Home).GetSafeNormal2D()*40.5;
        if(i==2 && PickUp.Y<222)PickUp.X=FMath::Max(319.,PickUp.X);
        if(i==0 && PickUp.Y<224)PickUp.X=FMath::Max(690.,PickUp.X);
        Rot Down=(Spot-PickUp).GetSafeNormal2D().Rotation();
        V CarryStart=PickUp;
        if(!Taking&&!GoingBack&&D.Danger==i&&i!=1)Film=4.13f+FMath::Min(1.f,D.Seen)*.68f;
        if(Taking)
        {
            Homes.Add(Who,CarryStart);
            Back=End-4.64f+1.8f;
            if(R.RobotState==1)
            {
                if(T<1.49f&&i!=1)
                {
                    Action="Arise";Film=T;Loop=false;
                    Pos=Home+V(9*Blend(T,.76f,1.34f),0,0);
                    Angle=FMath::Lerp(H0,Down,Blend(T,1,1.65f));
                }
                else if(T<2.48f)
                {
                    float Q=Blend(T,i==1?.48f:1.49f,2.48f);
                    V Begin=Home+V(i==1?0:9,0,0);
                    Pos=FMath::Lerp(Begin,PickUp,Q);
                    Angle=FMath::Lerp(H0,Down,Blend(T,i==1?.2f:1.05f,i==1?.79f:1.82f));
                    Action="Walk";Film=Flat(Pos,Begin)/80.f;
                }
                else if(T<4.64f)
                {
                    Pos=PickUp;Angle=Down;Action="Kneel";Film=T-2.48f;Loop=false;
                }
                else if(T<End)
                {
                    float U=FMath::Clamp((T-4.64f)/(End-4.64f),0.f,1.f);
                    float Distance=0;
                    Pos=OnPath(Route(i,CarryStart),U,Distance,Angle);
                    Angle=FMath::Lerp(Down,Angle,Blend(T,4.64f,5.04f));
                    Angle=FMath::Lerp(Angle,Rot(0,Turn(i),0),Blend(T,End-.25f,End));
                    Film=Distance/80;Action="Port";
                    if(i==0&&T>5.3f&&T<6.2f && !R.Has("TeaOpened"))
                    {
                        R.Flags.Add("TeaOpened");
                        for(AActor* Leaf:D.Doors)if(Flat(Leaf->GetActorLocation(),V(578,-138,0))<24)
                        {
                            if(auto* A=ReadObject<AActor>(Leaf,"Subject"))
                            {
                                if(FMath::Abs(FMath::FindDeltaAngleDegrees(A->GetRootComponent()->GetRelativeRotation().Yaw,Number(Leaf,"ClosedYaw")))<12)
                                {Put(Leaf,"DoorReadyAt",0);Call(Leaf,"SwingDoor");}
                            }
                        }
                    }
                }
                else
                {
                    Pos=Destination;Angle=Rot(0,Turn(i),0);
                    Action=i==0?"Offer":i==1?"Stow":"Drop";Film=T-End;Loop=false;
                }
            }
            else
            {
                Pos=Destination;Angle=Rot(0,Turn(i),0);
                if(i==0)
                {
                    Action=T<1?"Aside":"Window";Film=T;Loop=T>=1.f;
                    Times.Add("GlassTurn",FMath::Fmod(T,9.f));
                    Times.Add("GlassWait",1.23f);
                    Pos+=V(35,6,0)*Blend(T,.04f,1.f);
                }
                if(i==1){Action="Breathe";Film=T;Pos+=V(-54,23,0)*Blend(T,0,.94f);}
                if(i==2){Action="Breathe";Film=T;Pos+=V(35,22,0)*Blend(T,0,.94f);Angle.Yaw+=117*Blend(T,0,1.24f);}
            }
        }
        if(GoingBack&&i==0&&Times.FindRef("GlassWait")>0.f)
        {
            float& Pause=Times.FindChecked("GlassWait");
            Pause=FMath::Max(0.f,Pause-Dt);
            float Phase=Times.FindRef("GlassTurn");
            Action="Window";Film=FMath::Lerp(Phase,9.f,Blend(Pause,1.23f,0.f));
            Pos=Destination+V(35,6,0);Angle.Yaw=-90.f+180.f*Blend(Pause,1.02f,-.12f);
        }
        else if(GoingBack)
        {
            Back=FMath::Max(0.f,Back-Dt);
            if(Back>1.8f)
            {
                float Dist=0;
                Pos=OnPath(Route(i,Homes.FindRef(Who)),(Back-1.8f)/(End-4.64f),Dist,Angle);
                const float StepAway=1-Blend(End-4.64f+1.8f-Back,0,.64f);
                Pos+=(i==0?V(35,6,0):i==1?V(-54,23,0):V(35,22,0))*StepAway;
                Angle.Yaw+=180;
                Film=100.f-Dist/80.f;Action="Walk";
            }
            else
            {
                float U=Blend(Back,1.8f,.87f);
                Pos=FMath::Lerp(Homes.FindRef(Who),Home,U);
                Angle=FMath::Lerp((Home-Homes.FindRef(Who)).Rotation(),H0,U);
                Film=Back>1.42f?1.42f:Back;
                Action=i==1?"Breathe":"Arise";Loop=false;
            }
        }
        if(i!=1)
        {
            Withdraw=FMath::FInterpTo(Withdraw,Taking?Blend(T,.79f,1.52f):GoingBack?Blend(Back,.48f,1.51f):0.f,Dt,6.f);
            for(AActor* Chair:Objects)if(IsValid(Chair))
            {
                auto Spot0=Homes.FindRef(Chair->GetFName());
                if(Flat(Spot0,Home)<8&&Chair->GetRootComponent()->Mobility==EComponentMobility::Movable)
                    Chair->SetActorLocation(Spot0+V((i==0?22:26)*Withdraw,0,0));
            }
        }
        FTransform Transform(Angle,Pos);
        Model->SetRelativeTransform(Transform);
        if(auto* Other=Performers.FindRef(Dark).Get())Other->SetRelativeTransform(Transform);
        Perform(Who,Action,Film,1,Loop);
        if(Taking&&R.RobotState==1&&D.Bot)
        {
            V Where=R.ReturnPoint;
            if(T>3.45f)
            {
                Model->TickAnimation(0,false);
                Model->RefreshBoneTransforms();
                V Between=PalmCenter(Model);
                // The socket is evaluated after the new pose rather than one frame behind.
                V Grip=(Between-Pos).Size() < 167 && Between.Z>1?Between:Transform.TransformPosition({39,0,105});
                float Released=Blend(T,End+(i==2?.58f:.61f),End+(i==2?1.34f:1.08f));
                Where=FMath::Lerp(FMath::Lerp(R.ReturnPoint,Grip,Blend(T,3.45f,3.83f)),Shelf,Released);
                if(i==2)Where.Z+=39*Wave(UE_PI*Released);
            }
            Where.Z=FMath::Max(3.52,Where.Z);
            D.Bot->SetActorLocationAndRotation(Where,Rot(0,Angle.Yaw+180,0),false,nullptr,ETeleportType::TeleportPhysics);
            if(auto* Cam=ReadObject<AActor>(D.Bot,"RouteCamera"))
            {
                // Keep the optical axis above the hands and clear of the carrier.
                float Tilt=InOut(T,3.44f,4.42f,End+.35f,End+1.38f);
                Rot Aim=Angle;Aim.Pitch=FMath::Lerp(-5.f,-11.f,Tilt);Aim.Roll=0;
                Cam->SetActorLocationAndRotation(Where+Aim.Vector()*7+V(0,0,4.45),Aim);
            }
        }
        if(!Watch&&!Seeking&&D.Current>=EShift::Chair&&D.Current<EShift::Door&&D.GetStage()!=6&&Flat(Pos,D.Here())<127)
        {
            auto* CM=D.PC->PlayerCameraManager.Get();
            V Gaze=(Pos+V(0,0,111)-LocalEye()).GetSafeNormal();
            if(CM&&V::DotProduct(Gaze,CM->GetCameraRotation().Vector())>.47)D.InSight=i;
        }
        if(i==1)
        {
            for(FName M:{FName("BrushShadow"),FName("BrushTool")})
            {
                float Phase=UE_TWO_PI*Film/9;
                Pose(M,V(32.,(Taking||GoingBack)?33:17*Wave(2*Phase),1),Rot(2*Wave(Phase),0,5*Wave(Phase*2)));
            }
        }
    }
    if(Boss&&Finch)
    {
        bool Show=D.Current>=EShift::Door;
        // She alone still has a face. In the recognition shot the lens can
        // see it break through the building's imprint for the first time.
        bool Awake=D.Current>EShift::Recognition||(D.Current==EShift::Recognition&&R.Time>3.04f);
        Boss->SetHiddenInGame(!Show||Awake);Finch->SetHiddenInGame(!Show);
        auto* Surface=Performers.FindRef("YaoDay").Get();
        if(auto* TintSkin=Cast<UMaterialInstanceDynamic>(Surface->GetMaterial(0)))
        {
            const bool Night=Awake&&Show;
            TintSkin->SetScalarParameterValue("Glow",Night?58.f:2.8f);
            TintSkin->SetScalarParameterValue("Diffuse",Night?.48f:.72f);
        }
        if(Awake&&Show)
        {
            Surface->SetWorldLocationAndRotation(V(-448,387,0)+Mount,Rot(0,-90,0));
        }
        else Surface->SetWorldLocationAndRotation({-448,387,0},Rot(0,-90,0));
        Boss->SetRelativeLocationAndRotation({-448,387,0},Rot(0,-90,0));
        const bool Listen=D.Current==EShift::Answer;
        FName Performance="Office";
        float Tempo=D.Clock;bool Loop=true;
        if(D.Current==EShift::Recognition){Performance="Proxy";Tempo=R.Time;Loop=false;}
        if(Listen)
        {
            const FName Words[]={"Hear","Remember","Tomorrow"};
            Performance=R.Reply?Words[FMath::Clamp(R.Part,0,2)]:FName("Quiet");
            Tempo=R.Reply?R.Phase:D.Clock;Loop=!R.Reply;
        }
        Perform("YaoDay",Performance,Tempo,1,Loop);
        if(!Awake)Perform("YaoInner",Performance,Tempo,1,Loop);
    }
}
