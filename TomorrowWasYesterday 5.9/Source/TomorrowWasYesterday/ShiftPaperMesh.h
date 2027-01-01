#pragma once
#include "CoreMinimal.h"
#include "Components/MeshComponent.h"
#include "ShiftPaperMesh.generated.h"

namespace OfficePress { struct Batch; }
struct FShiftImprint;

// Immutable unlit stage dressing. Its transform can still move with the
// mechanism. Interactive surfaces with editable vertices use regular PMCs.
UCLASS(Transient)
class UShiftPaperMesh final : public UMeshComponent
{
    GENERATED_BODY()
public:
    UShiftPaperMesh();
    void TakeSheet(OfficePress::Batch& Sheet);
    virtual int32 GetNumMaterials() const override {return 1;}
    virtual FBoxSphereBounds CalcBounds(const FTransform& Transform) const override;
    virtual FPrimitiveSceneProxy* CreateSceneProxy() override;
private:
    TSharedPtr<const FShiftImprint,ESPMode::ThreadSafe> Print;
    FBoxSphereBounds Local=FBoxSphereBounds(ForceInitToZero);
};
