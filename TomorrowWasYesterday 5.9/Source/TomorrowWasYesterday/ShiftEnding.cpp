#include "ShiftPieces.h"
#include "ShiftPaths.h"
#include "ShiftHarbor.h"
#include "Engine/StaticMeshActor.h"
#include "ProceduralMeshComponent.h"
#include "Materials/MaterialInstanceDynamic.h"
using namespace OfficeSet;

namespace
{
    // Each half is printed with one swallow on the back of their old train
    // ticket. A stitch line opens in the crease. The two pleats leave from
    // the same two places as the corresponding wing roots in the takeoff.
    void OpenFold(UProceduralMeshComponent* Sheet,FVector Place,float Time)
    {
        if(!Sheet)return;
        const bool Visible=Time>7.95f&&Time<9.83f;
        Sheet->SetHiddenInGame(!Visible);
        if(!Visible)return;
        // One ease per crease. Nesting three smoothsteps made almost the
        // entire ticket expand in four frames, then hang at full size.
        const float Wind=FMath::Clamp((Time-7.95f)/.54f,0.f,1.f);
        const float Break=FMath::Clamp((Time-8.84f)/.63f,0.f,1.f);
        const float Fall=Blend(Time,9.21f,9.83f);
        TArray<V> Points,Normals;
        TArray<FVector2D> UV;
        TArray<FColor> Tones;
        TArray<int32> Triangles;
        constexpr int Rows=32, Across=12;
        constexpr int Count=Rows*Across*2;
        Points.Reserve(Count*4);Normals.Reserve(Count*4);UV.Reserve(Count*4);
        Tones.Reserve(Count*4);Triangles.Reserve(Count*6);
        for(int Half=0;Half<2;Half++)
        {
            const float S=Half==0?1.f:-1.f;
            const float Z=Half?150.f:170.f;
            auto Knot=[&](int I,int J)
            {
                float U=I/float(Rows),Vt=J/float(Across);
                // Start at the lapel, lead with the two feather tips. Leave
                // negative space for the horizon throughout the transformation.
                const float Start=.04f*(Half+Vt);
                const float A=FMath::Clamp((Wind-Start)/(.77f+.15f*U+.06f*Half-Start),0.f,1.f);
                float Curl=Wave(UE_PI*U);
                float Crease=(I%4==2?1:I%4==0?-1:0);
                V First(-1+Wind*25+(Vt-.5)*6,S*(18+5*Vt+3*U+5*Wave(U*3.4f)),121+13*U-9*Vt);
                V Fan(13+Vt*13+5*U,S*(13.+(41+25*Curl)*Vt+U*3),132+U*17+Vt*(67-134*U));
                V Before=FMath::Lerp(First,Fan,Blend(A,.0f,.58f));
                float Notch=(I%2==0?1.93f:0.f)*Vt*Vt;
                float Height=192-116*U-8*Wave(2*UE_PI*U)*Vt+4*Vt;
                float Across0=(40+4*Curl)*Vt-Notch-.53;
                float Arc=37+Wave(Vt*UE_PI)*6.-10.*Vt*Vt;
                float X=Arc+Half*.71f+Crease*(1.1f+2*Break)*Vt;
                V Wrap(X,S*Across0,Height);
                V Ribbon=FMath::Lerp(Before,Wrap,Blend(A,.3f,.965f));
                float Angle=FMath::Lerp(1.03f,-1.24f,U)+.23f*Wave(3*Time);
                float Spread=Vt*(59+7*Curl-3.65f*Crease);
                V Wing(-4+Half*51+9*Vt+12*Vt*U,S*(35+Vt*18+Spread*FMath::Cos(Angle)),
                    Z+Spread*Wave(Angle)+4-12*U+Vt*6);
                Wing.X+=Vt*7*Crease;
                V Point=FMath::Lerp(Ribbon,Wing,Blend(Break,.11f*U,.88f+.12f*U));
                // Tips lift, then draw into the two bodies. No flat wipe over
                // the change of character. The seam follows the folded line.
                V Tip(4+Half*57,S*(34+23*U),Z-3+5*U);
                Point=FMath::Lerp(Point,Tip,Fall);
                Point.Z+=Wave(3*UE_PI*Vt+U*7+Time*7)*1.27*Break;
                return Point;
            };
            for(int I=0;I<Rows;I++)for(int J=0;J<Across;J++)
            {
                const int A=Points.Num();
                const V P=Knot(I,J);
                V Normal=V::CrossProduct(Knot(I+1,J)-P,Knot(I,J+1)-P).GetSafeNormal()*S;
                if(Normal.IsNearlyZero())Normal=V::ForwardVector;
                for(int K=0;K<4;K++)
                {
                    int U=I+(K/2),L=J+K%2;
                    Points.Add(Place+Knot(U,L));
                    float F=.5f-.499f*S*L/Across;
                    UV.Add(FVector2D(F,.002f+.996f*U/float(Rows)));
                    Normals.Add(Normal);
                    float Ink=.94f-.17f*float((I&2)>0)*L/Across;
                    if(U%4==2)Ink*=.89f;
                    if(!L)Ink*=.85f;
                    Tones.Add(FLinearColor(Ink,Ink,Ink).ToFColor(false));
                }
                if(Half==0)Triangles.Append({A,A+2,A+1,A+1,A+2,A+3});
                else Triangles.Append({A,A+1,A+2,A+1,A+3,A+2});
            }
        }
        if(!Sheet->GetNumSections())Sheet->CreateMeshSection(0,Points,Triangles,Normals,UV,Tones,{},false);
        else Sheet->UpdateMeshSection(0,Points,Normals,UV,Tones,{});
    }
}


