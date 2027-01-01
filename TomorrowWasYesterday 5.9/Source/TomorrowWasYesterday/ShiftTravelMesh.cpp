#include "ShiftTravelMesh.h"
#include "Engine/SkeletalMesh.h"
#include "Engine/World.h"

void UShiftTravelMesh::StagePose(FName Which)
{
    // Switching between the still and striding takes of the same carry also
    // needs a short transition. Never advance, delay or rewind the journey.
    const bool Braking = Which=="Port" && WasGoing!=Travelling;
    WasGoing=Travelling;
    if(ActiveMove==Which&&!Braking)return;
    SwitchedAt=GetWorld()->GetTimeSeconds();
    Fade=Which=="Rungs" || ActiveMove=="Rungs" ? .089 :
         Which=="Spring" || ActiveMove=="Spring" ? .079 :
         Which=="Port" && ActiveMove!="Port" ? .228 :
         Which=="Breathe" || Which=="Look" ? .147 : .104;
    DeparturePose=LastSample;
    ActiveMove=Which;
}

void UShiftTravelMesh::FinalizeBoneTransform()
{
    // Single-node clips have finished evaluating by this point. Work in
    // local bone space, before the visibility buffer flips and sockets update.
    if(bNeedToFlipSpaceBaseBuffers && !ActiveMove.IsNone() && GetSkeletalMeshAsset())
    {
        auto& PoseNow=GetEditableComponentSpaceTransforms();
        const auto& Basis=GetSkeletalMeshAsset()->GetRefSkeleton();
        const int32 Count=Basis.GetNum();
        if(Count>0 && PoseNow.Num()==Count)
        {
            const double S=FMath::Clamp((GetWorld()->GetTimeSeconds()-SwitchedAt)/Fade,0.,1.);
            const bool Transit=S<1. && DeparturePose.Num()==Count;
            const float W=float(S*S*(3.-2.*S));
            LastSample.SetNumUninitialized(Count);
            for(int32 I=Count-1;I>=0;--I)
            {
                const int32 J=Basis.GetParentIndex(I);
                const FTransform Relative=J<0?PoseNow[I]:PoseNow[I].GetRelativeTransform(PoseNow[J]);
                if(Transit)LastSample[I].Blend(DeparturePose[I],Relative,W);
                else LastSample[I]=Relative;
            }
            if(Transit)
            {
                for(int32 I=0;I<Count;++I)
                {
                    const int32 J=Basis.GetParentIndex(I);
                    PoseNow[I]=J<0?LastSample[I]:LastSample[I]*PoseNow[J];
                    PoseNow[I].NormalizeRotation();
                }
            }
            PalmDrop=0.;
            if((OnDeck && DeckUp.Z>.68) || Tuck>.0001)SettleFeet(PoseNow);
            else PreviousDrop=0.;
            if(ActiveMove=="Rungs"&&RungWeight>.0001)OnRungs(PoseNow,RungWeight);
            else if(ActiveMove=="Spring"&&Dismount>0.&&Dismount<.92)LeaveRungs(PoseNow);
        }
    }
    Super::FinalizeBoneTransform();
}

namespace
{
    struct FStrideLeg
    {
        int32 Hip,Knee,Foot;
        FVector U,L,Goal;
        double Upper,Lower;
        FQuat Shoe;
    };
    FQuat FromTo(FVector A,FVector B)
    {
        return FQuat::FindBetweenNormals(A.GetSafeNormal(),B.GetSafeNormal()).GetNormalized();
    }
}

