#include "ShiftForms.h"
#include "Materials/MaterialInterface.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "Engine/StaticMeshActor.h"
#include "ProceduralMeshComponent.h"

// The three coloured copies at the duplicator have the same handedness as
// the little couriers, and the same pressure valves in the other office.
namespace OfficeSet
{
UStaticMeshComponent* Ceramic(AShiftScenery&,FName,const TCHAR*,V,Rot,USceneComponent*,float,float,const TCHAR*);
namespace CopyRoom
{
using namespace OfficeForms;
constexpr uint32 Navy=0x15344c,Ochre=0xdd7a38,Card=0xfee9bc,Shadow=0x563754;
constexpr uint32 Ink[]={0xba5d63,0xd2994e,0x4e9196};
constexpr uint32 Dusk[]={0x704451,0x955d45,0x3c596a};
constexpr uint32 Light[]={0xffbec1,0xffeca4,0xadfafa};
const Rot Front(0,0,90);
Block Tail(int i){return {i*512+205,1864,103,178};}
Block Slip(int i){return {512*i,0,512,1024};}
Block Way(int i){return {1024*(i%2),1024+256*(i/2),1024,256};}
Block Strip(int i){return {i*512,1722,512,134};}
Block LCD(int i){return {i*512,1536,512,185};}
Block Spare(int i){return {1536,(i%2)*512,512,512};}
UProceduralMeshComponent* Faceplate(AShiftScenery& S,FName Id,USceneComponent* Parent,V At,Rot Aim,bool Dark,float Nits=1.f)
{
    auto* Plane=Printed(S,Id,Parent,At,Aim);
    auto& MI=S.Paints.FindOrAdd(K(Dark?TEXT("PrintDark"):TEXT("PrintRoom"),FMath::RoundToInt(Nits*100)));
    if(!IsValid(MI))
    {
        auto* Paper=LoadObject<UMaterialInterface>(nullptr,TEXT("/Game/NightShift/Press/M_Comet.M_Comet"));
        MI=UMaterialInstanceDynamic::Create(Paper,&S);
        if(IsValid(MI))MI->SetScalarParameterValue("PrintLumens",Nits*(Dark?79.f:127.f));
    }
    if(MI)Plane->SetMaterial(0,MI);
    return Plane;
}
void Display(AShiftScenery& S,FName Id,Block Mark,V At,Rot Aim,double W,double H,
             bool Dark=false,USceneComponent* Parent=nullptr,float Nits=1.f)
{
    PrintFlat(Faceplate(S,Id,Parent,At,Aim,Dark,Nits),Mark,W,H);
}
UStaticMeshComponent* Part(AShiftScenery& S,FName Id,const TCHAR* Shape,V Place,Rot Facing={},USceneComponent* Parent=nullptr,float Scale=1.f,float Glow=.63f)
{
    return Ceramic(S,Id,Shape,Place,Facing,Parent,Scale,Glow,TEXT("CopyWorks"));
}
FName DoorId(int j,bool Inner) {return K(Inner?TEXT("InnerPlaque"):TEXT("OfficePlaque"),j);}
void Label(AShiftScenery& S,bool Inner)
{
    for(int j=0;j<S.Dir->Doors.Num();j++)
    {
        AActor* Leaf=ReadObject<AActor>(S.Dir->Doors[j],"Subject");
        if(!IsValid(Leaf))continue;
        const auto Name=DoorId(j,Inner);
        auto* Pivot=S.Root(Name,Leaf->GetActorLocation(),Leaf->GetActorRotation());
        // Read the actual hinge rather than the iteration index. The director
        // and print doors extend along local X, the meeting and WC doors along Y.
        const double HingeX=Leaf->GetActorLocation().X;
        const int Which=HingeX<-300.?1:HingeX<-60.?0:HingeX<300.?2:3;
        const bool Across=Which==1||Which==3;
        const double HalfLength=Which==0?53.3:Which==1?49.:Which==2?50.3:53.;
        const V Centre=Across?V(0.,HalfLength,137.):V(HalfLength,0.,137.);
        auto* P=S.Root(NAME_None,Centre,Rot(0,Across?-90:0,0),Pivot);
        for(int Side:{-1,1})
        {
            S.Piece(NAME_None,"Tablet",{0,Side*3.1,0},{49,1.63,13.4},Navy,{},P,.33f);
            S.Piece(NAME_None,"Frame",{0,Side*3.83,0},{48.,.96,12.76},Card,{},P,.45f);
            Display(S,NAME_None,Way(Which),V(0,4.46*Side,0),Rot(0,Side>0?0:180,90),47.32,12.,Inner,P,1.33f);
        }
    }
}
// Follow the hinge, including re-opened doors in a save slot. No ownership
// transfer or collision changes to the original office Blueprint.
void Follow(AShiftScenery& S,bool Dark)
{
    for(int j=0;j<S.Dir->Doors.Num();j++)
    {
        AActor* Leaf=ReadObject<AActor>(S.Dir->Doors[j],"Subject");
        const FName Name=DoorId(j,Dark);
        if(IsValid(Leaf))if(auto P=S.Parts.FindRef(Name))
            P->SetRelativeLocationAndRotation(Leaf->GetActorLocation(),Leaf->GetActorRotation());
    }
}

UStaticMeshComponent* Stock(AShiftScenery& S,const TCHAR* Shape,V Place,Rot Facing={},USceneComponent* Parent=nullptr,float Scale=1.f)
{
    return Ceramic(S,NAME_None,Shape,Place,Facing,Parent,Scale,.56f,TEXT("Bindery"));
}
void Supply(AShiftScenery& S)
{
    // The old cabinet retains its four drawers, independent bundles and pivots.
    // Newly illustrated jackets sit entirely on the shelf, clear of the divider.
    constexpr double Z[]={57.8,101.8,144.8,183.8};
    const TCHAR* Reams[]={TEXT("Ream0"),TEXT("Ream1"),TEXT("Ream2")};
    for(int j=0;j<4;j++)
    {
        int i=j%3;
        V A(-182.+(j%2?1.6:-1.1),-478.+Wave(j*2.9f)*4,Z[j]+4.66);
        AActor* Pivot=ReadObject<AActor>(Tagged(S.GetWorld(),K(TEXT("Article_room_StaticMeshActor_"),668+j)),"Subject");
        USceneComponent* P=IsValid(Pivot)?Pivot->GetRootComponent():nullptr;
        auto* Item=Stock(S,Reams[i],P?P->GetComponentTransform().InverseTransformPosition(A):A,Rot(0,Wave(2.31f*j)*4.,0),P);
        if(Item)
        {
            Item->SetAbsolute(false,false,true);
            Item->SetWorldScale3D(V::OneVector);
            if(P)P->SetHiddenInGame(true,false);
            Display(S,NAME_None,Strip(i),V(15.91,0,0),Rot(0,-90,90),27.8,7.72,false,Item);
        }
        if(j<=2)
        {
            V B(-187.,-552.+2*Wave(j),Z[j]);
            Stock(S,j==1?TEXT("Toner"):TEXT("Contracts"),B,Rot(0,-5.2+3*j,0),nullptr,j==2?.95f:1.f);
        }
        else Stock(S,Reams[1],V(-188,-551,188.44),Rot(0,7,0));
    }
    // Half of the files grow for each other copy the player generated.
    // Visible after the memory, including on checkpoint resume.
    auto* Extra=S.Root("TriplicateBacklog",V::ZeroVector);
    Stock(S,TEXT("Packet"),V(-191,-480,203),Rot(0,-78,0));
    Stock(S,TEXT("Toner"),V(-192,-553,203),Rot(0,-1,0),nullptr,.8f);
    Stock(S,TEXT("Deadline"),V(-191,-480,224.22),Rot(0,-89,0),Extra);
    Stock(S,TEXT("Packet"),V(-191,-480,266.64),Rot(0,-98,0),Extra);
    Stock(S,TEXT("Deadline"),V(108,-644,.38),Rot(0,8,0));
    Stock(S,TEXT("Packet"),V(107,-644,42.82),Rot(0,4,0),Extra);
    Stock(S,TEXT("Packet"),V(155,-643,.38),Rot(0,-7,0));
    Stock(S,TEXT("Packet"),V(155,-643,21.61),Rot(0,3,0),Extra);
    Stock(S,TEXT("Deadline"),V(201,-642,.38),Rot(0,2,0),Extra);
    Stock(S,TEXT("Packet"),V(200,-642,42.81),Rot(0,-4,0),Extra);
    // Painted lip on the actual workbench where all three slips can be read.
    for(int j=0;j<3;j++)
    {
        V A(j==0?110.:j==1?159.:195.,-613.,74.1);
        S.Piece(NAME_None,"Frame",A,{28.5,1.7,7.38},Dusk[j]);
        Display(S,NAME_None,Strip(j),A+V(0,.99,0),Front,27.6,6.79);
    }
}

// Back-pressure now reaches the original supply cabinet as well. Each bank
// squeezes the matching copy when its numbered reed sounds, then opens to
// admit the next sheet. All duct locks and tempo remain in the original score.
void Returns(AShiftScenery& S)
{
    const double Levels[]={57.87,101.87,144.87};
    const TCHAR* Reams[]={TEXT("Ream0"),TEXT("Ream1"),TEXT("Ream2")};
    for(int i=0;i<3;i++)
    {
        int k=i;
        V At(-187.,-478.,Levels[i]);
        V Valve(-188.,-551.,At.Z+15.);
        auto* Pocket=S.Root(K(TEXT("PressurePocket"),i),At);
        auto* Cradle=S.Root(K(TEXT("Collar"),i),Valve);
        for(int j=0;j<3;j++)
            Ceramic(S,NAME_None,Reams[k],{0,0,4.69+9.37*j},Rot(0,j*3-4,0),Pocket,1.,.22f,TEXT("Bindery"));
        S.Piece(NAME_None,"Tablet",V(0,0,30.),{38.7,63.54,3.61},Dusk[i],{},Pocket,.32f);
        S.Piece(NAME_None,"Bladder",{1,0,0},{42,56,25},Dusk[i],{},Cradle,.26f);
        for(int n=-2;n<=2;n++)
        {
            V Handle(17.,n*10.,1.-FMath::Abs(n));
            S.Piece(NAME_None,"Ruffle",Handle,{12.,15.,25.-2.*FMath::Abs(n)},Ink[i],Rot(8*n,5*n,0),Cradle,.32f);
        }
        S.Piece(K(TEXT("BlinkingSeal"),i),"Tablet",{21,0,-1.},{4.72,35.,11.},Dusk[i],{},Cradle,.29f);
        Display(S,NAME_None,Strip(i),{23.73,0,-1.},Rot(0,-90,90),32.1,8.65,true,Cradle,1.46f);
        S.Flex(NAME_None,{Valve,Valve+V(17,-27,0),V(-151,-625,Valve.Z+18.),V(-139.+15.*i,-643,156.+i*10),
            V(-123.+i*12,-615,211.+i*14),V(-56.+i*23,-596,220)},4.19f,Ink[i],.19f);
    }
    // Seven stalled files at (281,-585) in the authored LV_OfficeInner are
    // supported by a wall-mounted inlet, with a receiving throat below them.
    const V Plate(281.,-585.,78.4);
    S.Piece(NAME_None,"Tablet",Plate-V(0,0,1.9),{48,55,3.8},0xad546a,Rot::ZeroRotator,nullptr,.26f);
    S.Piece(NAME_None,"Frame",Plate-V(0,0,4.2),{49,57,3.1},Shadow);
    for(int k:{-1,1})
    {
        S.Piece(NAME_None,"Loaf",Plate+V(0,25.*k,2.8),{48.,3.45,7.26},0xe78a69);
        S.Piece(NAME_None,"Loaf",Plate+V(39.,18.5*k,-6.),{70.,4.45,3.87},Navy);
        S.Flex(NAME_None,{V(354.,-585+19.*k,25.),V(331.,-585+21.*k,34.),Plate+V(18,18.*k,-17),Plate+V(3.,18.*k,-4.)},4.,0x964d6a,.27f);
    }
    S.Piece(NAME_None,"Tablet",Plate+V(69.,0.,-21.),{9.6,63.,88.2},Navy);
    S.Piece(NAME_None,"Ruffle",Plate+V(7.,0.,-14.),{46.,46.,26.},0x993053,Rot(0,0,0),nullptr,.23f);
    S.Flex(NAME_None,{V(286,-585,68),V(286,-593,29),V(302,-642,27),V(269,-673,18),V(156,-677,21),V(62,-670,34),V(-10,-639,129)},9.4f,0xc94f67,.18f);
    for(int i=0;i<3;i++)
    {
        auto* B=S.Root(K(TEXT("QueueSleeve"),i),{289.,-588.-i*6,61.-i*11});
        S.Piece(NAME_None,"Ring",V::ZeroVector,{32.,33.,8.2},i%2?0xf5a563:0xed5666,Rot(15*i,0,0),B,.34f);
        V R(283.,-585.,95.);
        S.Flex(NAME_None,{R+V(72,19.*(i-1),53.),R+V(45,19.*(i-1),43.),R+V(28,13.*(i-1),25.)},5.35f,Dusk[i],.3f);
        auto* Nib=S.Root(K(TEXT("Wick"),i),R+V(28,13.*(i-1),25.));
        S.Flex(NAME_None,{{0,0,0},{-11,0,-9},{-21,0,-21},{-26,0,-24.}},4.18f,Ink[i],.32f,.0f,.0f,Nib);
        S.Piece(NAME_None,"Pea",{-26.,0,-24.},{10.2,10.6,9.4},Light[i],{},Nib,.47f);
    }
    // The same three documents as in the upper room, now perforated in place.
    for(int j=0;j<3;j++)
    {
        V At(j==0?110.:j==1?159.:195.,-645.,82.64);
        Display(S,NAME_None,Spare(j),At,{},27.73,20.51,true);
        S.Piece(NAME_None,"Tablet",V(At.X,-613.,73.),{32.,2.11,9.8},Dusk[j]);
        Display(S,NAME_None,Strip(j),V(At.X,-611.7,73.),Front,31,7.8,true);
    }
}
void Pulse(AShiftScenery& S,int i,float Drive,float Time)
{
    if(!S.InsideReady)return;
    const V Pos=S.Dir->Here();
    if(Pos.Y>-91||Pos.X<-307||Pos.X>478||!S.Dir->R.Inside)return;
    const float X=FMath::Clamp(Drive,0.f,1.f);
    float W=Wave(Time*2.72f-i*1.77f)*.5f+.5f;
    S.Pose(K(TEXT("PressurePocket"),i),V(X*2,0,0),Rot::ZeroRotator,V(1.,1.,1.04-.26*X-.045*W));
    S.Pose(K(TEXT("Collar"),i),V(2.33*X,0,0),Rot(-6*X,0,0),V(1.,1.+.062*X,1.+.19*X+.029*W));
    S.Pose(K(TEXT("QueueSleeve"),i),{},Rot(-4.*W,0,0),Same(.93+.26*X+.07*W));
    S.Pose(K(TEXT("Wick"),i),{},Rot(-18-W*12+14*X,0,0));
}

void Mill(AShiftScenery& S)
{
    // Keep all four article targets live. Only the box mesh that each new
    // object visually replaces is hidden; the reference, pivot and hit stay put.
    const V Machine(-11,-633,0);
    auto* NewMachine=Part(S,"Comet",TEXT("Comet"),Machine);
    const V Pad[]={{110,-645,79.5},{159,-645,79.5},{195,-645,79.5}};
    if(NewMachine)
    {
        for(TActorIterator<AStaticMeshActor> It(S.GetWorld());It;++It)
        {
            if(!It->ActorHasTag("DualArticlePart"))continue;
            const V A=It->GetActorLocation();
            const V Proxies[]={{-11,-633,54},{-11,-634,111.5},{-9,-595,113},{20,-632,123}};
            for(auto P:Proxies)if(V::DistSquared(A,P)<.64)
                It->GetStaticMeshComponent()->SetHiddenInGame(true,false);
        }
    }
    for(int i=0;i<3;i++)
    {
        FName Id=K(TEXT("Article_room_StaticMeshActor_"),676+i);
        auto* A=ReadObject<AActor>(Tagged(S.GetWorld(),Id),"Subject");
        auto* P=IsValid(A)?A->GetRootComponent():nullptr;
        auto* Item=Part(S,K(TEXT("Fanfold"),i),TEXT("FoldedStack"),P?V::ZeroVector:Pad[i],Rot(0,(i-1)*5.,0),P);
        if(!Item)continue;
        Item->SetAbsolute(false,false,true);
        Item->SetWorldScale3D(V::OneVector);
        if(P)P->SetHiddenInGame(true,false);
        Display(S,NAME_None,Spare(i),{0,0,2.91},{},27.93,20.62,false,Item);
    }
    auto* Glass=S.Root("Scanner",{-11,-626.85,118.79});
    S.Piece(NAME_None,"Sheet",{0,0,-.16},{54,31.5,.26},Milk,{},Glass,.31f);
    Display(S,NAME_None,{512,0,512,512},{0,0,.05},{},53.51,31.,false,Glass,1.16f);
    S.Piece("ScanRay","Loaf",{-11,-641,119.45},{58.,.75,.29},0x8bfffd,{},nullptr,-5.5f);
    // Full forward display, two physical buttons and a moving scan line.
    for(int i=0;i<3;i++)
    {
        Display(S,K(TEXT("CometStatus"),i),LCD(i),{-21.,-589.9,109},Front,29.9,10.21,false,nullptr,1.64f);
        S.Hide(K(TEXT("CometStatus"),i),i>0);
    }
    S.Piece("PressSpot","Disk",{11,-587.44,110.1},{3.9,3.9,.31},Butter,Rot(-90,90,0),nullptr,-4.f);
    for(int i=0;i<2;i++)
    {
        // Output bins for the other two copies, by the floor unit.
        for(int s:{-1,1})
        {
            auto Base=V(i?286.:-154.,-672.,96.);
            S.Piece(NAME_None,"Tablet",Base+V(0,-4,47*s),{84,20,86},0x364451);
            for(int j=0;j<4;j++)
            {
                V Q=Base+V(0,5,47.*s+j*20-30);
                S.Piece(NAME_None,"Tablet",Q,{75,4.8,18.87},i?0x6f8589:0x7e8183,{},nullptr,.17f);
                S.Piece(NAME_None,"Frame",Q+V(0,3.05,0),{24,2.6,5.5},0xb6b1a0,{},nullptr,.25f);
                S.Piece(NAME_None,"Loaf",Q+V(0,4.71,0),{17.4,1.29,2.67},Navy);
            }
            S.Piece(NAME_None,"Loaf",Base+V(0,3.,47.*s),{3.,11.,88.},Navy);
        }
        V B(i?286.:-154.,-672.,193.6);
        int n=i?2:0;
        S.Piece(NAME_None,"Frame",B+V(0,-11.,-96.5),{84.,11.,193.},Shadow);
        S.Piece(NAME_None,"Frame",B+V(0,-.7,-189.5),{79.,24.,8.4},Navy);
        S.Piece(NAME_None,"Loaf",B+V(0,1.,-96.45),{82.,21.7,10.42},Dusk[n]);
        S.Piece(NAME_None,"Tablet",B,{84,27.,14.3},Dusk[n],{},nullptr,.21f);
        Display(S,NAME_None,Strip(n),B+V(0,14.01,0),Front,49,12.2);
    }
    S.Piece(NAME_None,"Tablet",{137.,-686.,159.},{166,9.,107.},0x454659);
    S.Piece(NAME_None,"Frame",{137.,-680.3,159.},{160.,3.,101.},0x907a68);
    for(int j=0;j<3;j++)
    {
        V P(88.+j*49,-677,159.);
        S.Piece(NAME_None,"Sheet",P,{42,.95,87},Card,Rot(5*Wave(5.2f*j),0,0));
        Display(S,NAME_None,j==1?Slip(j):Tail(j),P+V(0,.89,0),Rot(5*Wave(5.2f*j),0,90),41,86,false,nullptr,j==1?.96f:.78f);
        S.Piece(NAME_None,"Egg",P+V(0,2.,40),{4.,3.,4.},Ink[j],{},nullptr,.34f);
    }
    S.Piece(NAME_None,"Loaf",{137.,-673.,105.},{171.,13.,3.74},Navy);
    for(int j=0;j<4;j++)
        S.Piece(NAME_None,"Roll",{166.+16.*j,-672.75,108.},{1.4,1.4,14.},j?Ink[j%3]:Navy,Rot(90,7*j-8,0));
}

// A spline passes through each opposed pair of capstans. It runs up the
// back wall, sweeps the ceiling, then divides into the two return drawers.
V Reel(int I,int J)
{
    const double Side=I-1.;
    const V Intake[]={{-11.+27*Side,-655.54,126.},{-11.+29*Side,-649.,155.},
        {-11.+44*Side,-611.,193.+7.*I},{-11.+73*Side,-571.,246.+9.*I}};
    const V Left[]={{-136.,-556,263.},{-162.,-579,265.},{-159.,-622,252.},{-154.,-663.,200.}};
    const V Right[]={{137.,-574,264.},{245.,-584.,244.},{282.,-634,251.},{286.,-671,200.}};
    const V Centre[]={{2.,-517,293.},{82.,-431,308.},{124.,-331,294.},{129.,-258,276.}};
    J=FMath::Clamp(J,0,7);
    return J<4?Intake[J]:I==0?Left[J-4]:I==1?Centre[J-4]:Right[J-4];
}
V Point(int I,double T)
{
    int J=FMath::Clamp(int(T),0,6);
    double R=T-J;
    V A=Reel(I,J-1),B=Reel(I,J),C=Reel(I,J+1),D=Reel(I,J+2);
    return .5*(2*B+(C-A)*R+(2*A-5*B+4*C-D)*R*R+(3*B-3*C+D-A)*R*R*R);
}
V Across(int I,double T)
{
    // A swept strip keeps the printed face towards +Y until it turns overhead.
    float Turn=I==1?-.56f*Wave(T*1.231f):
        (I==0?1.f:-1.f)*(1.12f*InOut(T,2.2f,4.36f,5.33f,6.94f));
    return V(FMath::Cos(Turn),FMath::Sin(Turn),0).GetSafeNormal();
}
double Width(int I,double T)
{
    const double Limit=I==1?37.:(I==0?25.:30.);
    return 10.+(Limit-10.)*Blend(T,1.,4.65f);
}
FName LineName(int I){return K(TEXT("InTriplicate"),I);}
void MakeRun(AShiftScenery& S,int I)
{
    auto* Tape=Faceplate(S,LineName(I),nullptr,Reel(I,0),{},false,I==1?1.09f:.84f);
    Tape->SetBoundsScale(2.3f);Tape->bUseAsOccluder=false;
    // Roller on either side of the paper. The wheels actually turn.
    for(int j=0;j<4;j++)
    {
        int Cross[]={1,3,5,7};int k=Cross[j];
        V Aim=Across(I,k);
        V A=Reel(I,k);
        if(j==0)A.Y-=5.9;
        else if(j+I==4)A.Z+=5.73;
        else if(j==1||j==2)A.Z+=5.57;
        else A.Y-=4.3;
        double Half=Width(I,k);
        const Rot Roller(90,Aim.Rotation().Yaw,0);
        S.Piece(NAME_None,"Roll",A,{10.,10.,Half*2+8.6},Navy,Roller);
        for(int s:{-1,1})
        {
            V C=A+Aim*(Half+1.73)*s;
            S.Piece(NAME_None,"Roll",A+Aim*(Half-1.04)*s,{10.29,10.29,2.6},Ink[I],Roller,{},.29f);
            S.Piece(NAME_None,"Disk",C,{13.6,13.6,1.91},Card,Roller,{},.31f);
            auto Pivot=S.Root(K(TEXT("Crank"),I,2*j+(s==1)),C+Aim*1.41*s,Roller);
            Part(S,NAME_None,TEXT("Teeth"),V::ZeroVector,{},Pivot,j==3?.69f:.84f,1.42f);
            V U=A+Aim*(Half+5.2)*s;
            if(j==0)
            {
                // Paired tear-off rollers bolt to the duplicator, including
                // the outer pair, whose axles extend past the scanner glass.
                V J=U;J.Z=127.;J.X=FMath::Clamp(J.X,-51.,29.);
                V Toward=U-J;
                S.Piece(NAME_None,"Loaf",J+Toward*.5,{Toward.Size()+1.,2.34,2.54},Navy,Toward.Rotation());
                S.Piece(NAME_None,"Disk",U,{7.13,7.13,3.14},Ink[I],Roller);
                S.Piece(NAME_None,"Key",J,{4.23,5.78,4.3},Ink[I],Rot(0,0,0));
                continue;
            }
            if(j==3)continue;
            double Len=FMath::Max(1.,318.-U.Z);
            S.Piece(NAME_None,"Loaf",U+V(0,0,Len*.5),{2.27,2.3,Len},Navy);
            S.Piece(NAME_None,"Key",{U.X,U.Y,316},{6.2,7.1,2.06},Dusk[I]);
            S.Piece(NAME_None,"Disk",U,{7.13,7.13,3.14},Ink[I],Roller);
        }
    }
    if(I==1)
    {
        V At=Reel(1,7);At.Y-=5;
        S.Piece(NAME_None,"Tablet",At,{89,10.2,31.3},Shadow,{},nullptr,.21f);
        Display(S,NAME_None,Strip(1),At+V(0,-5.4,0),Rot(0,180,90),62.,16.);
    }
}
void Unroll(AShiftScenery& S,int I,float Extent,float Winding,float Breathe)
{
    auto* Strip0=Cast<UProceduralMeshComponent>(S.Parts.FindRef(LineName(I)));
    if(!IsValid(Strip0))return;
    // Use a fresh UV pair across each perforation. The paper stays inextensible
    // as the next length rolls out. Includes two short leaves hidden in the drum.
    constexpr int Runs=8,Span=11;
    const int Advance=FMath::FloorToInt(Winding);
    Winding-=Advance;
    TArray<FVector> Vert,Normal;TArray<int> Indices;TArray<FVector2D> UV;TArray<FColor> Color;
    constexpr int Total=Runs*(Span+1)*2;
    Vert.Reserve(Total);Normal.Reserve(Total);Indices.Reserve(Runs*Span*6);UV.Reserve(Total);Color.Reserve(Total);
    for(int j=-1;j<Runs-1;++j)
    {
        // Continuous section index avoids a flash when winding wraps.
        const Block Mark=(j-Advance-(I==1?2:3))%6==0?Slip(I):Tail(I);
        for(int k=0;k<=Span;k++)
        {
            double U=k/double(Span);
            double T=FMath::Clamp(j+Winding+U,0.,double(Extent));
            V Tangent=Point(I,FMath::Min(T+.013,7.))-Point(I,FMath::Max(T-.013,0.));
            V N=Across(I,T);
            V Z=V::CrossProduct(Tangent,N).GetSafeNormal();
            V Frame=Point(I,T)-Reel(I,0);
            double Flap=FMath::Sin(T*UE_PI)*FMath::Sin((T*.5+Winding)*UE_TWO_PI);
            Frame+=Z*(.47*Flap*Breathe);
            for(int s:{-1,1})
            {
                const double W=Width(I,T);
                double H=.5+.5*FMath::Cos(UE_PI*T);
                double Shadow0= .60+.4*FMath::Abs(FMath::Sin(UE_PI*(T+.08)))+.11*H;
                Vert.Add(Frame+N*(W*s));Normal.Add(Z);
                UV.Add(Mark.Sample(.5+.5*s,1.-U));
                const uint8 V0=uint8(FMath::Clamp(Shadow0*255.,0.,255.));
                Color.Add(FColor(V0,V0,V0,255));
            }
            if(k)
            {
                int V0=Vert.Num()-4;
                Indices.Append({V0,V0+2,V0+1,V0+1,V0+2,V0+3});
            }
        }
    }
    if(!Strip0->GetProcMeshSection(0))Strip0->CreateMeshSection(0,Vert,Indices,Normal,UV,Color,{},false);
    else Strip0->UpdateMeshSection(0,Vert,Normal,UV,Color,{});
}
void Working(AShiftScenery& S,float Start)
{
    auto& D=*S.Dir;
    bool InPress=Start>=0;
    bool Changed=InPress||D.Current>=EShift::Talent;
    bool Near=D.Here().Y<-108&&D.Here().X>=-236&&D.Here().X<377;
    bool OnCamera=Near&&!D.R.Inside;
    float& Last=S.Times.FindOrAdd("CometLive",-99.f);
    float& Phase=S.Times.FindOrAdd("CometPhase",0);
    const bool Fill=D.Current==EShift::Dispatch;
    const float Clock0=InPress?Start+Phase:D.Clock;
    float& LastCondition=S.Times.FindOrAdd("CometTurn",-1.f);
    int Status=InPress?1:Changed?2:0;
    bool ChangedState=Status!=int(LastCondition);
    if(!InPress)Phase=D.Clock;
    if(!ChangedState&&!OnCamera&&!InPress)return;
    if(!ChangedState&&!InPress&&FMath::Abs(D.Clock-Last)<.041f)return;
    Last=D.Clock;LastCondition=Status;
    if(ChangedState)
    {
        S.Hide("TriplicateBacklog",Status!=2);
        for(int j=0;j<3;j++)S.Hide(K(TEXT("CometStatus"),j),j!=Status);
        S.Tint("PressSpot",Status==2?Mint:Status==1?Milk:Butter,-4.f);
    }
    float Sway=Wave(Clock0*1.71);
    const float Spool=InPress?Blend(Start,.04f,1.56f):Changed?1.f:0.f;
    float N=Phase*(Fill?.18f:.073f);
    if(InPress)N+=Spool*1.78f;
    float U=InPress?InOut(Start,0,.63f,.66f,1.33f):(Fill?.5f+Sway*.5f:0);
    S.Pose("ScanRay",{0,28.*U,0});
    S.Hide("ScanRay",!InPress&&!Fill);
    for(int j=0;j<3;j++)
    {
        float Take=InPress?Blend(Start,.15f+.20f*j,1.09f+.18f*j):Spool;
        // The original is already being printed. The surviving stubs make it
        // clear that the two idle channels are waiting to steal a carbon copy.
        float Length=j==1?7.f:(Fill||Changed?1.31f:1.03f)+Take*(Fill||Changed?5.69f:5.97f);
        float L=N*(1+.16f*j)+.32f*j;
        if(j!=1&&Take<=0)L=.12f;
        Unroll(S,j,Length,L,InPress?1.6f:.41f);
        for(int k=0;k<8;k++)
        {
            float Spin=(j==1||Take>0)?N:0;
            S.Pose(K(TEXT("Crank"),j,k),V::ZeroVector,Rot(0,Spin*(k%2?330:-330),0));
        }
    }
}
}
void CopyShop(AShiftScenery& S,bool Inner)
{
    CopyRoom::Label(S,Inner);
    if(Inner){CopyRoom::Returns(S);return;}
    CopyRoom::Mill(S);
    CopyRoom::Supply(S);
    for(int i=0;i<3;i++)CopyRoom::MakeRun(S,i);
    CopyRoom::Working(S,-1);
}
void Typesetter(AShiftScenery& S)
{
    CopyRoom::Follow(S,false);
    if(S.InsideReady)CopyRoom::Follow(S,true);
    CopyRoom::Working(S,-1);
}
bool AtCopyGlass(AShiftScenery& S)
{
    auto& D=*S.Dir;
    auto& Q=D.R.Study;
    // A match cut from the actual platen to a walkable sheet. Never replay
    // the optical transition on old saves; reduced motion bypasses it entirely.
    if(Q.Trip.Rail<=0||Q.Scene||D.Settings->Gentle||Q.Seconds>=Q.Trip.Rail)return false;
    CopyRoom::Working(S,Q.Seconds);
    const float Open=Blend(Q.Seconds,.0f,.92f);
    const float Zoom=Blend(Q.Seconds,.88f,1.68f);
    V Here=FMath::Lerp(V(-92,-409,168),V(-23,-484,204),Open);
    V Aim=FMath::Lerp(V(-10,-639,174),V(-15,-634,134),Open);
    Here=FMath::Lerp(Here,V(-11,-619,146),Zoom);
    Aim=FMath::Lerp(Aim,V(-11,-626,118),Zoom);
    S.FocusCamera(Here,Aim,67.f-21*Zoom);
    return true;
}
}
