#include "ShiftStationery.h"
#include "Animation/AnimSequence.h"
#include "Animation/AnimSingleNodeInstance.h"
#include "Components/SkeletalMeshComponent.h"
#include "Engine/SkeletalMesh.h"

// The call, the ticket and the HR form are actors in one uninterrupted
// train shot. Phone dimensions are in cm in the grip's coordinate system.
// Only the parent is placed in the scale of the pop-up city.
namespace OfficeSet
{
namespace
{
using namespace OfficePress;
constexpr int Corners=10;
constexpr double GlassY=3.49,GlassZ=7.55;
V CellRim(int I,double X,double Y,double Z,double R)
{
    int Q=(I/(Corners+1))%4;
    double A=(UE_DOUBLE_PI*.5)*(Q+(I%(Corners+1))/double(Corners));
    return V(X,(Q==0||Q==3?1:-1)*(Y-R)+R*FMath::Cos(A),(Q<2?1:-1)*(Z-R)+R*FMath::Sin(A));
}
void Casing(AShiftScenery& S,USceneComponent* Parent)
{
    struct Edge {double X,Inset;uint32 Dye;};
    const Edge Route[]={
        { .42,.12,0x1b4350},{.38,.04,0x286273},{.30,0,0x145565},
        {-.218,0,0x0f474f},{-.235,0,0xda9760},{-.308,0,0x23576a},
        {-.378,.046,0x1e3743},{-.42,.12,0x1a2536}};
    Batch Frame;
    Frame.Family=7;
    for(int i=0;i<(Corners+1)*4;i++)
    {
        auto Point=[&](int j,int n)
        {
            const Edge& E=Route[j];
            return CellRim(n,E.X,3.78-E.Inset,7.93-E.Inset,.62-E.Inset);
        };
        for(int j=1;j<=7;++j)
            Frame.Face(Point(j-1,i),Point(j,i),Point(j,i+1),Point(j-1,i+1),Route[j].Dye);
        Frame.Triangle({.42,0,0},Point(0,i),Point(0,i+1),0x1b4350);
        Frame.Triangle({-.416,0,0},Point(7,i+1),Point(7,i),0x101b2b);
    }
    Frame.Block({.02,3.789,2.27},{.32,.057,1.39},0x945847);
    for(int i=0;i<2;i++)Frame.Block({.03,-3.788,2.17+1.81*i},{.37,.05,1.47},0xb9a485);
    Frame.Block({-.432,0,7.1},{.037,1.86,.37},0x142532);
    for(int j:{-1,1})Frame.Tube({-.441,.91*j,7.1},{-.475,.91*j,7.1},.189,.178,0x152433,7,19);
    Frame.Tube({-.483,.843,7.1},{-.501,.843,7.1},.105,.104,0x366175,7,18);
    Frame.Block({-.475,-.24,7.1},{.016,.99,.056},0x394450);
    Frame.Finish(S,"Handset_Jade",Parent);
    auto* Skin=LoadObject<UMaterialInterface>(nullptr,TEXT("/Game/NightShift/Press/M_NoSignal.M_NoSignal"));
    if(!IsValid(Skin))return;
#if WITH_EDITOR
    if(Skin->IsCompiling())Skin->EnsureIsComplete();
#endif
    // Four states printed on one sheet, each clipped to the curve of the bezel.
    for(int f=0;f<4;f++)
    {
        FName Id=K(TEXT("LastReceiver"),f);
        const V O(-.423,0,0);
        for(int j=0;j<(Corners+1)*4;j++)
        {
            const V A=CellRim(j,-.423,GlassY,GlassZ,.409);
            const V B=CellRim(j+1,-.423,GlassY,GlassZ,.409);
            int n=Frame.Print.Num();
            Frame.Triangle(O,B,A,0xffffff);
            auto Page=[f](V P){return V2((f+.5+.492*P.Y/GlassY)*.25,.5-.493*P.Z/GlassZ);};
            Frame.Print[n]=Page(O); Frame.Print[n+1]=Page(B); Frame.Print[n+2]=Page(A);
        }
        Frame.Finish(S,Id,Parent);
        if(auto* Face=Cast<UProceduralMeshComponent>(S.Parts.FindRef(Id)))Face->SetMaterial(0,Skin);
    }
}
}
void BuildHandset(AShiftScenery& S)
{
    auto* Holder=S.Root("LastCall",V::ZeroVector);
    Casing(S,Holder);
    auto* Mesh=LoadObject<USkeletalMesh>(nullptr,TEXT("/Game/OfficePrototype/Arms/SK_OfficeArms.SK_OfficeArms"));
    auto* Gesture=LoadObject<UAnimSequence>(nullptr,TEXT("/Game/NightShift/Player/AN_LastCall.AN_LastCall"));
    auto* Fabric=LoadObject<UMaterialInterface>(nullptr,TEXT("/Game/NightShift/Press/M_Palm.M_Palm"));
    if(!Mesh||!Gesture||!Fabric)
    {
        UE_LOG(LogTemp,Warning,TEXT("NightShift | Last call grip assets absent"));
        return;
    }
    auto* Palm=NewObject<USkeletalMeshComponent>(S.EchoRoot);
    Palm->SetSkeletalMeshAsset(Mesh);
    auto* Skin=UMaterialInstanceDynamic::Create(Fabric,Palm);
    Skin->SetScalarParameterValue("Daylight",.0001f);
    for(int i=0;i<Palm->GetNumMaterials();i++)Palm->SetMaterial(i,Skin);
    Palm->bEnableUpdateRateOptimizations=false;
    Palm->SetAnimationMode(EAnimationMode::AnimationSingleNode);
    Palm->SetCastShadow(false);Palm->bUseAttachParentBound=false;
    Palm->VisibilityBasedAnimTickOption=EVisibilityBasedAnimTickOption::AlwaysTickPoseAndRefreshBones;
    S.Track(Palm,"PhoneArm",Holder);
    Palm->PlayAnimation(Gesture,false);
    if(auto* Node=Palm->GetSingleNodeInstance())Node->SetPlaying(false);
    Palm->SetComponentTickEnabled(false);
    UE_LOG(LogTemp,Display,TEXT("NightShift | Last call %.3f seconds, screen fitted"),Gesture->GetPlayLength());
}
void HoldHandset(AShiftScenery& S,int Step,float Time,float Clock,V Origin,Rot Lens,
                 double Distance,double Width,bool Gentle)
{
    auto& G=*S.Dir;
    bool Gone=Step>1||(Step==1&&Time>.74f)||G.Guided();
    S.Hide("LastCall",Gone);
    if(Gone)return;
    const float Motion=Gentle?0.f:1.f;
    float Unfold=1-Blend(Clock,.42f,1.72f);
    float Away=Step>0?Blend(Time,0.f,.72f):0;
    float Press=Blend(Clock,1.64f,1.96f)*(1-Blend(Clock,1.98f,2.41f));
    double Drift=Motion*Wave(Clock*1.35);
    double Sink=Unfold+Away;
    V InFront(Distance+19.*Sink+1.55*Press,Width*.183+53.*Sink+.89*Drift,
        -6.4-Sink*286-1.35*Press+1.12*Drift);
    Rot Grip(-7.3-17.*Sink+1.3*Press,10.+17.*Sink+.78*Drift,6.+1.16*Drift-14.*Sink);
    S.Pose("LastCall",Origin+Lens.RotateVector(InFront),(Lens.Quaternion()*Grip.Quaternion()).Rotator(),Same(10.94));
    if(auto* Palm=Cast<USkeletalMeshComponent>(S.Parts.FindRef("PhoneArm")))
    {
        if(auto* Node=Palm->GetSingleNodeInstance())
        {
            float t=FMath::Clamp(Clock-1.03f,0.f,2.30f);
            if(Clock<3.48f||Node->GetCurrentTime()<2.29f)
            {
                Node->SetPosition(t,false);
                Palm->RefreshBoneTransforms();
                Palm->UpdateBounds();Palm->MarkRenderDynamicDataDirty();
            }
        }
    }
    const int Page=Clock<1.925f?0:Clock<3.58f?1+(int((Clock-1.925f)*3.81)%2):3;
    for(int j=0;j<4;j++)S.Hide(K(TEXT("LastReceiver"),j),j!=Page);
    const auto Beat=[&](float At){return Clock>=At&&S.Times.FindRef("DialLast")<At;};
    if(!Step)
    {
        if(Beat(1.914f))G.Sound("Click",.41f,ESoundBus::FX,1.19f);
        if(Beat(2.12f))G.Sound("Ringback",.86f);
        if(Beat(3.59f))G.Sound("Relay",.38f,ESoundBus::FX,.89f);
    }
    S.Times.Add("DialLast",Clock);
}
}