void UShiftTravelMesh::OnRungs(TArray<FTransform>& Bones,double Weight)
{
    // Positions in character space. During the last three pulls the hands
    // transfer onto the split ends of the brass bars, leaving the middle
    // clear for the shoulders. Neither this reach nor the lean moves a pawn.
    const auto& Ref=GetSkeletalMeshAsset()->GetRefSkeleton();
    auto Soft=[](double X)
    {
        const double U=FMath::Clamp(X,0.,1.);
        return U*U*(3.-2.*U);
    };
    const FVector Back(-19.82*Weight,0.,-.24*Weight);
    const FQuat Pitch(FVector::RightVector,FMath::DegreesToRadians(18.02*Weight));
    const FVector Pivot(0.,0.,78.);
    for(auto& P:Bones)
    {
        P.SetLocation(Pivot+Back+Pitch.RotateVector(P.GetLocation()-Pivot));
        P.SetRotation((Pitch*P.GetRotation()).GetNormalized());
    }
    for(int32 I=0;I<4;I++)
    {
        const bool Hand=I<2;
        const bool Left=I%2==0;
        const double Side=Left?-1.:1.;
        static const FName Ends[]={TEXT("hand_L"),TEXT("hand_R"),TEXT("foot_L"),TEXT("foot_R")};
        int32 K=GetBoneIndex(Ends[I]);
        if(K==INDEX_NONE)continue;
        const int32 Mid=Ref.GetParentIndex(K);
        if(Mid==INDEX_NONE)continue;
        const int32 Base=Ref.GetParentIndex(Mid);
        if(Base==INDEX_NONE)continue;
        const FVector A=Bones[Base].GetLocation(),M=Bones[Mid].GetLocation(),B=Bones[K].GetLocation();
        const FVector Prox=M-A,Dist=B-M;
        const double L0=Prox.Size(),L1=Dist.Size();
        FVector Target=Pivot+Pitch.UnrotateVector(B-Back-Pivot);
        FQuat Hook=FQuat::Identity;
        if(Hand)
        {
            const double Above=Target.Z-LipAbove-1.;
            const double Wide=Soft((Above-1.)/35.);
            const double Landing=Soft((Above-113.)/29.);
            Target.X+=(RailDepth-34.42);
            Target.Y+=Side*(3.7+12.57*Wide);
            Target.Z=FMath::Min(Target.Z-.26, LipAbove+121.);
            Target.X=FMath::Lerp(Target.X,RailDepth-4.8,Landing);
            // Roll the pads over the brass. Leave the thumb on the underside.
            Hook=FQuat(FVector::ForwardVector,FMath::DegreesToRadians(37.*Side*Weight));
        }
        else
        {
            Target.X+=RailDepth-30.54;
        }
        Target=FMath::Lerp(B,Target,Weight);
        const FVector Line=Target-A;
        const FVector Axis=Line.GetSafeNormal();
        const double Length=FMath::Clamp(Line.Size(),FMath::Abs(L0-L1)+.005,L0+L1-.083);
        const double Along=(L0*L0-L1*L1+Length*Length)/(2.*Length);
        const double Bend=FMath::Sqrt(FMath::Max(0.,L0*L0-Along*Along));
        // Splay the knees, instead of feeding them through the next step.
        FVector Pole=Hand?FVector(-.64,.57*Side,-.83):FVector(1.,.342*Side,0.);
        if(Weight<1.)
        {
            auto Prev=FVector::VectorPlaneProject(Prox,Axis).GetSafeNormal();
            Pole=FMath::Lerp(Prev,Pole,Weight);
        }
        auto Normal=FVector::VectorPlaneProject(Pole,Axis).GetSafeNormal();
        if(Normal.IsNearlyZero())continue;
        FVector Hinge=A+Axis*Along+Normal*Bend;
        FVector End=A+Axis*Length;
        Bones[Base].SetRotation((FromTo(Prox,Hinge-A)*Bones[Base].GetRotation()).GetNormalized());
        Bones[Mid].SetLocation(Hinge);
        Bones[Mid].SetRotation((FromTo(Dist,End-Hinge)*Bones[Mid].GetRotation()).GetNormalized());
        Bones[K].SetLocation(End);
        Bones[K].SetRotation((Hook*Pitch.Inverse()*Bones[K].GetRotation()).GetNormalized());
        for(int32 Child=K+1;Child<Bones.Num();Child++)
            if(Ref.BoneIsChildOf(Child,K)) Bones[Child]=LastSample[Child]*Bones[Ref.GetParentIndex(Child)];
    }
    // A dismount blends from the solved grip, not the incoming authored take.
    for(int32 I=Bones.Num()-1;I>=0;--I)
    {
        const int32 P=Ref.GetParentIndex(I);
        LastSample[I]=P<0?Bones[I]:Bones[I].GetRelativeTransform(Bones[P]);
    }
}

