#pragma once
// Small adapter for the pre-existing Blueprint assets. No generated class paths are
// hard-coded into save data. The identifiers below are tags from the original map.
#include "CoreMinimal.h"
#include "UObject/UnrealType.h"
#include "EngineUtils.h"
#include "Components/SceneComponent.h"
#include "GameFramework/Actor.h"

namespace OfficeBP
{
    template<class T> T* ReadObject(UObject* Obj,FName Field)
    {
        if(!IsValid(Obj)) return nullptr;
        auto* P=FindFProperty<FObjectPropertyBase>(Obj->GetClass(),Field);
        return P ? Cast<T>(P->GetObjectPropertyValue_InContainer(Obj)) : nullptr;
    }
    inline void Assign(UObject* Obj,FName Field,UObject* Value)
    {
        if(!IsValid(Obj))return;
        if(auto* P=FindFProperty<FObjectPropertyBase>(Obj->GetClass(),Field))
            if(!Value || Value->IsA(P->PropertyClass)) P->SetObjectPropertyValue_InContainer(Obj,Value);
    }
    inline bool Flag(const UObject* Obj,FName Key)
    {
        if(!IsValid(Obj))return false;
        auto* P=FindFProperty<FBoolProperty>(Obj->GetClass(),Key);
        return P && P->GetPropertyValue_InContainer(Obj);
    }
    inline void WriteFlag(UObject* Obj,FName Key,bool State)
    {
        if(IsValid(Obj)) if(auto* P=FindFProperty<FBoolProperty>(Obj->GetClass(),Key))P->SetPropertyValue_InContainer(Obj,State);
    }
    inline double Number(const UObject* Obj,FName Key,double Default=0)
    {
        if(IsValid(Obj)) if(auto* P=FindFProperty<FNumericProperty>(Obj->GetClass(),Key))
        {
            auto* Value=P->ContainerPtrToValuePtr<void>(Obj);
            return P->IsInteger()?static_cast<double>(P->GetSignedIntPropertyValue(Value)):P->GetFloatingPointPropertyValue(Value);
        }
        return Default;
    }
    inline void Put(UObject* Obj,FName Key,double X)
    {
        if(IsValid(Obj)) if(auto* P=FindFProperty<FNumericProperty>(Obj->GetClass(),Key))
        {
            auto* Value=P->ContainerPtrToValuePtr<void>(Obj);
            if(P->IsInteger()) P->SetIntPropertyValue(Value,static_cast<int64>(X));
            else P->SetFloatingPointPropertyValue(Value,X);
        }
    }
    template<class T> T GetStruct(const UObject* Obj,FName Key,T Default)
    {
        if(IsValid(Obj)) if(auto* P=FindFProperty<FStructProperty>(Obj->GetClass(),Key))
            if(P->Struct==TBaseStructure<T>::Get())return *P->ContainerPtrToValuePtr<T>(Obj);
        return Default;
    }
    template<class T> void SetStruct(UObject* Obj,FName Key,const T& Value)
    {
        if(IsValid(Obj)) if(auto* P=FindFProperty<FStructProperty>(Obj->GetClass(),Key))
            if(P->Struct==TBaseStructure<T>::Get()) *P->ContainerPtrToValuePtr<T>(Obj)=Value;
    }
    inline bool Call(UObject* Obj,FName Func)
    {
        if(!IsValid(Obj))return false;
        UFunction* Fn=Obj->FindFunction(Func);
        if(!Fn || Fn->NumParms!=0)
        {
            UE_LOG(LogTemp,Warning,TEXT("NightShift | Cannot call %s on %s"),*Func.ToString(),*GetNameSafe(Obj));
            return false;
        }
        Obj->ProcessEvent(Fn,nullptr);
        return true;
    }
    inline AActor* Tagged(UWorld* World,FName Tag)
    {
        for(TActorIterator<AActor> It(World);It;++It) if(It->ActorHasTag(Tag))return *It;
        return nullptr;
    }
    inline double Flat(FVector A,FVector B){return FVector::Dist2D(A,B);}
    inline float Smooth(float V) {V=FMath::Clamp(V,0.f,1.f);return V*V*(3.f-2.f*V);}
}
