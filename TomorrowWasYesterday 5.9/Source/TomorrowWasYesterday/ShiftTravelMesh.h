#pragma once
#include "CoreMinimal.h"
#include "Components/SkeletalMeshComponent.h"
#include "ShiftTravelMesh.generated.h"

// An optical layer only. Board contact is supplied by the existing traversal
// solver. None of the pose, timing or transient blend data drives the capsule.
UCLASS(Transient)
class UShiftTravelMesh final : public USkeletalMeshComponent
{
    GENERATED_BODY()
public:
    void StagePose(FName Which);
    FVector DeckUp = FVector::UpVector;
    double Tuck = 0.;
    bool OnDeck = true;
    bool Travelling = false;
    double LipAbove=0.,RailDepth=30.,RungWeight=0.,Dismount=0.;
    FVector Displacement=FVector::ZeroVector;
    double PalmDrop = 0.;
    virtual void FinalizeBoneTransform() override;
private:
    TArray<FTransform> LastSample, DeparturePose;
    FName ActiveMove;
    double SwitchedAt = 0., Fade = 0.;
    double PreviousDrop = 0., LastFootTime = 0.;
    bool WasGoing = false;
    void LeaveRungs(TArray<FTransform>& Bones);
    void OnRungs(TArray<FTransform>& Bones,double Weight);
    void SettleFeet(TArray<FTransform>& Bones);
};
