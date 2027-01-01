#include "ShiftScenery.h"
#include "ShiftPieces.h"
#include "Engine/AssetManager.h"
#include "Engine/StreamableManager.h"
#include "Components/SkyAtmosphereComponent.h"
#include "Engine/Level.h"
#include "Engine/PostProcessVolume.h"
#include "Components/PostProcessComponent.h"
#include "ShiftPuzzle.h"
#include "Engine/StaticMesh.h"
#include "Components/InstancedStaticMeshComponent.h"
#include "ProceduralMeshComponent.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "Materials/MaterialInterface.h"
#include "Animation/AnimSingleNodeInstance.h"
#include "Camera/CameraActor.h"
#include "Kismet/GameplayStatics.h"
using namespace OfficeSet;
namespace Margins {void BuildOffice(AShiftScenery& S);void AnimateOffice(AShiftScenery& S);}
namespace OfficeSet
{
    void FurnishDisplays(AShiftScenery& S,bool Below);
    void Kettle(AShiftScenery& S);
    void CopyShop(AShiftScenery& S,bool Inner);
    void Typesetter(AShiftScenery& S);
    void RefreshDisplays(AShiftScenery& S);
}
namespace OfficePress
{
// Hold a reference to the exact style present in this PIE world. Only the
// diorama swaps this blendable. Registered volumes, developer choices and
// the eight streamed lighting levels retain their original settings.
void SheetFinish(AShiftScenery& S,bool Enter)
{
    auto* Volume=Cast<APostProcessVolume>(Tagged(S.GetWorld(),"DualInkWashVolume"));
    if(!IsValid(Volume))return;
    auto& Stack=Volume->Settings.WeightedBlendables.Array;
    const FName Key0="PaperPast";
    const FName Finish="PressInk";
    if(!Enter)
    {
        auto* Old=S.Paints.FindRef(Key0).Get();
        if(!IsValid(Old))return;
        for(auto& Layer:Stack)
        {
            if(Layer.Object==S.Paints.FindRef(Finish))
                Layer.Object=Old->Parent.Get();
        }
        S.Paints.Remove(Key0);
        return;
    }
    if(S.Paints.Contains(Key0)||!Volume->bEnabled)return;
    for(auto& Layer:Stack)
    {
        UMaterialInterface* Day=Cast<UMaterialInterface>(Layer.Object);
        if(!Day||Day->GetFName()!="M_PP_IllustratedOffice")continue;
        auto* Filter=S.Paints.FindRef(Finish).Get();
        if(!IsValid(Filter))return;
#if WITH_EDITOR
        if(Filter->Parent->IsCompiling())Filter->Parent->EnsureIsComplete();
#endif
        S.Paints.Add(Key0,UMaterialInstanceDynamic::Create(Day,&S));
        Layer.Object=Filter;
        return;
    }
}
}
AShiftScenery::AShiftScenery()
{
    PrimaryActorTick.bCanEverTick=false;
    SetRootComponent(CreateDefaultSubobject<USceneComponent>(TEXT("OfficeWorld")));
    RootComponent->SetMobility(EComponentMobility::Movable);
}
void AShiftScenery::ChangeRoot(AActor* Who)
{
    Scope=Who;Anchor=Who?Who->GetRootComponent():nullptr;
}
void AShiftScenery::Install(AShiftDirector* Controller)
{
    Dir=Controller;
    // Resolve the atlas while the title page is being read, before the first
    // walk. Cooked builds use the same single master material.
    if(auto* InkBase=LoadObject<UMaterialInterface>(nullptr,TEXT("/Game/NightShift/Press/M_Stationery.M_Stationery")))
        Paints.Add("PaperPrimer",UMaterialInstanceDynamic::Create(InkBase,this));
    if(auto* Theatre=LoadObject<UMaterialInterface>(nullptr,TEXT("/Game/NightShift/Press/M_PaperTheatre.M_PaperTheatre")))
        Paints.Add("PrintedScenePrimer",UMaterialInstanceDynamic::Create(Theatre,this));
    if(auto* Day=LoadObject<UMaterialInterface>(nullptr,TEXT("/Game/NightShift/Press/M_Daybook.M_Daybook")))
        Paints.Add("DayPrimer",UMaterialInstanceDynamic::Create(Day,this));
    if(auto* Rota=LoadObject<UMaterialInterface>(nullptr,TEXT("/Game/NightShift/Press/M_ShiftKeys.M_ShiftKeys")))
        Paints.Add("KeyPrimer",UMaterialInstanceDynamic::Create(Rota,this));
    if(auto* Gate=LoadObject<UMaterialInterface>(nullptr,TEXT("/Game/NightShift/Press/M_Vestibule.M_Vestibule")))
        Paints.Add("GatePrimer",UMaterialInstanceDynamic::Create(Gate,this));
    if(auto* Poly=LoadObject<UMaterialInterface>(nullptr,TEXT("/Game/NightShift/Press/M_LostProperty.M_LostProperty")))
        Paints.Add("LostPropertyPrimer",UMaterialInstanceDynamic::Create(Poly,this));
    if(auto* Edge=LoadObject<UMaterialInterface>(nullptr,TEXT("/Game/NightShift/Press/M_PP_Letterpress.M_PP_Letterpress")))
        Paints.Add("PressInk",UMaterialInstanceDynamic::Create(Edge,this));
    // An optional, story-only print trim. The original lights, volumes,
    // exposure and materials stay intact. A separate view gets a separate trim.
    if(!FParse::Param(FCommandLine::Get(),TEXT("RawOffice")))
    {
        if(auto* Base=LoadObject<UMaterialInterface>(nullptr,TEXT("/Game/NightShift/Press/M_PP_OfficePrint.M_PP_OfficePrint")))
        {
#if WITH_EDITOR
            if(Base->IsCompiling())Base->EnsureIsComplete();
#endif
            auto* Material=UMaterialInstanceDynamic::Create(Base,this);
            auto* PrintLayer=NewObject<UPostProcessComponent>(this,TEXT("StoryPrint"));
            PrintLayer->SetupAttachment(GetRootComponent());
            PrintLayer->bUnbound=true;
            PrintLayer->Priority=167.f;
            PrintLayer->bEnabled=false;
            PrintLayer->Settings.WeightedBlendables.Array.Emplace(1.f,Material);
            PrintLayer->RegisterComponent();
            Paints.Add("TrimInk",Material);
        }
    }
    ChangeRoot(this);CreateOffice();CopyShop(*this,false);FurnishDisplays(*this,false);Margins::BuildOffice(*this);CastOffice();InstallSleeve();Ready=true;
    PrimeScenes();
    Update(0);
}
namespace
{
    // These files already belong to the game cook. Soft loads never touch
    // level visibility, the current diary, lighting or the active camera.
    TSharedPtr<FStreamableHandle> WarmAssets(std::initializer_list<const TCHAR*> List)
    {
        TArray<FSoftObjectPath> Paths;
        for(const auto* Rel:List)
        {
            FString Group,Key;
            if(!FString(Rel).Split(TEXT("/"),&Group,&Key))continue;
            Paths.Emplace(FString::Printf(TEXT("/Game/NightShift/%s/%s.%s"),*Group,*Key,*Key));
        }
        return UAssetManager::GetStreamableManager().RequestAsyncLoad(MoveTemp(Paths));
    }
}
void AShiftScenery::PrimeScenes()
{
    // Immediately needed at the first button press, including via Continue.
    PaperStock=WarmAssets({
        TEXT("Player/AN_LastCall"),TEXT("Press/M_Palm"),TEXT("Press/M_NoSignal"),TEXT("Press/M_Departures"),
        TEXT("Cast/AN_Sprint"),TEXT("Cast/AN_Spring"),TEXT("Cast/AN_Rungs"),TEXT("Cast/AN_Breathe"),
        TEXT("Cast/AN_Port"),TEXT("Cast/AN_Quiet"),TEXT("Cast/AN_Look"),TEXT("Cast/AN_Window"),
        TEXT("Cast/SK_Rin"),TEXT("Six/M_PastelCast"),TEXT("Six/M_WetEdge"),
        // DiaryArt requests the six illustrated sheets as a group. Keep them
        // together on the async path instead of streaming five at first split.
        TEXT("Six/T_Leaf1"),TEXT("Six/T_Leaf2"),TEXT("Six/T_Leaf3"),TEXT("Six/T_Leaf4"),TEXT("Six/T_Leaf5"),TEXT("Six/T_Leaf6"),
        // The stamp close-up is live on the first split frame. Its decal
        // series and reaching hand must already be resident at that point.
        TEXT("Press/M_Counterfoil"),TEXT("Press/T_DeskForm00"),TEXT("Press/T_DeskForm01"),
        TEXT("Press/T_DeskForm02"),TEXT("Press/T_DeskForm03"),TEXT("Press/T_DeskForm04"),
        TEXT("Press/T_DeskForm05"),TEXT("Press/T_DeskForm06"),TEXT("Player/AN_Seal"),
        TEXT("Press/M_Daybreak"),TEXT("Press/M_Tandem"),TEXT("Press/M_Countersign")
    });
    Backstage=WarmAssets({
        TEXT("Cast/SK_ManVeil"),TEXT("Cast/SK_YuVeil"),TEXT("Cast/SK_YanVeil"),TEXT("Cast/SK_YaoVeil"),
        TEXT("Registry/SK_Registry"),TEXT("Registry/AN_Pressure"),TEXT("Registry/AN_Disengage"),
        TEXT("Forms/SM_Ruffle"),TEXT("Forms/SM_Disk"),TEXT("Forms/SM_Pulse"),TEXT("Forms/SM_Lens"),
        TEXT("Forms/SM_Rim"),TEXT("Forms/SM_Lid"),TEXT("Forms/SM_Petal"),TEXT("Forms/SM_Bladder"),
        TEXT("Forms/SM_Tooth"),TEXT("Forms/SM_Roll"),TEXT("Forms/SM_Pea"),TEXT("Forms/SM_Egg"),
        TEXT("Forms/SM_Ring"),TEXT("Forms/SM_Lip"),TEXT("Color/M_Enamel"),TEXT("Monitor/T_Inbox05"),
        TEXT("Color/M_Occupation"),TEXT("Press/M_Deputy"),TEXT("Press/M_PayrollPlate"),TEXT("Press/M_Margins")
    });
}
void AShiftScenery::PrimeFlight()
{
    if(!BirdStock)BirdStock=WarmAssets({
        TEXT("Cast/AN_ReachEast"),TEXT("Cast/AN_ReachWest"),TEXT("Cast/AN_HoldEast"),TEXT("Cast/AN_HoldWest"),
        TEXT("Cast/AN_Join"),TEXT("Cast/AN_Remember"),TEXT("Cast/AN_Tomorrow"),
        TEXT("Flight/SK_Apricot"),TEXT("Flight/SK_Lagoon"),TEXT("Flight/M_Plumage"),
        TEXT("Flight/AN_Headwind"),TEXT("Flight/AN_Horizon")
    });
}
// Assemble the unseen living office over several frames underneath the title
// and first call. Never expose an incomplete set on direct chapter restore.
void AShiftScenery::PrimeInterior(bool Immediate)
{
    if(InsideReady||!Ready)return;
    if(!InnerRoot)
    {
        if(!Immediate&&Backstage&&!Backstage->HasLoadCompleted())return;
        auto* Set=Tagged(GetWorld(),"OfficeInnerSet");
        if(!Set||!Set->GetLevel()||!Set->GetLevel()->bIsVisible)return;
        auto* Hanging=Tagged(GetWorld(),"ArcWeaveInner");
        auto* CCTV=Tagged(GetWorld(),"GlassWatchInner");
        if(!Hanging||!CCTV)return;
        Mount=Hanging->GetActorLocation()-FVector(-131.9,96,158);
        if(Mount.Size()<=1000)return;
        Loom=Hanging->FindComponentByClass<USkeletalMeshComponent>();
        Lens=CCTV->FindComponentByClass<USkeletalMeshComponent>();
        InnerRoot=MountActor(GetWorld(),"LivingOffice",Mount,Set->GetLevel());
        if(!InnerRoot)return;
    }
    auto* Previous=Scope.Get();
    ChangeRoot(InnerRoot);
    do
    {
        switch(InnerPass++)
        {
        case 0: case 1: case 2: case 3: case 4: case 5:
            CreateBuilding(InnerPass-1);break;
        case 6: CopyShop(*this,true);break;
        case 7: FurnishDisplays(*this,true);break;
        case 8: BuildReceivers();break;
        case 9: Watchmaker(true);break;
        default:
            CastOffice();
            InsideReady=true;
            Backstage.Reset();
            UE_LOG(LogTemp,Display,TEXT("NightShift | Organ stage in %s at %.0f, %d parts"),*InnerRoot->GetLevel()->GetPathName(),Mount.Z,Living.Num());
        }
    }
    while(Immediate&&!InsideReady);
    ChangeRoot(Previous);
}
namespace OfficeSet {void Notary(AShiftScenery& S,float Dt);}
void AShiftScenery::Update(float Dt)
{
    if(!Dir||!Ready)return;
    if(Dir->Current==EShift::Interview||HasLean)AcceptPass();
    OfficeSet::Notary(*this,Dt);
    if(!InsideReady && Dir->Current!=EShift::Envelope)PrimeInterior(true);
    if(Dir->Memory())
    {
        if(Dir->R.Study.Id=="Cable"&&InsideReady)
        {
            ChangeRoot(InnerRoot);AnimateStaff(Dt);Motion(Dt);
            ChangeRoot(this);
        }
        StageAct(Dt);return;
    }
    if(Dir->Current>=EShift::Flight){Flight(Dt);return;}
    ChangeRoot(this);
    RefreshDisplays(*this);
    Kettle(*this);
    Typesetter(*this);
    Margins::AnimateOffice(*this);
    AnimateStaff(Dt);
    Hide("DeskNest",Dir->Current>EShift::Drawer);
    if(auto* S=ReadObject<USceneComponent>(Dir->ArchiveDrawer,"Slide"))Pose("DeskNest",S->GetRelativeLocation());
    Hide("Commendation",!Dir->R.Has("WagePaid")||Dir->R.Has("Promotion"));
    Hide("Carbon",Dir->R.Know("Carbon"));
    if(InsideReady)
    {
        ChangeRoot(InnerRoot);
        Motion(Dt);SpeakToReceivers(Dt);Watchmaker(false,Dt);ChangeRoot(this);
    }
}
void AShiftScenery::EndPlay(const EEndPlayReason::Type Reason)
{
    DeskSpill(false);
    Backstage.Reset();PaperStock.Reset();BirdStock.Reset();
    if(Reason==EEndPlayReason::Destroyed)
    {
        FoldSet();
        if(IsValid(InnerRoot))InnerRoot->Destroy();
    }
    Super::EndPlay(Reason);
}
void AShiftScenery::Track(USceneComponent* C,FName Name,USceneComponent* Parent)
{
    C->SetMobility(EComponentMobility::Movable);
    C->SetupAttachment(Parent?Parent:Anchor.Get());
    if(auto* P=Cast<UPrimitiveComponent>(C))
    {
        P->SetCollisionEnabled(ECollisionEnabled::NoCollision);
        P->SetGenerateOverlapEvents(false);
        P->SetCanEverAffectNavigation(false);
        P->SetAffectDistanceFieldLighting(false);
        P->SetAffectDynamicIndirectLighting(false);
        P->SetReceivesDecals(false);
        if(Scope==EchoRoot)P->SetCastShadow(false);
    }
    if(!Name.IsNone())
    {
        Parts.Add(Name,C);
        C->ComponentTags.Add(Name);
        Rest.Add(Name,C->GetRelativeTransform());
    }
    if(Scope==EchoRoot)Scene.Add(C);
    if(Scope==InnerRoot)Living.Add(C);
    C->RegisterComponent();
}
USceneComponent* AShiftScenery::Root(FName Name,FVector Pos,FRotator Rot0,USceneComponent* Parent)
{
    auto* C=NewObject<USceneComponent>(Scope);
    C->SetRelativeLocationAndRotation(Pos,Rot0);
    Track(C,Name,Parent);return C;
}
UStaticMesh* AShiftScenery::ShapeFor(FName Name)
{
    if(auto P=Assets.Find(Name))return *P;
    FString N=TEXT("SM_")+Name.ToString();
    auto* M=LoadObject<UStaticMesh>(nullptr,*(TEXT("/Game/NightShift/Forms/")+N+TEXT(".")+N));
    if(!M)UE_LOG(LogTemp,Error,TEXT("NightShift | Invalid form %s"),*N);
    Assets.Add(Name,M);return M;
}
UMaterialInstanceDynamic* AShiftScenery::ColorFor(uint32 Color,float Glow)
{
    // Negative values mark matte, self-lit paper silhouettes and the sky cyclorama.
    const bool Tissue=IsValid(InnerRoot)&&(Scope==InnerRoot || (Scope==EchoRoot && Dir && Dir->R.Study.Id=="Cable"));
    const bool FlightSet=SceneKey==700;
    const bool BalanceSet=Dir&&(Dir->R.Study.Id=="Wire"||Dir->R.Study.Id=="Merit"||Dir->R.Study.Id=="Post"||Dir->R.Study.Id=="Film"||Dir->R.Study.Id=="Exchange")&&IsValid(EchoRoot)&&Scope==EchoRoot;
    const bool Miniature=IsValid(EchoRoot)&&Scope==EchoRoot;
    FName Key0(FString::Printf(TEXT("wash%c%06x_%d"),BalanceSet?'B':Tissue?'I':FlightSet?(Miniature?'A':'W'):Miniature?'E':'S',Color,FMath::RoundToInt(Glow*1000.f)));
    if(auto P=Paints.Find(Key0))return *P;
    auto* Base=LoadObject<UMaterialInterface>(nullptr,Glow<0?TEXT("/Game/NightShift/Color/M_PaperSky.M_PaperSky"):(Tissue||FlightSet||BalanceSet)?TEXT("/Game/NightShift/Color/M_Enamel.M_Enamel"):TEXT("/Game/NightShift/Color/M_Porcelain.M_Porcelain"));
    UMaterialInstanceDynamic* M=UMaterialInstanceDynamic::Create(Base,this);
    if(M)
    {
        M->SetVectorParameterValue(TEXT("Tint"),Linear(Color));
        // The interior meters for a different EV from the paper stage. Calibrate
        // the bounce on the new material only, leaving all legacy volumes alone.
        float Bounce=Glow<0?FMath::Abs(Glow)*(FlightSet?(Miniature?1.f:15.f):13.f):Glow;
        if(Tissue && Glow>=0)
        {
            Bounce=22.f+FMath::Min(100.f,Glow*68.f);
            M->SetScalarParameterValue("Diffuse",.36f);
        }
        if(FlightSet&&Glow>=0)
        {
            Bounce=Miniature?.74f:5.7f;
            M->SetScalarParameterValue("Diffuse",Miniature?.0007f:.31f);
        }
        if(BalanceSet)
        {
            Bounce=.31f+.98f*Glow;
            M->SetScalarParameterValue("Diffuse",.00032f);
            M->SetScalarParameterValue("Specular",0.f);
            M->SetVectorParameterValue("BounceAxis",FLinearColor(-.5f,-.5f,.86f));
        }
        M->SetScalarParameterValue(TEXT("Glow"),Bounce);
        M->SetScalarParameterValue(TEXT("Edge"),Glow<0?0.f:Tissue?.32f:.21f);
    }
    Paints.Add(Key0,M);return M;
}
UStaticMeshComponent* AShiftScenery::Piece(FName Name,FName Shape,FVector Pos,FVector Size,uint32 Color,FRotator Aim,USceneComponent* Parent,float Glow)
{
    auto Mesh=ShapeFor(Shape);
    auto Paint=ColorFor(Color,Glow);
    // Non-articulating details of one form and ink share a draw batch.
    if(Name.IsNone() && !Parent)
    {
        FString Id=FString::Printf(TEXT("%c.%s.%06x.%d"),Scope==EchoRoot?'E':Scope==InnerRoot?'I':'O',*Shape.ToString(),Color,FMath::RoundToInt(Glow*1000.f));
        auto& Group=Batches.FindOrAdd(Id);
        if(!Group)
        {
            Group=NewObject<UInstancedStaticMeshComponent>(Scope);
            Group->SetStaticMesh(Mesh);
            Group->SetMaterial(0,Paint);
            Group->SetCastShadow(false);
            Track(Group,NAME_None,nullptr);
        }
        Group->AddInstance(FTransform(Aim,Pos,Size*.01));
        return Group.Get();
    }
    auto* C=NewObject<UStaticMeshComponent>(Scope);
    C->SetStaticMesh(Mesh);
    C->SetMaterial(0,Paint);
    C->SetRelativeTransform(FTransform(Aim,Pos,Size*.01));
    if(Glow<0||Size.GetAbsMax()<10)C->SetCastShadow(false);
    Track(C,Name,Parent);
    return C;
}
UPointLightComponent* AShiftScenery::GlowAt(FName Name,FVector At,uint32 Color,float Flux,float Radius,USceneComponent* Parent)
{
    auto* C=NewObject<UPointLightComponent>(Scope);
    C->SetMobility(EComponentMobility::Movable);
    C->SetCastShadows(false);
    C->SetIntensityUnits(ELightUnits::Lumens);
    C->SetIntensity(Flux);
    C->SetLightColor(Linear(Color),true);
    C->SetAttenuationRadius(Radius);
    C->SetSourceRadius(FMath::Min(Radius*.1f,28.f));
    C->SetRelativeLocation(At);
    Track(C,Name,Parent);
    return C;
}
void AShiftScenery::Pose(FName Name,FVector Delta,FRotator Spin,FVector Scale0)
{
    if(auto* Entry=Parts.Find(Name))if(auto* Idle=Rest.Find(Name))
    {
        FTransform Out;
        Out.SetLocation(Idle->GetLocation()+Delta);
        Out.SetRotation(Idle->GetRotation()*Spin.Quaternion());
        Out.SetScale3D(Idle->GetScale3D()*Scale0);
        (*Entry)->SetRelativeTransform(Out);
    }
}
void AShiftScenery::Tint(FName Name,uint32 Tone,float Glow)
{
    if(auto* C=Cast<UPrimitiveComponent>(Parts.FindRef(Name)))C->SetMaterial(0,ColorFor(Tone,Glow));
}
void AShiftScenery::Hide(FName Name,bool Invisible)
{
    if(auto C=Parts.FindRef(Name))if(C->bHiddenInGame!=Invisible)C->SetHiddenInGame(Invisible,true);
}
void AShiftScenery::FoldSet()
{
    DeskSpill(false);
    for(auto Part:FileProxies)if(auto* Item=Part.Get())Item->SetHiddenInGame(false,false);
    FileProxies.Reset();
    if(EchoRoot)
    {
        for(auto It=Parts.CreateIterator();It;++It)
        {
            if(It.Value()->GetOwner()==EchoRoot)
            {
                Performers.Remove(It.Key());Rest.Remove(It.Key());Times.Remove(It.Key());CurrentClips.Remove(It.Key());
                It.RemoveCurrent();
            }
        }
        for(auto It=Batches.CreateIterator();It;++It)if(It.Key().StartsWith(TEXT("E.")))It.RemoveCurrent();
        if(InkPass)for(TActorIterator<ASkyAtmosphere> It(GetWorld());It;++It)
        {
            if(auto* A=It->GetComponent())
            {
                FName Tag=Key(A->GetFName(),TEXT("_sky"),A->GetUniqueID());
                if(float* L=Times.Find(Tag)){A->SetAerialPerspectiveStartDepth(*L);Times.Remove(Tag);}
            }
        }
        OfficePress::SheetFinish(*this,false);
        Times.Remove("SunCount");Times.Remove("SunTime");Times.Remove("WestWindowReady");Times.Remove("GalleryBuild");
        Scene.Empty();FaceLast.Reset();SceneKey=-1;InkPass=nullptr;HarborStrip=-1;
        EchoRoot->Destroy();EchoRoot=nullptr;ChangeRoot(this);
    }
}
FVector AShiftScenery::LocalEye()const
{
    if(Dir->PC&&Dir->PC->PlayerCameraManager)
        return Dir->PC->PlayerCameraManager->GetCameraLocation()-Dir->EyeOffset();
    return Dir->Here()+FVector(0,0,67);
}
void AShiftScenery::FocusCamera(FVector Position,FVector Target,float Fov,float Slow)
{
    if(!Dir->Cam)return;
    Dir->SetCam(Position,(Target-Position).Rotation(),Fov);
}

