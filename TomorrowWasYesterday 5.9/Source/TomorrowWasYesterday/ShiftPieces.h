#pragma once
#include "ShiftScenery.h"
#include "ShiftOffice.h"
#include "ShiftDirector.h"
#include "Components/StaticMeshComponent.h"
#include "Components/SkeletalMeshComponent.h"
#include "Components/PointLightComponent.h"
#include "GameFramework/PlayerController.h"
#include "Camera/PlayerCameraManager.h"
namespace OfficeSet
{
    using namespace OfficeBP;
    using V=FVector;
    using Rot=FRotator;
    inline FName Key(FName Stem,const TCHAR* Detail,int I=-1)
    {
        FString S=Stem.ToString()+Detail;
        if(I>=0)S+=FString::FromInt(I);
        return FName(S);
    }
    inline FName K(const TCHAR* First,int I,int J=-1)
    {
        return FName(FString(First)+FString::FromInt(I)+(J>=0?TEXT("_")+FString::FromInt(J):FString()));
    }
    inline FName Suffix(FName Stem,const TCHAR* Detail){return Key(Stem,Detail);}
    inline V Same(double K0){return V(K0,K0,K0);}
    inline float Wave(float W){return FMath::Sin(W);}
    inline float Frac(float T){return T-FMath::FloorToFloat(T);}
    inline float Bell(float V0,float Mean,float Width)
    {float D=(V0-Mean)/Width;return FMath::Exp(-D*D);}
    inline float Blend(float T,float From,float To){return Smooth((T-From)/(To-From));}
    inline float InOut(float T,float A,float B,float C,float D){return Blend(T,A,B)*(1-Blend(T,C,D));}
    inline FLinearColor Linear(uint32 C){return FLinearColor::FromSRGBColor(FColor(C>>16,(C>>8)&255,C&255,255));}
    inline AActor* MountActor(UWorld* W,FName Tag,FVector At,ULevel* Level=nullptr)
    {
        FActorSpawnParameters Param;
        Param.OverrideLevel=Level;
        Param.SpawnCollisionHandlingOverride=ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
        AActor* A=W->SpawnActor<AActor>(Param);
        if(!A)return nullptr;
        USceneComponent* P=NewObject<USceneComponent>(A);
        P->SetMobility(EComponentMobility::Movable);
        A->SetRootComponent(P);
        P->SetWorldLocation(At);
        P->RegisterComponent();
        A->Tags.Add(Tag);
        A->SetActorEnableCollision(false);
        return A;
    }
    constexpr uint32 Coral=0xdd5858, Cherry=0x933754, Heel=0x552946, Wine=0x432039, Rose=0xff9671,
        Butter=0xffcc80, Marine=0x233c52, Milk=0xffefce, Sea=0x47acac, Mint=0x8fe1d2, Iron=0x44526a;
}