#include "ShiftForms.h"
#include "ProceduralMeshComponent.h"
#include "Materials/MaterialInterface.h"

namespace OfficeForms
{
UProceduralMeshComponent* Printed(AShiftScenery& S,FName ID,USceneComponent* Parent,V Rest,Rot Rotation)
{
    auto* P=NewObject<UProceduralMeshComponent>(S.Scope);
    P->SetMobility(EComponentMobility::Movable);
    P->SetRelativeLocationAndRotation(Rest,Rotation);
    S.Track(P,ID,Parent);
    P->SetMaterial(0,LoadObject<UMaterialInterface>(nullptr,TEXT("/Game/NightShift/Press/M_PayrollPlate.M_PayrollPlate")));
    P->SetCastShadow(false);
    return P;
}
void PrintFlat(UProceduralMeshComponent* P,const Block& Q,double Width,double Height)
{
    if(!P)return;
    double W=Width*.5,H=Height*.5;
    TArray<V> Vtx={{-W,-H,0},{W,-H,0},{W,H,0},{-W,H,0}};
    TArray<V> Norm;Norm.Init(V::UpVector,4);
    TArray<FVector2D> UV={Q.Sample(0,0),Q.Sample(1,0),Q.Sample(1,1),Q.Sample(0,1)};
    TArray<FColor> White;White.Init(FColor::White,4);
    if(!P->GetProcMeshSection(0))P->CreateMeshSection(0,Vtx,{0,2,1,0,3,2},Norm,UV,White,{},false);
    else P->UpdateMeshSection(0,Vtx,Norm,UV,White,{});
}
void PrintDial(UProceduralMeshComponent* P,const Block& Q,double Radius)
{
    constexpr int Sides=48;
    TArray<V> Vtx;
    TArray<int> Indices;
    TArray<FVector2D> UV;
    UV.Add(Q.Sample(.5,.5));Vtx.Add({});
    for(int k=0;k<Sides;k++)
    {
        double X=FMath::Cos(k*UE_TWO_PI/Sides),Y=FMath::Sin(k*UE_TWO_PI/Sides);
        UV.Add(Q.Sample(.5+.48*X,.5+.48*Y));
        Vtx.Add(V(Radius*X,Radius*Y,0));
        Indices.Append({0,1+(k+1)%Sides,k+1});
    }
    TArray<V> Norm;Norm.Init(V::UpVector,Vtx.Num());
    TArray<FColor> White;White.Init(FColor::White,Vtx.Num());
    if(!P->GetProcMeshSection(0))P->CreateMeshSection(0,Vtx,Indices,Norm,UV,White,{},false);
    else P->UpdateMeshSection(0,Vtx,Norm,UV,White,{});
}
}
