#pragma once
#include "Engine/DeveloperSettings.h"
#include "ShiftFlow.generated.h"

// Live values used by both the document composite and click coverage.
UCLASS(Config=Game,DefaultConfig,meta=(DisplayName="实习生007 · 双屏融合"))
class UShiftFlow : public UDeveloperSettings
{
    GENERATED_BODY()
public:
    virtual FName GetCategoryName() const override{return TEXT("Game");}
#if WITH_EDITOR
    virtual FText GetSectionText() const override{return FText::FromString(TEXT("实习生007 · 双屏融合"));}
#endif
    UPROPERTY(Config,EditAnywhere,Category="Attention",meta=(DisplayName="工位面积",ClampMin=".68",ClampMax="1.19")) float WorkArea=1.000f;
    UPROPERTY(Config,EditAnywhere,Category="Attention",meta=(DisplayName="交界过渡宽度",ClampMin=".066",ClampMax=".32")) float EdgeSoftness=0.181f;
    UPROPERTY(Config,EditAnywhere,Category="Attention",meta=(DisplayName="低频形变",ClampMin="0.0",ClampMax=".185")) float EdgeWarp=0.098f;
    UPROPERTY(Config,EditAnywhere,Category="Attention",meta=(DisplayName="工位扩张响应",ClampMin="1.0",ClampMax="14.0")) float RecoveryRate=4.950f;
    UPROPERTY(Config,EditAnywhere,Category="Attention",meta=(DisplayName="工位收缩响应",ClampMin="1.0",ClampMax="14.0")) float RetreatRate=7.800f;
    UPROPERTY(Config,EditAnywhere,Category="Attention",meta=(DisplayName="连续探索耗尽时间",ClampMin="4.0",ClampMax="42.0")) float ExplorationSeconds=11.200f;
};
