#include "ShiftPieces.h"
#include "Engine/StaticMesh.h"
#include "Engine/StaticMeshActor.h"
#include "Materials/MaterialInstanceDynamic.h"
using namespace OfficeSet;
namespace OfficeSet
{
// Keep the original actor, manipulation, collision, click target and saved pivot.
// A detached scale makes the replacement independent of the old proxy bounds.
UStaticMeshComponent* Ceramic(AShiftScenery& S,FName Id,const TCHAR* Shape,V Place,Rot Facing=Rot::ZeroRotator,
                             USceneComponent* Parent=nullptr,float Scale=1.f,float Bounce=.42f,const TCHAR* Folder=TEXT("Cupboard"))
{
    FString Title=FString(TEXT("SM_"))+Shape;
    FString Path=FString(TEXT("/Game/NightShift/"))+Folder+TEXT("/")+Title+TEXT(".")+Title;
    UStaticMesh* ShapeMesh=LoadObject<UStaticMesh>(nullptr,*Path);
    if(!IsValid(ShapeMesh))return nullptr;
    FName WashName=K(TEXT("EnamelWare"),int(Bounce*100));
    auto& Pigment=S.Paints.FindOrAdd(WashName);
    if(!Pigment)
    {
        auto* Fabric=LoadObject<UMaterialInterface>(nullptr,TEXT("/Game/NightShift/Color/M_Commuter.M_Commuter"));
        if(!Fabric)return nullptr;
        Pigment=UMaterialInstanceDynamic::Create(Fabric,&S);
        Pigment->SetVectorParameterValue("Tint",FLinearColor(1,1,1));
        Pigment->SetScalarParameterValue("Glow",Bounce);
        Pigment->SetScalarParameterValue("Diffuse",.84f);
        Pigment->SetScalarParameterValue("Edge",.17f);
    }
    auto* Item=NewObject<UStaticMeshComponent>(S.Scope);
    Item->SetStaticMesh(ShapeMesh);Item->SetMaterial(0,Pigment);
    Item->SetRelativeTransform(FTransform(Facing,Place,Same(Scale)));
    S.Track(Item,Id,Parent);
    return Item;
}
void TeaSet(AShiftScenery& S)
{
    const FName Houses[]={"Article_room_StaticMeshActor_632","Article_room_StaticMeshActor_633","Article_room_StaticMeshActor_634",
        "Article_room_teapot","Article_room_tea_box","Article_room_tea_tray"};
    constexpr const TCHAR* Shapes[]={TEXT("Cup0"),TEXT("Cup1"),TEXT("Cup2"),TEXT("Jug"),TEXT("Tin"),TEXT("Tray")};
    bool InstalledJug=false;
    for(int i=0;i<6;i++)
    {
        AActor* Pivot=ReadObject<AActor>(Tagged(S.GetWorld(),Houses[i]),"Subject");
        if(!IsValid(Pivot))continue;
        USceneComponent* Handle=Pivot->GetRootComponent();
        if(!IsValid(Handle))continue;
        auto* New=Ceramic(S,K(TEXT("Earthen"),i),Shapes[i],V::ZeroVector,
            Rot(0,i==0?-6:i==1?-13:i==2?7:0,0),Handle);
        if(!New)continue;
        New->SetAbsolute(false,false,true);New->SetWorldScale3D(V::OneVector);
        Handle->SetHiddenInGame(true,false);
        if(i==3)InstalledJug=true;
    }
    if(InstalledJug)
    {
        for(TActorIterator<AStaticMeshActor> It(S.GetWorld());It;++It)
        {
            if(!It->ActorHasTag("DualArticlePart"))continue;
            V Here=It->GetActorLocation();
            if(V::Dist(Here,{414,-660,118.7})<.45||V::Dist(Here,{425.7,-660.2,108.7})<.45)
                It->GetStaticMeshComponent()->SetHiddenInGame(true,false);
        }
    }
    // The tin and its sweets take the place of the two staging cylinders.
    Ceramic(S,"Taffy",TEXT("SweetDock"),{449,-635,95.28});
    for(int i=0;i<6;i++)
    {
        V P[]={{465,-632,96.54},{471,-637,96.37},{502,-659,96.55},{458,-662,98.15},{408,-644,96.53},{443,-633,104.84}};
        Ceramic(S,K(TEXT("Foil"),i),TEXT("Wrapped"),P[i],Rot(i==5?-11:0,47*i,26*i),nullptr,i==5?.68f:1.f);
    }
    auto* Bird=S.Root("Wagtail",{856,-547,92.3},Rot(0,168,0));
    Bird->SetRelativeScale3D(Same(1.19));
    S.Rest.Add("Wagtail",Bird->GetRelativeTransform());
    Ceramic(S,"Visitor",TEXT("Visitor"),V::ZeroVector,Rot::ZeroRotator,Bird,1.f,1.86f);
    Ceramic(S,"Bill",TEXT("Curious"),{4.24,0,4.46},Rot::ZeroRotator,Bird,1.f,2.3f);
    for(int i=0;i<2;i++)
        Ceramic(S,K(TEXT("VisitorWing"),i),i?TEXT("VisitorR"):TEXT("VisitorL"),V(.24,i?2.14:-2.14,1.8),
            Rot::ZeroRotator,Bird,1.f,1.83f);
    S.Piece(NAME_None,"Loaf",{857,-524,82.4},{24,158,3.14},0x414559);
}
void Kettle(AShiftScenery& S)
{
    auto& D=*S.Dir;auto& R=D.R;
    bool Looking=R.Holder==0&&R.RobotState==2;
    const float Time=Looking?R.RescueTime:D.Clock;
    const float U=FMath::Fmod(Time,9.f);
    bool Nearby=D.Here().X>338&&D.Here().Y<-74;
    S.Hide("Wagtail",!Nearby);
    if(!Nearby)return;
    // Outside the fixed pane. 3.8 s head lead-in, 4.5 s safe interval.
    float Left=InOut(U,1.84f,3.33f,4.07f,5.42f);
    float InAir=InOut(U,2.63f,3.61f,4.64f,5.64f);
    float Start=Blend(U,2.62f,3.83f);
    float Hop=Bell(U,6.44f,.12f)+.69f*Bell(U,6.78f,.09f);
    float Fly=InAir*Wave(Time*41.3f)*62;
    V Move(4.14*Left+34*InAir,84*Start-84*Blend(U,4.23f,7.43f),62*InAir+12*Hop+.28*Wave(Time*4.5f));
    S.Pose("Wagtail",Move,Rot(1.56*Wave(Time*5)+Fly*.037f,19*Left+5*Wave(Time*4),-7*InAir));
    for(int i=0;i<2;i++)
        S.Pose(K(TEXT("VisitorWing"),i),V::ZeroVector,Rot(0,(i?1:-1)*29*(1-InAir),(i?-1:1)*(Fly-61*(1-InAir))));
    S.Pose("Bill",V(0,0,.36*Wave(Time*9)),Rot(-7-19*Bell(U,8.18f,.28f),32*Wave(Time*2.33f),16*Wave(Time*5.f)));
}
}
