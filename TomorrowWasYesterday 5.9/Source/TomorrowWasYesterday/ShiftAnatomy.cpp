#include "ShiftPieces.h"
#include "ShiftPuzzle.h"
#include "Animation/AnimSingleNodeInstance.h"
using namespace OfficeSet;
using ShiftPuzzle::Conduit;

void AShiftScenery::OfficePaper(FName Name,FVector At,FRotator Orientation,float Width,uint32 Hue,USceneComponent* Parent)
{
    auto* P=Root(Name,At,Orientation,Parent);
    auto Leaf=[&](FName Form,V A,V B,uint32 C,Rot R0=Rot::ZeroRotator)
    {Piece(NAME_None,Form,A*Width,B*Width,C,R0,P,.10f);};
    Leaf("Folio",{0,0,0},{1.24,1,.083},Hue);
    Leaf("Folio",{-.051,0,.065},{1.12,.89,.08},Milk);
    Leaf("Sheet",{.32,0,.116},{.155,.74,.026},Hue);
    Leaf("Sheet",{.52,0,.12},{.15,.28,.09},Marine);
    for(int i=0;i<4;i++)Leaf("Sheet",{.124-.116*i,-.042,.112},{.024,i==3?.35:.59,.015},0xaf9181);
    Leaf("Ring",{-.29,.213,.126},{.229,.229,.02},Coral);
    Leaf("Sheet",{-.28,.208,.131},{.034,.12,.015},Coral,Rot(0,-28,0));
}

void AShiftScenery::PaperBird(FName Name,FVector At,float Size,uint32 Wing,uint32 Back,USceneComponent* Parent)
{
    auto* N=Root(Name,At,Rot::ZeroRotator,Parent);
    auto F=[&](FName Id,FName Form,V A,V B,uint32 C,Rot R0,USceneComponent* Arm=nullptr)
    {Piece(Id,Form,A*Size,B*Size,C,R0,Arm?Arm:N,.34f);};
    F(NAME_None,"Pebble",{0,0,0},{.76,.215,.215},Wing,Rot(12,0,0));
    F(NAME_None,"Pear",{.266,0,.117},{.223,.195,.225},Wing,Rot(-27,0,0));
    F(NAME_None,"Fold",{.423,0,.129},{.158,.121,.047},0xf19249,Rot(-6,180,0));
    F(NAME_None,"Fold",{-.055,0,.016},{.71,.291,.143},Back,Rot(9,0,0));
    for(int i=0;i<2;i++)
    {
        float D=i?1.f:-1.f;
        auto* W=Root(Key(Name,TEXT("Arm"),i),V(0,D*.074,.016)*Size,Rot(0,0,-D*11),N);
        F(NAME_None,"Egg",{.31,.084*D,.172},{.039,.035,.038},Marine,Rot::ZeroRotator);
        F(NAME_None,"Fold",{-.479,D*.102,-.032},{.483,.123,.036},Back,Rot(-9,-11*D,0));
        F(NAME_None,"Wing",{-.108,D*.311,.021},{.493,.745,.094},Wing,Rot(14,8*D,i?0:180),W);
        F(NAME_None,"Fold",{-.226,D*.598,.008},{.524,.549,.036},Back,Rot(7,D*40,i?0:180),W);
        F(NAME_None,"Fold",{-.046,D*.349,.06},{.383,.581,.049},Wing,Rot(9,D*27,i?0:180),W);
    }
}
void AShiftScenery::Flap(FName Name,float T,float Strength)
{
    for(int I=0;I<2;++I)
    {
        const float S=I?1:-1;
        float Angle=Wave(T+S*.058f)*38+Wave(2*T+.4f)*6;
        Pose(Key(Name,TEXT("Arm"),I),V::ZeroVector,Rot(0,0,-S*(Angle*Strength+5)));
    }
}