// Swept Catmull-Rom tendons. Parallel transport keeps the skin from rolling
// across a vertical span. Pulse travels along arc segments, not world Z.
void AShiftScenery::Flex(FName Name,TArray<FVector> Points,float Radius,uint32 Tone,float Glow,float Pulse,float Time,USceneComponent* Parent)
{
    if(Points.Num()<2)return;
    auto* Tube=Name.IsNone()?nullptr:Cast<UProceduralMeshComponent>(Parts.FindRef(Name));
    const bool New=!Tube;
    if(New)
    {
        Tube=NewObject<UProceduralMeshComponent>(Scope);
        Tube->SetMaterial(0,ColorFor(Tone,Glow));
        Tube->SetCastShadow(false);
        Track(Tube,Name,Parent);
    }
    const int Sides=Radius<2.f?8:14,Per=6,Last=(Points.Num()-1)*Per;
    const auto* Section=Tube->GetProcMeshSection(0);
    const bool Rebuild=!Section||Section->ProcVertexBuffer.Num()!=(Last+1)*Sides;
    TArray<FVector> Vertices,Normals;
    TArray<FVector2D> UV;TArray<int32> Tri;
    TArray<FProcMeshTangent> Tan;
    Vertices.Reserve((Last+1)*Sides);Normals.Reserve((Last+1)*Sides);UV.Reserve((Last+1)*Sides);Tan.Reserve((Last+1)*Sides);
    auto Spline=[&](double I)
    {
        int Index=FMath::Clamp(int(I/Per),0,Points.Num()-2);
        const auto& A=Points[FMath::Max(0,Index-1)];
        const auto& B=Points[Index];
        const auto& C=Points[Index+1];
        const auto& E=Points[FMath::Min(Index+2,Points.Num()-1)];
        double H=I/Per-Index;
        return .5*(2*B+(C-A)*H+(2*A-5*B+4*C-E)*H*H+(3*B-3*C+E-A)*H*H*H);
    };
    FVector Side(0,0,1);
    for(int I=0;I<=Last;I++)
    {
        FVector At=Spline(I);
        FVector Fwd=(Spline(I+.025)-Spline(I-.025)).GetSafeNormal(.000001,FVector::ForwardVector);
        Side=FVector::VectorPlaneProject(Side,Fwd);
        if(Side.IsNearlyZero(.05)) Side=FVector::CrossProduct(Fwd,FVector::RightVector);
        if(Side.IsNearlyZero(.05)) Side=FVector::CrossProduct(Fwd,FVector::ForwardVector);
        Side.Normalize();
        FVector Up=FVector::CrossProduct(Fwd,Side);
        float U=float(I)/Last;
        float Bulge=FMath::Square(FMath::Max(0.f,Wave(UE_TWO_PI*(U*1.5f-Time))));
        float X=Radius*(.84f+.16f*Wave(U*UE_PI)+Pulse*Bulge);
        for(int J=0;J<Sides;J++)
        {
            double Angle=UE_TWO_PI*J/Sides;
            FVector N=FMath::Cos(Angle)*Side+FMath::Sin(Angle)*Up;
            Vertices.Add(At+X*N);Normals.Add(N);
            UV.Emplace(U,double(J)/Sides);
            Tan.Emplace(Fwd,false);
            if(Rebuild&&I<Last)
            {
                int A=I*Sides+J,B=I*Sides+(J+1)%Sides;
                Tri.Append({A,A+Sides,B,B,A+Sides,B+Sides});
            }
        }
    }
    if(Rebuild)Tube->CreateMeshSection(0,Vertices,Tri,Normals,UV,{},Tan,false);
    else Tube->UpdateMeshSection(0,Vertices,Normals,UV,{},Tan);
}