void UShiftTravelMesh::LeaveRungs(TArray<FTransform>& Bones)
{
    // First push off the two brass returns, then fold both elbows through
    // the opening. Relax into the free spring take on the far side only.
    auto E=[this](double A,double B)
    {
        const double X=FMath::Clamp((Dismount-A)/(B-A),0.,1.);
        return X*X*(3.-2.*X);
    };
    const double Push=E(.005,.208),Release=E(.11,.235),Fall=E(.282,.66),Wide=E(.58,.919);
    const auto& Ref=GetSkeletalMeshAsset()->GetRefSkeleton();
    for(int32 Side:{-1,1})
    {
        const int32 Hand=GetBoneIndex(Side<0?TEXT("hand_L"):TEXT("hand_R"));
        if(Hand==INDEX_NONE)continue;
        const int32 Mid=Ref.GetParentIndex(Hand);
        if(Mid==INDEX_NONE)continue;
        const int32 Root=Ref.GetParentIndex(Mid);
        if(Root==INDEX_NONE)continue;
        FVector A=Bones[Root].GetLocation(),M=Bones[Mid].GetLocation(),B=Bones[Hand].GetLocation();
        FVector Prox=M-A,Dist=B-M;
        double L0=Prox.Size(),L1=Dist.Size();
        const double HoldX=RailDepth-5.28-Displacement.X;
        const double Float=120.82+6.13*Push-Displacement.Z;
        const double Advance=Side<0?33.:22.;
        const double Reach=Side<0?125.:102.;
        FVector Open(FMath::Lerp(HoldX,Advance,Release),Side*FMath::Lerp(31.19,13.96,E(.003,.14)),FMath::Lerp(Float,Reach,Fall));
        FVector Goal=FMath::Lerp(Open,B,Wide);
        const FVector Axis=(Goal-A).GetSafeNormal();
        double Length=FMath::Clamp((Goal-A).Size(),FMath::Abs(L0-L1)+.04,L0+L1-.061);
        double Along=(L0*L0-L1*L1+Length*Length)/(2.*Length);
        double Bend=FMath::Sqrt(FMath::Max(0.,L0*L0-Along*Along));
        const FVector StartPole(-.64,.57*Side,-.83);
        const FVector Forward(-.295,.026*Side,-1.);
        const FVector OldPole=FVector::VectorPlaneProject(Prox,Axis).GetSafeNormal();
        const FVector Pole=FMath::Lerp(FMath::Lerp(StartPole,Forward,E(.002,.098)),OldPole,Wide);
        auto Normal=FVector::VectorPlaneProject(Pole,Axis).GetSafeNormal();
        if(Normal.IsNearlyZero())continue;
        const FVector Hinge=A+Axis*Along+Normal*Bend,End=A+Axis*Length;
        Bones[Root].SetRotation((FromTo(Prox,Hinge-A)*Bones[Root].GetRotation()).GetNormalized());
        Bones[Mid].SetLocation(Hinge);
        Bones[Mid].SetRotation((FromTo(Dist,End-Hinge)*Bones[Mid].GetRotation()).GetNormalized());
        Bones[Hand].SetLocation(End);
        for(int32 Child=Hand+1;Child<Bones.Num();Child++)
            if(Ref.BoneIsChildOf(Child,Hand))Bones[Child]=LastSample[Child]*Bones[Ref.GetParentIndex(Child)];
    }
}

