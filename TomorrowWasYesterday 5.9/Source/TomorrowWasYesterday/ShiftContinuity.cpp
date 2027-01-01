#include "ShiftDirector.h"
#include "ShiftOffice.h"
#include "Engine/Light.h"

using namespace OfficeBP;
namespace
{
    FName ReadLabel(UObject* Source,FName Field)
    {
        if(!IsValid(Source))return NAME_None;
        if(auto* P=FindFProperty<FNameProperty>(Source->GetClass(),Field))
            return P->GetPropertyValue_InContainer(Source);
        if(auto* P=FindFProperty<FStrProperty>(Source->GetClass(),Field))
            return FName(*P->GetPropertyValue_InContainer(Source));
        return NAME_None;
    }
    constexpr const TCHAR* RoomBanks[]={ TEXT("OfficeMeetingCeiling"),TEXT("OfficeRestroomCeiling"),TEXT("OfficePrintCeiling"),
                                        TEXT("OfficeDirectorCeiling"),TEXT("OfficeWorkCeiling"),TEXT("OfficeDayCeiling") };
}
// Save targets by authored office IDs. Actor names and PIE object pointers are
// intentionally never serialized. The opening sequence owns its own article.
void AShiftDirector::CaptureArticles()
{
    R.Props.Reset();
    R.PropsUsed.Reset();
    R.PropSteps.Reset();
    for(auto A:Articles)
    {
        if(!IsValid(A))continue;
        const int Count=Number(A,"InteractionCount");
        if(!Count)continue;
        const FName ID=ReadLabel(A,"PropKey");
        auto* Subject=ReadObject<AActor>(A,"Subject");
        if(ID.IsNone()||!Subject||!Subject->GetRootComponent()||ID=="room_id_badge")continue;
        R.PropsUsed.Add(ID,Count);
        R.PropSteps.Add(ID,int32(Number(A,"StepIndex")));
        R.Props.Add(ID.ToString(),Subject->GetRootComponent()->GetRelativeTransform());
    }
    R.Circuits.Reset();
    for(auto A:Ceiling)
    {
        if(!IsValid(A)||!A->IsA<ALight>())continue;
        for(auto Name:RoomBanks)if(A->ActorHasTag(Name))
            R.Circuits.Add(Name,!A->IsHidden());
    }
    for(int j=0;j<Lamps.Num();++j)
    {
        auto A=Lamps[j];
        FName Tag=ReadLabel(A,"Circuit");
        if(auto* Trigger=ReadObject<AActor>(A,"Rocker"))
            R.SwitchTilt.Add(Tag,Trigger->GetRootComponent()->GetRelativeRotation().Pitch);
        if(R.Circuits.FindRef(Tag))R.LampMask|=1<<j;
    }
}
void AShiftDirector::RestoreArticles()
{
    for(auto A:Articles)
    {
        if(!IsValid(A))continue;
        const FName ID=ReadLabel(A,"PropKey");
        if(ID.IsNone()||!R.PropsUsed.Contains(ID))continue;
        auto* Subject=ReadObject<AActor>(A,"Subject");
        if(auto* Saved=R.Props.Find(ID.ToString()); Saved && Subject && Subject->GetRootComponent())
        {
            if(Subject->GetRootComponent()->Mobility==EComponentMobility::Movable)
                Subject->GetRootComponent()->SetRelativeTransform(*Saved,false,nullptr,ETeleportType::TeleportPhysics);
            Put(A,"StepIndex",R.PropSteps.FindRef(ID));Put(A,"InteractionCount",R.PropsUsed.FindRef(ID));
            Put(A,"NextClickAt",0);
        }
    }
    if(R.Circuits.IsEmpty())return;
    for(auto A:Ceiling)
    {
        if(!IsValid(A))continue;
        for(auto Label:RoomBanks)
        {
            if(!A->ActorHasTag(Label))continue;
            auto* Powered=R.Circuits.Find(Label);
            if(!Powered)continue;
            A->SetActorHiddenInGame(!*Powered);
            if(A->ActorHasTag("OfficeDayCeiling")&&A->GetRootComponent())
                A->GetRootComponent()->SetVisibility(*Powered,true);
        }
    }
    for(auto A:Lamps)
    {
        FName Tag=ReadLabel(A,"Circuit");
        auto* Trigger=ReadObject<AActor>(A,"Rocker");
        if(Trigger && R.SwitchTilt.Contains(Tag))
        {
            auto Angle=Trigger->GetRootComponent()->GetRelativeRotation();
            Angle.Pitch=R.SwitchTilt.FindRef(Tag);
            Trigger->GetRootComponent()->SetRelativeRotation(Angle);
        }
    }
    for(TActorIterator<AActor> It(GetWorld());It;++It)
    {
        AActor* A=*It;
        if(R.Circuits.Contains("OfficeDayCeiling"))
            WriteFlag(A,"DayLampsOn",R.Circuits.FindRef("OfficeDayCeiling"));
        if(R.Circuits.Contains("OfficeWorkCeiling")&&A->FindFunction("RefreshLightingPanel"))
            WriteFlag(A,"LightsOff",!R.Circuits.FindRef("OfficeWorkCeiling"));
    }
}