void AShiftScenery::PrepareEnding()
{
    if(SceneKey==700)return;
    FoldSet();
    SceneKey=700;
    // The west sill will unfold like the old bus ticket. Hide only six original
    // pieces in this local play instance; the authored window is never edited.
    ChangeRoot(this);
    for(TActorIterator<AStaticMeshActor> I(GetWorld());I;++I)
    {
        V At=I->GetActorLocation();
        if(At.X>-842||At.X<-858||At.Y<117||At.Y>314||At.Z<1||At.Z>251)continue;
        if(FMath::IsNearlyEqual(At.Z,52.5,1.) || FMath::IsNearlyEqual(At.Z,105.,1.)||FMath::IsNearlyEqual(At.Z,180.5,1.))
            I->SetActorHiddenInGame(true);
    }
    for(int j=0;j<2;j++)
    {
        int Sign=j?1:-1;
        auto* Pane=Root(K(TEXT("PaperDoor"),j),{-846.,215.5+Sign*48,128.5},Rot::ZeroRotator);
        Piece(NAME_None,"Sheet",{0,0,-76},{18,96,105},0xc49882,Rot::ZeroRotator,Pane,.37f);
        Piece(NAME_None,"Sheet",{5,0,-22},{16,96,7.8},0x6e4f55,Rot::ZeroRotator,Pane,.36f);
        // A transparent opening onto the actual skyline. The amber sheet
        // previously spanning it was opaque. The two frame leaves still swing.
        Piece(NAME_None,"Frame",{5,0,122.5},{10,96,5},0xad6350,Rot::ZeroRotator,Pane,.39f);
        for(int k=0;k<5;++k)
            Piece(NAME_None,"Frame",{10,0,116.-4.7*k},{7,91,1.26},0xe5b184,Rot(-24,0,0),Pane,.32f);
        Piece(NAME_None,"Frame",{9,28.*Sign,61},{1.6,.8,114},0x865657,Rot::ZeroRotator,Pane,.28f);
        Piece(NAME_None,"Frame",{5,-46.*Sign,51},{10,5,151},0xb8836e,Rot::ZeroRotator,Pane,.43f);
        Piece(NAME_None,"Frame",{5,43.*Sign,51},{10,5,151},0xb8836e,Rot::ZeroRotator,Pane,.43f);
    }
    // Beyond the last window the same horizon is visible at both scales.
    // Carry the last warmth of the paper bridge across the sill. Lower the
    // specular response at this distance so the sleeve keeps its ivory value.
    constexpr float Glow0=9.45f,Dye0=.34f;
    GlowAt("Threshold",{-768,235,197},0xffc08b,532.f,315.f);
    GlowAt("KindFace",{-539,343,139},0xffe0c6,151.f,282.f);
    auto* Fanfold=NewObject<UProceduralMeshComponent>(Scope);
    if(UMaterialInterface* Inks=LoadObject<UMaterialInterface>(nullptr,TEXT("/Game/NightShift/Press/M_Tandem.M_Tandem")))
    {
        UMaterialInstanceDynamic* Paper=UMaterialInstanceDynamic::Create(Inks,this);
        Paper->SetScalarParameterValue("PrintLumens",81.f);
        Fanfold->SetMaterial(0,Paper);
    }
    Fanfold->SetCastShadow(false);
    Fanfold->SetBoundsScale(2.1f);Fanfold->bUseAsOccluder=false;
    Track(Fanfold,"Fanfold",nullptr);
    if(auto* Rin=ActorBody("RinDay",TEXT("Rin"),V::ZeroVector,Rot::ZeroRotator))
    {
        if(auto* Skin=Cast<UMaterialInstanceDynamic>(Rin->GetMaterial(0)))
        {
            Skin->SetScalarParameterValue("Glow",Glow0);
            Skin->SetScalarParameterValue("Diffuse",Dye0);
        }
    }
    ActorBody("YaoFold",TEXT("Apricot"),V::ZeroVector,Rot::ZeroRotator);
    ActorBody("MeFold",TEXT("Lagoon"),V::ZeroVector,Rot::ZeroRotator);
    for(int I=0;I<26;I++)
    {
        uint32 Tones[]={0xffd985,0xffe5af,0xffb160,0x77c3c0,0xe88168};
        Piece(K(TEXT("FoldLight"),I),"Leaf",{0,0,0},{23,5.1,1.37},Tones[I%5],Rot::ZeroRotator,nullptr,-1.63f);
    }
    for(int i=0;i<17;i++)
        Piece(K(TEXT("Bill"),i),"Paper",{-460,310,80},{20,12,2},i%3==0?Butter:Milk,Rot(0,i*13,0),nullptr,.4f);
    if(Boss)Boss->SetHiddenInGame(true);
    if(Finch)
    {
        Finch->SetHiddenInGame(false);
        if(auto* Skin=Cast<UMaterialInstanceDynamic>(Finch->GetMaterial(0)))
        {
            Skin->SetScalarParameterValue("Glow",Glow0);
            Skin->SetScalarParameterValue("Diffuse",Dye0);
        }
    }
    // Build the view beyond the fold, a sea and skyline at miniature scale.
    EchoRoot=MountActor(GetWorld(),"SeaOfTime",Studio);
    ChangeRoot(EchoRoot);
    Times.Remove("AtMouth");
    Breakwater::Raise(*this);
    ActorBody("Kite",TEXT("Apricot"),V::ZeroVector,Rot::ZeroRotator);
    ActorBody("Swift",TEXT("Lagoon"),V::ZeroVector,Rot::ZeroRotator);
    GlowAt("Air",{0,0,210},0xffce9e,2846,553);
    ChangeRoot(this);
    Flight(0);
}


