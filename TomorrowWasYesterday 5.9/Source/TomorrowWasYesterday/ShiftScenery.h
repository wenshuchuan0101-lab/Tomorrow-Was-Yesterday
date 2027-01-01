#pragma once
#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "ShiftScenery.generated.h"
struct FStreamableHandle;
class AShiftDirector;
class UStaticMeshComponent;
class USkeletalMeshComponent;
class UMaterialInstanceDynamic;
class UPointLightComponent;
class ULocalLightComponent;
class UProceduralMeshComponent;
class UInstancedStaticMeshComponent;
class UAnimationAsset;

// Every piece is rooted in the office, the streamed interior or a self-contained
// diorama. A diorama is released as a unit when the player returns to the desk.
UCLASS()
class AShiftScenery : public AActor
{
    GENERATED_BODY()
public:
    AShiftScenery();
    UPROPERTY(Transient) TObjectPtr<AShiftDirector> Dir;
    UPROPERTY(Transient) TMap<FName,TObjectPtr<USceneComponent>> Parts;
    UPROPERTY(Transient) TMap<FName,TObjectPtr<UStaticMesh>> Assets;
    UPROPERTY(Transient) TMap<FName,TObjectPtr<UMaterialInstanceDynamic>> Paints;
    UPROPERTY(Transient) TMap<FName,TObjectPtr<UAnimationAsset>> Clips;
    UPROPERTY(Transient) TMap<FName,TObjectPtr<USkeletalMeshComponent>> Performers;
    UPROPERTY(Transient) TArray<TObjectPtr<USceneComponent>> Scene;
    UPROPERTY(Transient) TArray<TObjectPtr<USceneComponent>> Living;
    UPROPERTY(Transient) TArray<TObjectPtr<AActor>> Objects;
    TWeakObjectPtr<AActor> CounterPress;
    TArray<TWeakObjectPtr<UStaticMeshComponent>> FileProxies;
    TArray<TWeakObjectPtr<ULocalLightComponent>> DeskOffscreen,DeskFill;
    void DeskSpill(bool DuringCapture);
    UPROPERTY(Transient) TArray<TObjectPtr<AActor>> BinParts;
    UPROPERTY(Transient) TObjectPtr<AActor> InnerRoot;
    UPROPERTY(Transient) TObjectPtr<AActor> EchoRoot;
    UPROPERTY(Transient) TObjectPtr<class ULevelStreamingDynamic> PageStream;
    UPROPERTY(Transient) TObjectPtr<UMaterialInstanceDynamic> Flow;
    UPROPERTY(Transient) TObjectPtr<class UTextureRenderTarget2D> DeskLayer;
    UPROPERTY(Transient) TObjectPtr<class USceneCaptureComponent2D> DeskEye;
    UPROPERTY(Transient) TMap<FName,TObjectPtr<class UTexture2D>> Papers;
    int32 ChapterSet=-1;
    bool LoadingChapter=false;
    double RequestedAt=0;
    void LeaveChapter();
    UPROPERTY(Transient) TObjectPtr<AActor> Scope;
    UPROPERTY(Transient) TObjectPtr<USceneComponent> Anchor;
    UPROPERTY(Transient) TObjectPtr<USkeletalMeshComponent> Loom;
    UPROPERTY(Transient) TObjectPtr<USkeletalMeshComponent> Lens;
    UPROPERTY(Transient) TObjectPtr<USkeletalMeshComponent> Boss;
    UPROPERTY(Transient) TObjectPtr<USkeletalMeshComponent> Finch;
    UPROPERTY(Transient) TMap<FString,TObjectPtr<UInstancedStaticMeshComponent>> Batches;
    UPROPERTY(Transient) TObjectPtr<class UMaterialInstanceDynamic> InkPass;
    TMap<FName,FTransform> Rest;
    TMap<FName,float> Times;
    TMap<FName,FName> CurrentClips;
    TMap<FName,FVector> Homes;
    TArray<FVector> Way;
    TArray<FVector> Fold;
    TArray<int32> FaceLast;
    FVector Mount=FVector(0,0,-12288), Studio=FVector(128000,0,0);
    int32 SceneKey=-1;
    float LastT=0,Placed=0;
    bool Ready=false,InsideReady=false;
    void Install(AShiftDirector* Controller);
    void Update(float Dt);
    void CreateOffice();
    void PrimeScenes();
    void PrimeFlight();
    void PrimeInterior(bool Immediate);
    void CreateBuilding(int32 Pass);
    int32 InnerPass=0;
    int32 HarborStrip=-1;
    FRandomStream HarborPattern;
    TSharedPtr<FStreamableHandle> Backstage,PaperStock,BirdStock;
    void BuildReceivers();
    void Watchmaker(bool Assemble,float Dt=0);
    void SpeakToReceivers(float Dt);
    void Motion(float Dt);
    void CastOffice();
    void WitnessSpools(bool Build,float Dt=0);
    void InstallSleeve();
    void AcceptPass();
    UPROPERTY(Transient) TObjectPtr<USkeletalMeshComponent> Sleeve;
    UPROPERTY(Transient) TObjectPtr<class UCameraComponent> MeetingLens;
    UPROPERTY(Transient) TArray<TObjectPtr<UStaticMeshComponent>> PaperHand;
    bool HasLean=false;
    void AnimateStaff(float Dt);
    void BuildAct();
    void StageAct(float Dt);
    void FoldSet();
    void PrepareEnding();
    void Flight(float Dt);
    void FocusCamera(FVector Position,FVector Target,float Fov=58.f,float Slow=0);
    USceneComponent* Root(FName Name,FVector Pos,FRotator Rot=FRotator::ZeroRotator,USceneComponent* Parent=nullptr);
    UStaticMeshComponent* Piece(FName Name,FName Shape,FVector Pos,FVector Size,uint32 Color,FRotator Rot=FRotator::ZeroRotator,USceneComponent* Parent=nullptr,float Glow=0);
    UMaterialInstanceDynamic* ColorFor(uint32 Color,float Glow=0);
    UStaticMesh* ShapeFor(FName Name);
    UPointLightComponent* GlowAt(FName Name,FVector At,uint32 Color,float Flux,float Radius,USceneComponent* Parent=nullptr);
    USkeletalMeshComponent* ActorBody(FName Name,const FString& Path,FVector Pos,FRotator Rot,USceneComponent* Parent=nullptr);
    void Perform(FName Name,FName Clip,float Time,float Rate=1.f,bool Loop=true);
    void Flex(FName Name,TArray<FVector> Points,float Radius,uint32 Tone,float Glow=0,float Pulse=0,float Time=0,USceneComponent* Parent=nullptr);
    void Track(USceneComponent* C,FName Name,USceneComponent* Parent);
    void Pose(FName Name,FVector Delta,FRotator Spin=FRotator::ZeroRotator,FVector Scale=FVector::OneVector);
    void Tint(FName Name,uint32 Tone,float Glow=0);
    void Hide(FName Name,bool Invisible);
    void ChangeRoot(AActor* Who);
    FVector LocalEye() const;
    void MouthRig(FName Name,FVector At,FRotator Aim,float Scale,USceneComponent* Parent=nullptr);
    void MoveMouth(FName Name,float Amount,float Chew);
    void EyeRig(FName Name,FVector At,FRotator Aim,float Scale,USceneComponent* Parent=nullptr);
    void MoveEye(FName Name,float Amount,FVector Target,float Pupil=1);
    void PaperBird(FName Name,FVector At,float Size,uint32 Wing,uint32 Back,USceneComponent* Parent=nullptr);
    void Flap(FName Name,float T,float Strength=1.f);
    void OfficePaper(FName Name,FVector At,FRotator Orientation,float Width,uint32 Hue,USceneComponent* Parent=nullptr);
    virtual void EndPlay(const EEndPlayReason::Type Reason) override;
};