// Receiving orifice. The two rows of ivory key caps follow separate jaws.
void AShiftScenery::MouthRig(FName Name,FVector At,FRotator Aim,float Scale,USceneComponent* Parent)
{
    auto* N=Root(Name,At,Aim,Parent);
    auto Add=[&](FName Tag,FName Form,V Pos,V Dim,uint32 Ink,Rot R0=Rot::ZeroRotator,USceneComponent* Part=nullptr)
    {Piece(Tag,Form,Pos*Scale,Dim*Scale,Ink,R0,Part?Part:N,.18f);};
    Add(Suffix(Name,TEXT("Gland")),"Bladder",{-10,0,0},{39,68,56},Cherry,Rot(12,0,0));
    Add(Suffix(Name,TEXT("Throat")),"Lens",{9.1,0,0},{12,52,29},0x3d1834);
    Add(Suffix(Name,TEXT("Tongue")),"Leaf",{15,-.6,-6},{4.6,35,15},0xff8085,Rot(-44,0,0));
    for(int i=0;i<2;i++)
    {
        float D=i?1.f:-1.f;
        auto* Jaw=Root(Key(Name,TEXT("Jaw"),i),V(0,0,D*1.7)*Scale,Rot::ZeroRotator,N);
        Add(NAME_None,"Lip",{13.6,0,D*3.7},{15,63,14},Coral,Rot(0,0,i?0:180),Jaw);
        Add(NAME_None,"Lip",{17.2,0,D*3.2},{8,56,10},i?0xed6770:0xf3796d,Rot(0,0,i?0:180),Jaw);
        Add(NAME_None,"Seam",{18.5,0,D*6.35},{4.5,48,7},i?0xff9673:0xffad7e,Rot(0,0,i?0:180),Jaw);
        for(int J=-3;J<=3;J++)
        {
            float U=J/3.f;
            Add(NAME_None,"Tooth",{16.15-U*U*4,J*5.96,D*(.86-1.24*U*U)},{5.4,5.4,6.5-1.5*U*U},
                Milk,Rot(0,U*16,i?U*7:180-U*7),Jaw);
        }
        for(int j=0;j<3;j++)
        {
            Add(NAME_None,"Petal",{-2,D*(27+j*2.2),2.6+j*3},{12,10,39-j*4.6},j==1?Cherry:0xb7415a,Rot(30,j*4,D*(j*16+7)));
        }
        Add(NAME_None,"Egg",{6,29.1*D,-.5},{17,11,13},0xd34e59);
        Add(NAME_None,"Egg",{12,30.3*D,2},{5,5,4.5},0xff9872);
    }
    Homes.Add(Name,FVector(Scale,0,0));
    MoveMouth(Name,.3f,0.f);
}
void AShiftScenery::MoveMouth(FName Name,float Amount,float Chew)
{
    float A=FMath::Clamp(Amount,0.f,1.f),S0=Homes.FindRef(Name).X;
    float S=1-.084f*A+Chew*.062f;
    for(int I=0;I<2;++I)
    {
        float D=I?1.f:-1.f;
        Pose(Key(Name,TEXT("Jaw"),I),V(-1.1*A,Chew*D,D*(9*A+1.1))*S0,Rot(D*6*A,0,Chew*D*2),{1,S,1});
    }
    Pose(Suffix(Name,TEXT("Tongue")),V(2*A-5,Chew*2,-4*A)*S0,Rot(12*Chew,0,0),{1.,1.,.03+.91*A});
    Pose(Suffix(Name,TEXT("Throat")),V::ZeroVector,Rot::ZeroRotator,{1.,S, .22+.81*A});
    Pose(Suffix(Name,TEXT("Gland")),V::ZeroVector,Rot::ZeroRotator,{1+Chew*.08,S,.81+A*.24});
}
void AShiftScenery::EyeRig(FName Name,FVector At,FRotator Aim,float Scale,USceneComponent* Parent)
{
    auto* N=Root(Name,At,Aim,Parent);
    auto Add=[&](FName Tag,FName Form,V Pos,V Dim,uint32 Ink,Rot R0=Rot::ZeroRotator,USceneComponent* Part=nullptr,float Glow=.22f)
    {Piece(Tag,Form,Pos*Scale,Dim*Scale,Ink,R0,Part?Part:N,Glow);};
    // Woven cable cuff and a lens barrel remain when the aperture shuts.
    Add(NAME_None,"Roll",{-11,0,0},{35,35,20},Marine,Rot(90,0,0));
    Add(NAME_None,"Pulse",{-5,0,0},{6,37,37},0x805371);
    Add(NAME_None,"Rim",{0,0,0},{12,43,34},Cherry);
    auto* Aperture=Root(Suffix(Name,TEXT("White")),V::ZeroVector,Rot::ZeroRotator,N);
    Add(NAME_None,"Lens",{4,0,0},{17,36,24},0xffdeb4,Rot::ZeroRotator,Aperture,.61f);
    auto* Iris=Root(Suffix(Name,TEXT("Iris")),V(12.5,0,0)*Scale,Rot::ZeroRotator,Aperture);
    Add(NAME_None,"Egg",{0,0,0},{5,18.5,20},0x623855,Rot::ZeroRotator,Iris);
    Add(Suffix(Name,TEXT("Signal")),"Pulse",{2.2,0,0},{1.3,14.7,15.2},0xf79562,Rot::ZeroRotator,Iris,.81f);
    Add(NAME_None,"Lens",{2.3,0,0},{2.2,10,12},0x1e2033,Rot::ZeroRotator,Iris);
    Add(NAME_None,"Egg",{3.2,2.8,3.8},{1.1,3.1,3.1},Milk,Rot::ZeroRotator,Iris,1.7f);
    for(int I=0;I<2;++I)
    {
        float D=I?1:-1;
        auto* Lid=Root(Key(Name,TEXT("Lid"),I),V(8,0,3.6*D)*Scale,Rot::ZeroRotator,N);
        Add(NAME_None,"Lid",{0,0,0},{15,41,17},I?0xd65b5d:0xbd4a61,Rot(0,0,I?0:180),Lid);
        Add(NAME_None,"Seam",{5.6,0,-D*3.8},{4,36,10.2},Heel,Rot(0,0,I?0:180),Lid);
        for(int J=-3;J<=3;J++)
            Add(NAME_None,"Leaf",{2.,J*4.85,(9-J*J*.37)*D},{5.,2.2,8.5},Heel,Rot(12,J*3,J*-8*D),Lid);
    }
    Homes.Add(Name,V(Scale,0,0));
}
void AShiftScenery::MoveEye(FName Name,float Amount,FVector Target,float Pupil)
{
    auto* P=Parts.FindRef(Name).Get();
    if(!P)return;
    float S=Homes.FindRef(Name).X;
    V Look=P->GetComponentTransform().InverseTransformPosition(Target+Mount).GetSafeNormal();
    float A=FMath::Clamp(Amount,.0f,1.f);
    Pose(Suffix(Name,TEXT("White")),V::ZeroVector,Rot::ZeroRotator,{1,1,.012+.988*A});
    Pose(Suffix(Name,TEXT("Iris")),V(-Look.Y*Look.Y*1.72,Look.Y*7.4,Look.Z*3.1)*S,
        Rot(Look.Z*16,Look.Y*28,0),Same(Pupil));
    for(int I=0;I<2;I++)
    {
        float D=I?1:-1;
        Pose(Key(Name,TEXT("Lid"),I),V(4.4-8*A,0,(A*8.4-1.18)*D)*S,Rot(21*D*A,0,0),{1,1,1-.34*A});
    }
    Tint(Suffix(Name,TEXT("Signal")),A>.74?0xff664a:0xffcc7e,A>.5?1.14f:.43f);
}