void AShiftScenery::Flight(float Dt)
{
    if(SceneKey!=700||!Dir||!Finch)return;
    // Match the linked hands and window mullion with the end of the paper
    // bridge. Keep forward movement continuous across the cut back to the office.
    float T=Dir->Current==EShift::Credits?37.5f+Dir->R.Time:5.612f+Dir->R.Time;
    constexpr float HalfGap=38.;
    bool Air=T>=10.24f;
    if(T>5.76f)Breakwater::BringUpCity(*this,Air);
    float Open=Blend(T,8.52f,9.36f);
    float Handover=Blend(T,7.42f,8.33f);
    float Origami=Blend(T,8.24f,9.24f);
    for(int i=0;i<2;i++)
    {
        float Sign=i?1.f:-1.f;
        Pose(K(TEXT("PaperDoor"),i),V(-41*Open,Sign*105*Open,16*Open),
            Rot(0,-Sign*36*Open,Sign*7*Open));
    }
    double Duration=FMath::Max(0.,double(T)-5.612);
    double Advance=110.*(1.-FMath::Exp(-2.08*Duration))+26.1*Duration;
    V Yao(-605.-Advance,215.,0.);
    if(!Air)
    {
        OpenFold(Cast<UProceduralMeshComponent>(Parts.FindRef("Fanfold")),Yao,T);
        // There are two actors here as well as in TakeWing. Run phase is
        // driven by distance, so slowing as the ticket unfolds doesn't slide.
        double Stride=(8136.-5398.+Advance)/159.375;
        Rot Looking(0,180,0);
        Finch->SetWorldLocationAndRotation(Yao-V(0,HalfGap,0),Looking);
        Finch->SetWorldScale3D(Same(1.));
        Perform("YaoDay","HoldWest",Stride);
        Pose("RinDay",Yao+V(0,HalfGap,0),Looking);
        Perform("RinDay","HoldEast",Stride);
        const float Sweep=Blend(T,7.62f,10.31f);
        for(int I=0;I<26;I++)
        {
            float Phase=I*.76f+Sweep*6.43f;
            float Angle=I*2.39996f+Sweep*6.17f;
            float Spread=79.f-28*Origami+65*Blend(T,9.04f,10.25f);
            float Along=Blend(T,7.73f+.016f*I,9.14f+.024f*I);
            float Appear=InOut(T,7.68f+.017f*I,8.58f+.007f*I,9.24f+.008f*I,9.72f+.022f*I);
            V At=Yao+V(FMath::Cos(Angle)*Spread+13,Wave(Angle)*Spread,(48+76*Along)+(.56f-.037f*I)*(123-52*Along)+14*Wave(Phase));
            Pose(K(TEXT("FoldLight"),I),At,Rot(188*Sweep+24*I,Angle*57.f,Phase*34),Same(.012+.81*Appear));
            Hide(K(TEXT("FoldLight"),I),Appear<.013);
        }
        float Hatch=Blend(T,8.64f,9.41f);
        double Depart=Blend(T,9.19f,10.24f);
        V Takeoff=Yao+V(-108*Depart,0,39*Depart);
        Pose("YaoFold",Takeoff+V(38.,-38,122+Hatch*46),Rot(8,-174,9*Wave(T*3)),Same(.008+.49*Hatch));
        Pose("MeFold",Takeoff+V(12.,38,131+23*Hatch),Rot(9,-184,-8),Same(.008+.42*Hatch));
        Perform("YaoFold","Horizon",T-8.64f,1,false);
        Perform("MeFold","Headwind",T-8.64f,1,false);
        for(int i=0;i<17;i++)
        {
            float A=Blend(T,5.61f+i*.16f,9.42f+i*.07f);
            float Rise=Wave(UE_PI*A);
            // Receipts stream past the window jambs, safely outside the
            // camera cone while it catches up with the two running figures.
            double Lane=(i%2?1.:-1.)*(156.+21.*Wave(i*4.63));
            Pose(K(TEXT("Bill"),i),V(-402*A,Lane-95.,118*A+59*Rise+26*Wave(T*2+i)*A),
                 Rot(A*316,17*Rise,8*Rise),Same(.68-.5*Origami));
            Hide(K(TEXT("Bill"),i),A<.03||Origami>.82);
        }
        V Lens0=Yao+V(196-52*Handover,12*(1.-Handover),158.+9*Handover);
        V Gaze0=Yao+V(-37.,0,137+22*Handover);
        Lens0=FMath::Lerp(Lens0,V(-747,213,159),Blend(T,8.93f,10.24f));
        Gaze0=FMath::Lerp(Gaze0,V(-914,216,200),Blend(T,8.95f,10.24f));
        FocusCamera(Lens0,Gaze0,68.-3*Handover);
    }
    Hide("MeFold",Air||T<8.65f);Hide("YaoFold",Air||T<8.65f);
    Hide("RinDay",Air||T>8.89f);
    Finch->SetHiddenInGame(Air||T>8.89f);
    if(!Air)return;
    Hide("Fanfold",true);
    // Both silhouettes gain height as they pass through the window. Nothing falls.
    float U=T-10.24f;
    float Rise=Blend(U,0,15.4f);
    float Span=Blend(U,15,29);
    // Catch the two wing beats at the sill, looking out towards the sun.
    // The real window faces -X and the harbour faces +X. Rotate both birds,
    // the lens and the gaze together, only then sweep round to their faces.
    const float OpenAir=Blend(U,0.f,1.79f);
    const float FirstArc=Blend(U,1.04f,5.67f);
    const float SecondArc=Blend(U,6.71f,12.11f);
    const float Orbit=UE_PI*(FirstArc+SecondArc-1.f);
    const float WingTime=U+1.6f*(1.f-Blend(U,1.6f,11.9f));
    const float NearWing=InOut(U,1.14f,2.64f,4.07f,5.69f);
    const float ScaleDist=FMath::Lerp(172.f,423.f,Blend(U,0.f,2.53f))+49*Blend(U,3.2f,5.6f)
        -58*Blend(U,8.f,12.1f)+Span*812+NearWing*73.f;
    V Head(77+U*291.+172.*(1.-Blend(U,.22f,3.65f)),104*Wave(U*.47f)*OpenAir,175+410*Rise+65*Wave(U*.58f)*OpenAir+206*Span);
    for(int I=0;I<2;I++)
    {
        FName Name=I?"Kite":"Swift";
        float Delta=I?1.f:-1.f;
        float Lead=Wave(U*.91f+I*2.12f);
        float Glide=InOut(U,5+I*.6f,7.2f,9+I*.41f,11.2f)+InOut(U,17,18.9f,22,23.4f);
        float Scale0=FMath::Lerp(I?.498f:.428f,I?.96f:.836f,OpenAir);
        // As the lens passes their flank the birds climb into separate lanes.
        float Cross=InOut(U,1.24f,2.94f,3.88f,5.4f)+InOut(U,7.f,8.94f,9.96f,11.83f);
        // The mural's optical centre sits 45 cm below the flight lens.
        // Rotate around the lens, preserving both silhouettes on the glass.
        V Sill(-Delta*13.-2.85,Delta*38.,35.86+Delta*6.14);
        V FlightLine(Lead*34+Delta*46*Cross,Delta*(87+7*Wave(U*.83f)-2*Glide),Delta*(25+7*Wave(U*.67f+I)+47*Cross-9*NearWing)+6*Lead);
        Rot Bank=FMath::Lerp(I?Rot(8,6,9*Wave(T*3)):Rot(9,-4,-8),
            Rot(4+Lead*3,7*Wave(U*.48f+I),7*Lead+9*Wave(U*1.29f)),OpenAir);
        Pose(Name,Head+FMath::Lerp(Sill,FlightLine,OpenAir),Bank,Same(Scale0));
        Perform(Name,I?"Horizon":"Headwind",WingTime,1,false);
        if(U<2.f)
            if(auto* Part0=Performers.FindRef(Name).Get())
                if(auto* Plumage=Cast<UMaterialInstanceDynamic>(Part0->GetMaterial(0)))
                    Plumage->SetScalarParameterValue("Glow",FMath::Lerp(.64f,1.07f,Blend(U,0,1.33f)));
    }
    Pose("Air",Head+V(0,0,153));
    Breakwater::Breathe(*this,U);
    const float BankLift=FMath::Abs(Wave(Orbit));
    V CameraAt=Head+V(ScaleDist*FMath::Cos(Orbit),ScaleDist*Wave(Orbit)+2*(1.-OpenAir),
                        FMath::Lerp(-16.,18.+34*BankLift+94*Rise+44*Wave(U*.28f),OpenAir));
    V Gaze=Head+FMath::Lerp(V(-7.9,-1,35.36),V(39*Rise,0,Wave(U*.36f)*27-43*Span-39*NearWing),OpenAir);
    FocusCamera(Studio+CameraAt,Studio+Gaze,FMath::Lerp(65.f,56.f,OpenAir)+7*BankLift+Span*11);
}