void UShiftTravelMesh::SettleFeet(TArray<FTransform>& Bones)
{
    // The published skeleton uses cm. Keep the skin, both limb lengths and
    // pelvis axis intact. Match the rendered plane including the book flap.
    if(Tuck<.0001 && DeckUp.Z>.99999 && PreviousDrop>-.05)return;
    const auto& Ref=GetSkeletalMeshAsset()->GetRefSkeleton();
    FStrideLeg C[2];
    double LowerBody=0.;
    const bool Jumping=Tuck>.0001;
    const auto Roll=Jumping?FQuat::Identity:FromTo(FVector::UpVector,DeckUp);
    for(int32 I=0;I!=2;++I)
    {
        auto& L=C[I];
        L.Foot=GetBoneIndex(I?TEXT("foot_L"):TEXT("foot_R"));
        if(L.Foot<0)return;
        L.Knee=Ref.GetParentIndex(L.Foot);
        if(L.Knee<0)return;
        L.Hip=Ref.GetParentIndex(L.Knee);
        if(L.Hip<0)return;
        const auto H=Bones[L.Hip].GetLocation(),K=Bones[L.Knee].GetLocation(),A=Bones[L.Foot].GetLocation();
        L.U=K-H;L.L=A-K; L.Upper=L.U.Size(); L.Lower=L.L.Size();
        if(L.Upper<15. || L.Lower<15. || L.Upper>65. || L.Lower>65.)return;
        L.Goal=A;
        if(Jumping)
        {
            // Counterpose the legs during a loaded leap. Both arms keep the
            // existing portfolio performance and the wrists stay together.
            const double Forward=I?17.:-19.;
            L.Goal.X=FMath::Lerp(A.X,Forward,Tuck);
            L.Goal.Z=FMath::Lerp(A.Z,I?28.6:22.4,Tuck);
            L.Shoe=FQuat(FVector::RightVector,FMath::DegreesToRadians((I?5.:27.)*Tuck));
        }
        else
        {
            L.Goal.Z+=(-A.X*DeckUp.X-A.Y*DeckUp.Y)/DeckUp.Z;
            L.Shoe=Roll;
            double Reach=L.Upper+L.Lower-.24;
            const FVector V=L.Goal-H;
            const double Room=FMath::Sqrt(FMath::Max(1.,Reach*Reach-V.SizeSquared2D()));
            LowerBody=FMath::Min(LowerBody,Room+V.Z);
        }
    }
    // Allow for the *next* planted step as well. Lowering the centre of
    // mass just when the back ankle runs out of reach created a bob each
    // half cycle, most visible on the incline that leads to the birthday.
    const double Striding=(ActiveMove=="Sprint"||ActiveMove=="Walk"||(ActiveMove=="Port"&&Travelling))?1.:0.;
    const double Factor=Striding?FMath::Clamp((GetWorld()->GetTimeSeconds()-SwitchedAt)/Fade,.0,1.):0.;
    const double Allowance=(ActiveMove=="Sprint"?31.:21.)*FMath::Abs(DeckUp.X)+6.8*FMath::Abs(DeckUp.Y);
    const double GoalDrop=Jumping?0.:FMath::Clamp(FMath::Min(LowerBody,-Allowance*Factor),-13.,0.);
    PalmDrop=FMath::Min(GoalDrop,PreviousDrop+FMath::Min(2.1,78.*FMath::Max(0.,GetWorld()->GetTimeSeconds()-LastFootTime)));
    PreviousDrop=PalmDrop;
    LastFootTime=GetWorld()->GetTimeSeconds();
    if(PalmDrop<-.0001)for(FTransform& P:Bones)P.AddToTranslation(FVector(0,0,PalmDrop));
    for(auto& L:C)
    {
        const auto H=Bones[L.Hip].GetLocation();
        const FVector Line=L.Goal-H;
        const auto Axis=Line.GetSafeNormal();
        const double Length=FMath::Clamp(Line.Size(),FMath::Abs(L.Upper-L.Lower)+.015,L.Upper+L.Lower-.015);
        const double Lead=(L.Upper*L.Upper-L.Lower*L.Lower+Length*Length)/(2.*Length);
        const double Bend=FMath::Sqrt(FMath::Max(0.,L.Upper*L.Upper-Lead*Lead));
        // Keep knees forward, even when an authored leg is nearly extended.
        FVector Pole=FVector::VectorPlaneProject(FVector(1.,L.Goal.Y>0?.14:-.14,0.),Axis).GetSafeNormal();
        const FVector K=H+Axis*Lead+Pole*Bend;
        const FVector End=H+Axis*Length;
        Bones[L.Hip].SetRotation((FromTo(L.U,K-H)*Bones[L.Hip].GetRotation()).GetNormalized());
        Bones[L.Knee].SetLocation(K);
        Bones[L.Knee].SetRotation((FromTo(L.L,End-K)*Bones[L.Knee].GetRotation()).GetNormalized());
        Bones[L.Foot].SetLocation(End);
        Bones[L.Foot].SetRotation((L.Shoe*Bones[L.Foot].GetRotation()).GetNormalized());
        // The source rig terminates at the shoe. Propagate any later toe
        // attachments if a future imported skeleton extends it.
        for(int32 I=L.Foot+1;I<Bones.Num();++I)
            if(Ref.BoneIsChildOf(I,L.Foot))Bones[I]=LastSample[I]*Bones[Ref.GetParentIndex(I)];
    }
#if !UE_BUILD_SHIPPING
    static const bool Proof=FParse::Param(FCommandLine::Get(),TEXT("StoryFeet"));
    if(Proof)UE_LOG(LogTemp,Display,TEXT("Stride | %s,%.3f,%.3f,%.3f,%.3f,%.3f,%.3f,%.3f,%.3f"),
        *ActiveMove.ToString(),Tuck,DeckUp.Z,PalmDrop,FVector::Dist(Bones[C[0].Foot].GetLocation(),C[0].Goal),
        FVector::Dist(Bones[C[1].Foot].GetLocation(),C[1].Goal),Bones[C[0].Foot].GetLocation().Z,C[0].Upper,C[0].Lower);
#endif
}
