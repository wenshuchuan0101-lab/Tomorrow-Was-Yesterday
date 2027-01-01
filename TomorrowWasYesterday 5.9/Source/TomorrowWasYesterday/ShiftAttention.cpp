#include "ShiftBook.h"
#include "ShiftFlow.h"
#include "Components/SceneCaptureComponent2D.h"
#include "Engine/World.h"
#include "Engine/StaticMeshActor.h"
#include "Engine/StaticMesh.h"
#include "EngineUtils.h"
#include "Components/StaticMeshComponent.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "ProceduralMeshComponent.h"
#include "GameFramework/Character.h"

namespace Notebook
{
namespace Corridor
{
// The carts between the two rows of desks are obstacles, not targets on a
// linear rail. Each has a different manual release on its accessible side.
const V Finds[]={{569,223,6},{416,362,6},{194,171,6},{-97,234,6}};
const V Locks[]={{508,284,0},{353,284,0},{125,281,0}};
const V Stops[]={{555,271,0},{415,306,0},{183,250,0}};
const V Elbow(730,285,3.68);
double Openness(const FSketchbook& N,int I){return Ease(N.Slider[I]);}
double Facing(V From,V To,float Angle)
{
    return DeltaAngle(Angle,(To-From).Rotation().Yaw);
}
V Landmark(V P,int I)
{
    if(P.X>687&&P.Y>325)return Elbow;
    if(I>0&&P.X>Locks[I-1].X-26&&P.Y<254)return Stops[I-1];
    if(I>0&&P.X>Locks[I-1].X-26&&P.Y>310)return Stops[I-1];
    V Destination=Finds[I];
    if(P.X>Destination.X+59.)return {Destination.X,283.,4.};
    return Destination;
}
bool Barrier(const FSketchbook& N,V P)
{
    for(int i=0;i<3;i++)
        if(Openness(N,i)<.74&&FMath::Abs(P.X-Locks[i].X)<8.6&&FMath::Abs(P.Y-Locks[i].Y)<92)return true;
    // Each object has its own footprint, including the clips on the paper tent.
    for(int i=0;i<4;i++)
        if(Gap(P,Finds[i])<(i==3?17.:12.8))return true;
    for(int s:{-1,1})if(FMath::Abs(P.X-731-28*s)<5.7&&FMath::Abs(P.Y-394)<26.)return true;
    return false;
}
void Bottle(AShiftScenery& S,FName Tag,V P,V Size,uint32 Hue,Rot Face=Rot::ZeroRotator,float Glow=1.2f,USceneComponent* Parent=nullptr)
{
    S.Piece(Tag,"Folio",P,Size,Hue,Face,Parent,Glow);
}
void Keepsake(AShiftScenery& S,USceneComponent* Parent)
{
    // This anchor is still used by the office logic. Only retire the four
    // overlapping visible proxy cubes while the new binding is on stage.
    AStaticMeshActor* Anchor=nullptr;
    for(TActorIterator<AStaticMeshActor> It(S.GetWorld());It;++It)
        if(It->ActorHasTag("DualClue")&&V::DistSquared(It->GetActorLocation(),V(-99,222,7))<.25)
        { Anchor=*It;break; }
    if(Anchor)
    {
        const V Offsets[]={{0,0,0},{1,0,2},{-3,-3,2.8},{10,-4,3}};
        for(TActorIterator<AStaticMeshActor> It(S.GetWorld());It;++It)
        {
            if(It->GetLevel()!=Anchor->GetLevel())continue;
            auto* Mesh0=It->GetStaticMeshComponent();
            if(!Mesh0||Mesh0->bHiddenInGame||!Mesh0->GetStaticMesh()||Mesh0->GetStaticMesh()->GetFName()!="Cube")continue;
            for(auto Local:Offsets)
                if(V::DistSquared(It->GetActorLocation(),Anchor->GetActorLocation()+Local)<.04)
                {
                    S.FileProxies.Add(Mesh0);
                    Mesh0->SetHiddenInGame(true,false);break;
                }
        }
    }
    // A separate, flat envelope supports the upright diary. No collision
    // component is destroyed, moved or disabled when changing this art.
    Bottle(S,NAME_None,{-1.5,-.35,-6.68},{17.,29.1,1.12},0x934653,Rot(0,-3,0),.54f,Parent);
    Bottle(S,NAME_None,{-.41,-.41,-6.02},{16.,28.6,.38},0xe3b97b,Rot(0,-5,0),.48f,Parent);
    Bottle(S,NAME_None,{1.6,-.42,-5.86},{13.8,27.8,.24},0xffedc7,Rot(0,1,0),.41f,Parent);
    Bottle(S,NAME_None,{7.32,4.8,-5.67},{1.78,4.45,.15},0xb34534,Rot(0,1,0),.46f,Parent);
    // A folded swallow stamped into the binding. The small bas-relief
    // uses two-sided facets, not intersecting circles from the old mock-up.
    UProceduralMeshComponent* Motif=NewObject<UProceduralMeshComponent>(S.EchoRoot);
    Motif->SetCastShadow(false);
    int32 PieceNo=0;
    auto FoldFace=[&](V A,V B,V C,uint32 Tone)
    {
        V Axis=((B-A)^(C-A)).GetSafeNormal();
        if(Axis.X<0.)Axis=-Axis;
        TArray<V> Points={A,B,C};
        TArray<int32> Indices={0,1,2,2,1,0};
        TArray<V> Normals={Axis,Axis,Axis};
        TArray<V2> Coords;
        TArray<FColor> Hues;
        TArray<FProcMeshTangent> Tangents;
        Motif->CreateMeshSection(PieceNo,Points,Indices,Normals,Coords,Hues,Tangents,false);
        Motif->SetMaterial(PieceNo++,S.ColorFor(Tone,.74f));
    };
    V K(5.58,.34,1.21),Neck(5.74,.64,3.5),Head(5.54,-.14,5.86);
    V BlueTip(5.38,6.28,5.35),WingTip(5.38,-5.47,4.92);
    V Back(5.42,3.21,.87),Front(5.43,-3.44,1.56);
    FoldFace(K,Neck,WingTip,0x288d93);
    FoldFace(K,Front,WingTip,0x214462);
    FoldFace(K,BlueTip,Neck,0xd95331);
    FoldFace(K,Back,BlueTip,0xec902e);
    FoldFace(Neck,Head,V(5.52,1.21,4.96),0xc13e36);
    FoldFace(Head,V(5.49,-1.48,4.58),V(5.51,.37,5.38),0xe39635);
    FoldFace(K,V(5.4,.61,-1.06),Back,0x264168);
    S.Track(Motif,"DiarySwallow",Parent);
    for(int j:{-1,1})
    {
        Bottle(S,NAME_None,{4.68,0,j*7.17+1.93},{.22,23,.105},0xd3a651,Rot::ZeroRotator,.56f,Parent);
        for(int k:{-1,1})
            S.Piece(NAME_None,"Roll",{4.71,k*8.,2.35+j*4.61},{.62,.62,.28},0xdca460,Rot(90,0,0),Parent,.49f);
    }
}
void Fold(AShiftScenery& S,FName Id,V P,double K0,uint32 Hue,Rot Aim=Rot::ZeroRotator)
{
    auto* A=S.Root(Id,P,Aim);
    for(int Side0:{-1,1})
    {
        S.Piece(NAME_None,"Wing",V(0,4.3*Side0,1.7)*K0,V(7.6,10.1,.5)*K0,Hue,Rot(10,-23*Side0,-Side0*26),A,8.1f);
        S.Piece(NAME_None,"Leaf",V(-4,1.1*Side0,1.)*K0,V(6.,2.5,.36)*K0,Hue,Rot(18,-Side0*19,0),A,3.1f);
    }
    S.Piece(NAME_None,"Pear",V::ZeroVector,V(9.,2.7,2.6)*K0,Persimmon,Rot(0,90,0),A,3.3f);
    S.Piece(NAME_None,"Leaf",V(4.7,0.,1.7)*K0,V(4.3,1.6,.67)*K0,Warm,Rot(28,0,0),A,4.6f);
}
}
void Book::Drive(float Dt)
{
    using namespace Corridor;
    const float Throttle=GoHeld(EKeys::W)-GoHeld(EKeys::S),Spin=GoHeld(EKeys::D)-GoHeld(EKeys::A);
    bool Motor=Spin!=0||Throttle!=0;
    N.Idle=Motor?0:N.Idle+Dt;
    auto Goal=Landmark(T.Place,T.Stage);
    if(Spin!=0)T.Yaw=FRotator::NormalizeAxis(T.Yaw+Spin*Dt*104.f*G.Settings->Sensitivity);
    else if(N.Hint>1.39f)
        T.Yaw=FMath::FixedTurn(T.Yaw,float((Goal-T.Place).Rotation().Yaw),137.f*Dt);
    T.Speed=V::ZeroVector;
    if(Throttle!=0)
    {
        // No coasting after release. Move a real probe in the existing office
        // and slide tangentially along chair legs; the new gates are articulated.
        auto StartPt=T.Place;
        FCollisionQueryParams Query(SCENE_QUERY_STAT(SixPageRobot),false,G.Bot);
        if(G.Bot)
        {
            TArray<AActor*> Shell;
            G.Bot->GetAttachedActors(Shell,true,true);Query.AddIgnoredActors(Shell);
        }
        Query.AddIgnoredActor(G.Walker);Query.AddIgnoredActor(G.Set);
        Query.AddIgnoredActor(G.Desk);Query.AddIgnoredActor(G.Deploy);
        auto Try=[&](V D)
        {
            auto P=T.Place+D;
            if(P.X>799||P.X<-161||P.Y>579||P.Y<120||Barrier(N,P))return false;
            V Up=Zed(.72);
            FHitResult Wall;
            if(G.GetWorld()->SweepSingleByChannel(Wall,T.Place+Up,P+Up,FQuat::Identity,ECC_Visibility,FCollisionShape::MakeSphere(3.23f),Query))
            {
                if(!Wall.bStartPenetrating||D.Dot(Wall.Normal)<-.01)
                {
#if !UE_BUILD_SHIPPING
                    if(G.IsTest&&F.Seconds>S.Times.FindRef("HitLast")+.41)
                    {
                        S.Times.Add("HitLast",F.Seconds);
                        UE_LOG(LogTemp,Display,TEXT("Notebook | wheel at %s touches %s / %s, normal %s"),
                            *T.Place.ToString(),*GetNameSafe(Wall.GetActor()),*GetNameSafe(Wall.GetActor()?Wall.GetActor()->GetAttachParentActor():nullptr),*Wall.Normal.ToString());
                    }
#endif
                    return false;
                }
            }
            T.Place=P;
            return true;
        };
        V Delta=Rot(0,T.Yaw,0).Vector()*Dt*(Throttle>0?59.:-44.);
        int Samples=FMath::Max(1,FMath::CeilToInt(Delta.Size()/1.45));
        Delta/=Samples;
        for(int i=0;i<Samples;i++)if(!Try(Delta))
        {
            if(FMath::Abs(Delta.X)>.001)Try(U(Delta.X));
            if(FMath::Abs(Delta.Y)>.001)Try(Side(Delta.Y));
        }
        T.Speed=(T.Place-StartPt)/FMath::Max(.001f,Dt);
        G.R.Robot=T.Place;T.Gait+=Gap(T.Place,StartPt);
        if(G.Bot)G.Bot->SetActorLocationAndRotation(T.Place,Rot(0,T.Yaw,0),false,nullptr,ETeleportType::TeleportPhysics);
    }
    if(!Motor)N.Still+=Dt;else N.Still=0.f;
    auto Amount=Throttle!=0?.45f+.55f*FMath::Min(1.f,float(T.Speed.Size())/43.f):Spin!=0?.46f:0.f;
    // Work is sacrificed for intentional exploration, never for reading, being
    // paused, watching a clue or learning a control in the first paper tunnel.
    if(Amount>0&&N.BeatTime>.9f&&F.Seconds>2.5&&N.Ink<0&&N.Coast<=0)
        N.Balance=FMath::Max(0.f,N.Balance-Dt*Amount/(FMath::Clamp(GetDefault<UShiftFlow>()->ExplorationSeconds,4.f,42.f)*(Assist()?1.696f:1.f)));
    if(N.Balance<.33f&&N.Chime<=0.f)
    {
        N.Chime=FMath::Lerp(.51f,1.43f,N.Balance/.33f);
        G.Sound("Paper",.31f,ESoundBus::FX,.76f);
    }
    const float Rate=FMath::Clamp(N.Mask>N.Balance?GetDefault<UShiftFlow>()->RetreatRate:GetDefault<UShiftFlow>()->RecoveryRate,1.f,14.f);
    N.Mask=FMath::Lerp(N.Mask,N.Balance,1.f-FMath::Exp(-Rate*Dt));
    if(N.Balance<=0)
        N.Mask=FMath::Max(0.f,N.Mask-.051f*Dt);
    if(FMath::Abs(N.Balance-N.Mask)<.00015f)N.Mask=N.Balance;
}
void Book::Surface(float Dt)
{
    N.Hint=FMath::Max(0.f,N.Hint-Dt);
    N.Coast=FMath::Max(0.f,N.Coast-Dt);
    N.Chime=FMath::Max(0.f,N.Chime-Dt);
    if(N.Ink>=0)
    {
        float Old=N.Ink;N.Ink+=Dt;
        if(Old<.175f&&N.Ink>=.175f)G.Sound("Stamp",.63f);
        if(N.Ink>.75f){N.Ink=-1.f;N.Jobs++;G.Sound("Paper",.39f);}
    }
    for(int i=0;i<3;++i)N.Slider[i]=FMath::FInterpConstantTo(N.Slider[i],T.Stage>i?1.f:0.f,Dt,1.13f);
    if(N.Exit==1)
    {
        N.ExitTime+=Dt;N.Mask=FMath::Max(0.f,N.Mask-Dt);
        if(N.ExitTime>1.43f)G.OpenChapter(1,true);
        return;
    }
    Drive(Dt);
    if(N.Mask<=0.f&&N.Balance<=0.f)
    {
        N.Exit=1;N.ExitTime=0;N.Lost++;G.Held.Reset();G.Sound("Warn",.54f);
        // Persist the failed state. Even a load during this beat restarts.
        G.Store(false);
    }
}
void Book::Refill()
{
    if(N.Exit||N.Ink>=0||OnBook())return;
    N.Balance=FMath::Min(1.f,N.Balance+.455f);
    N.Ink=0;N.Coast=.95f;N.Taught=true;
    N.Chime=1;
    G.Sound("Paper",.4f);
}
void Book::ClearRoom()
{
    using namespace Corridor;
    if(Locked())return;
    int I=T.Stage;
    if(Gap(T.Place,Finds[I])>(I==3?59:51))
    {
        if(N.Hint<=0)N.Hint=2.53f;
        return;
    }
    if(I<3)
    {
        static const FName Keys[]={"HalfBird","BlueThread","Sketch"};
        static const TCHAR* Texts[]={
            TEXT("工位下的票夹里，压着半只纸鸟。姐姐折的翅膀总是一长一短。"),
            TEXT("蓝线缠了好几圈。小时候，我总把它系在她的笔上。"),
            TEXT("一张改了又改的草图，纸上沾着她日记封面的红漆。")};
        Count(Keys[I],Texts[I]);
        N.Found|=1<<I;N.Coast=1.2f;
        AdvanceStep(I+1);
        G.Sound(I==1?"Wing":"Paper",.6f);
    }
    else
    {
        G.R.Memo=true;G.R.Flags.AddUnique("TinyBook");
        NewJournal(1);
    }
}

void Book::LookOffice(bool Build)
{
    using namespace Corridor;
    if(Build)
    {
        CreatePanel(V(657,396.3,137),V(628.6,392.9,78),81.2f,1440,900);
        // An abandoned folder becomes a low A-frame tunnel. Two bulldog clips
        // serve as its feet. It gives the palm-sized observer a scale reference.
        for(int i:{-1,1})
        {
            V P(731+i*15,394,16);
            Bottle(S,NAME_None,P,V(43,55,1.47),i>0?0xa04636:0xe3ab49,Rot(-i*46,0,0));
            Bottle(S,NAME_None,P-Zed(.84),V(42.2,52,.5),Paper,Rot(-i*46,0,0));
            Bottle(S,NAME_None,V(731+i*28,394,1.67),V(4.,46,3.3),0x203543);
        }
        Bottle(S,NAME_None,V(731,394,31.),V(3,55,2.1),0x223e62);
        // Desk tray, reel of parcel string and wooden pencil rack.
        for(int i=0;i<3;i++)
        {
            auto* Bar=S.Root(Token(TEXT("GateFold"),i),Locks[i]+Side(-80));
            if(i==0)
            {
                for(int j=0;j<3;j++)
                    Bottle(S,NAME_None,V(0,80,3.3+j*6),V(10,160,6.),j==1?0x872b3e:0x2a3756,Rot::ZeroRotator,.55f,Bar);
                for(int j=0;j<7;j++)
                {
                    Bottle(S,NAME_None,V(5.41,80,3.5+2.1*j),V(.45,153.,2.12),j%2?0xd9b47d:0xcc9857,Rot::ZeroRotator,.66f,Bar);
                    Bottle(S,NAME_None,V(5.94,25+14*j,14.+j%2*2.3),V(.55,11,3.1),j%3?Red:Warm,Rot::ZeroRotator,2.1f,Bar);
                }
            }
            else if(i==1)
            {
                for(int j=0;j<3;j++)
                    S.Piece(NAME_None,"Roll",V(j*1.2,80,2.4+4.74*j),V(4.9,4.9,174),j==2?0x717889:0x235562,Rot(0,0,90),Bar,.79f);
                for(int j=0;j<8;j++)Bottle(S,NAME_None,V(.6,10.+j*20.,6.),V(7.2,.88,13.3),0x2e5979,Rot(-13,0,0),.87f,Bar);
            }
            else
            {
                for(int j=0;j<4;j++)
                {
                    V Tip=V(j%2,80,2.4+j*4.6);
                    S.Piece(NAME_None,"Roll",Tip,V(4.86,4.86,158.),j%2?Warm:Red,Rot(0,0,90),Bar,2.4f);
                    for(int s:{-1,1})S.Piece(NAME_None,"Roll",Tip+Side(s*72),V(5.1,5.1,5.),Dove,Rot(0,0,90),Bar,1.f);
                }
            }
            // Fixed casing and moving tool have different pivots. The
            // original trigger radius, orientation and opening score are shared.
            const Rot Facing0(0,i==1?-90.:90.,0);
            auto* Base0=S.Root(Token(TEXT("CounterCase"),i),Finds[i],Facing0);
            const uint32 CaseCoat=i==0?0x344258:i==1?0x244f56:0x764039;
            constexpr uint32 Brass=0xaf7641,Butter0=0xe5b484,Claret=0x8e2d36;
            const Rot Axle(0,0,90);
            auto Box0=[&](V P,V Size,uint32 Dye,Rot Q=Rot::ZeroRotator)
                {Bottle(S,NAME_None,P,Size,Dye,Q,.46f,Base0);};
            Box0({0,0,-5.31},{15.6,21.4,1.22},0x262132);
            Box0({0,0,-2.99},{15.1,20.9,3.66},CaseCoat);
            Box0({0,0,-1.12},{15.45,21.4,.46},Brass);
            Box0({0,0,-.73},{15.66,21.66,.64},CaseCoat);
            Box0({7.56,0,-3.25},{.23,10.44,2.63},0x272132);
            Box0({7.77,0,-3.18},{.3,8.51,1.51},Brass);
            Box0({7.94,0,-3.21},{.31,6.76,.62},0x573444);
            for(int j:{-1,1})
            {
                S.Piece(NAME_None,"Roll",{7.57,8.66*j,-3.1},{.79,.79,.47},Butter0,Rot(90,0,0),Base0,.68f);
                Box0({6.99,9.9*j,-2.51},{1.1,.91,3.25},Brass);
            }
            const V Hinge=i==0?V(-3,0,2.2):i==1?V(.1,0,7.15):V(-3.,0,4.94);
            auto* Button=S.Root(Token(TEXT("PaperLock"),i),Hinge,Rot::ZeroRotator,Base0);
            auto Bar0=[&](V P,double R0,double H0,uint32 Dye)
                {S.Piece(NAME_None,"Roll",P,{R0,R0,H0},Dye,Axle,Button,.66f);};
            auto Slab0=[&](V P,V Size,uint32 Dye,Rot Q=Rot::ZeroRotator)
                {Bottle(S,NAME_None,P,Size,Dye,Q,.62f,Button);};
            if(i==0)
            {
                // A folded spring clip. The two wire returns join the same
                // rotating shaft as the thumb piece; the box stays on the floor.
                for(int j:{-1,1})
                {
                    Box0({-3.,j*8.08,1.07},{3.91,1.35,3.06},0x383744);
                    Bar0({0,j*8.37,0},2.81,2.38,Brass);
                    Bar0({0,j*9.72,0},1.41,.53,Claret);
                    S.Piece(NAME_None,"Roll",{.67,j*4.54,5.3},{.64,.64,11.34},0xb5997b,Rot(-7,0,-19.*j),Button,.75f);
                    S.Piece(NAME_None,"Roll",{2.46,5.2*j,.61},{.59,.59,6.14},Brass,Rot(72,0,0),Button,.82f);
                }
                Bar0({},5.02,15.2,Claret);
                for(int j=-3;j<=3;j++)Bar0({0,j*.77,0},5.22,.55,0xb06043);
                Slab0({5.1,0,1.6},{1.31,12.9,1.73},0x96403e);
                Slab0({1.3,0,10.55},{3.12,15.16,2.42},0x982128);
                Slab0({2.84,0,10.53},{.26,13.13,1.09},0xcf5941);
                for(int k=0;k<4;k++)Box0({2.6,.25*k,-.23+k*.31},{9.3,14,.33},k%2?0xc7a990:0xf0c592,Rot(0,5-k*3,0));
            }
            else if(i==1)
            {
                // The turned spool winds under tension over the front guide.
                for(int j:{-1,1})
                {
                    Box0({0.,j*8.59,3.56},{3.74,1.,8.38},CaseCoat,Rot(-8.,0,0));
                    Bar0({0,j*6.71,0},14.7,1.27,0x8c4830);
                    Bar0({0,j*7.33,0},12.6,.63,Brass);
                    Bar0({0,j*9.3,0},2.28,2.23,0xd08a44);
                    for(int k=0;k<3;++k)
                        Slab0({0,7.69*j,0},{10,.47,1.},Claret,Rot(60*k,0,0));
                }
                Bar0({},10.7,12.7,0x173854);
                for(int j=-7;j<=7;j++)Bar0({0,j*.795,0},11.91,.83,j%2?0x146079:0x1e627a);
                Slab0({5.91,.31,0.},{.31,10.,1.1},0x599497,Rot(0,0,-24.));
                S.Piece(NAME_None,"Roll",{6.1,-2.7,2.82},{.56,.56,8.9},0x3c8591,Rot(8.7,0,0),Base0,.64f);
                Box0({6.82,-2.75,.07},{1.36,4.1,1.12},Butter0);
            }
            else
            {
                for(int j=0;j<6;++j)
                    Box0({.2,0,.11+j*.55},{14.3,19.6,.59},j%2?0xe3bb84:0xf1dcc1,Rot(0,-8+j*2.,0));
                Box0({1.,4.6,1.91},{13.98,2.48,4.36},Claret);
                Box0({4.37,-2.63,3.36},{6.6,9.6,.36},0xe6a457,Rot(0,4,0));
                Bar0({},4.43,16.8,0xdcc09a);
                for(int j:{-1,1})
                {
                    Bar0({0,j*8.5,0},4.62,.78,Brass);
                    Bar0({0,j*8.98,0},3.46,.24,0xdfab73);
                    Bar0({0,j*9.18,0},2.61,.34,0x543649);
                }
                Slab0({1.61,.54,1.18},{5.11,14.91,.41},0xedd7ad,Rot(-19,0,0));
                Slab0({3.74,-2.2,.41},{2.26,3.36,.66},0xb43736,Rot(-19,0,0));
            }
        }
        auto* Diary=S.Root("DiaryCover",Finds[3]+Zed(1.32),Rot(0,25,0));
        Bottle(S,NAME_None,V(0,0,2),V(8.,27.,15.4),0xb9926b,Rot::ZeroRotator,.62f,Diary);
        for(int k:{-1,1})
            Bottle(S,NAME_None,{4.14*k,0,1.93},{.98,28.14,16.1},0x81313b,Rot::ZeroRotator,.69f,Diary);
        Bottle(S,NAME_None,{4.83,.4,2.37},{.59,13.6,9.},0xd99c5a,Rot::ZeroRotator,.69f,Diary);
        Bottle(S,NAME_None,{5.16,.4,2.37},{.31,12.8,8.2},0xf2d9ac,Rot::ZeroRotator,.58f,Diary);
        Keepsake(S,Diary);
        Bottle(S,NAME_None,{4.69,10.4,2.},{.94,1.2,16.2},0x325061,Rot::ZeroRotator,.5f,Diary);
        for(int j=0;j<5;j++)S.Piece(NAME_None,"Rim",{0,-13.54,j*3.-4},{11,5.,1.1},0xc08a51,Rot::ZeroRotator,Diary,.76f);
        Fold(S,"Messenger",V::ZeroVector,.84,Warm);
        // A handful of dropped scraps. Wide floor areas stay clear of HUD arrows.
        for(int i=0;i<9;i++)
        {
            V P(712-90*i,267+(i%3)*21,.63);
            Bottle(S,NAME_None,P,V(7.,12.,.28),i==0||i==6?Rose:Paper,Rot(0,41*i,0));
            Bottle(S,NAME_None,P+Zed(.19),V(2.,7.,.14),i%3?0x7e888a:Red,Rot(0,41*i,0));
        }
    }
    const double Now=Seconds();
    for(int i=0;i<3;i++)
    {
        const double U0=Openness(N,i);
        S.Pose(Token(TEXT("GateFold"),i),Zed(U0*(i==0?24:32)),Rot(0,i==2?0:-7*U0,i==2?-17.*U0:0.));
        S.Pose(Token(TEXT("PaperLock"),i),Zed(i==T.Stage?.072*Wave(3*Now):0.),
            Rot(i==0?-41.*U0:i==1?720.*U0:-233.*U0,0,0));
    }
    int Which=T.Stage;
    V Way=Landmark(T.Place,Which);
    double Flock=Ease(N.BeatTime/.97f);
    auto Aim=(Which==0?V(729,391,13):Finds[Which-1]+Zed(9.))*(1.-Flock)+(Way+Zed(Which==3?15.5:12.))*Flock;
    S.Pose("Messenger",Aim+Zed(1.26*Wave(Now*3.6)+11.*FMath::Sin(Flock*UE_PI)),
        Rot(8*Wave(Now*2.),(Way-T.Place).Rotation().Yaw+175,15.*Wave(Now*2.7)),Same(Gap(T.Place,Way)<47?.49:1));
    // Content on this fixed feed is stationary between stamp / slide clips.
    // Retain the last frame of the live RT then resume on the very first
    // motion frame. The feather, attention clock and hit test always run at
    // viewport cadence. Let exposure and TAA settle before idling the lens.
    if(S.DeskEye)
    {
        S.DeskSpill(true);
        float& KeepLive=S.Times.FindOrAdd("WorkFeed",1.9f);
        if(Build)KeepLive=1.9f;
        else if(N.Ink>=0.f)KeepLive=FMath::Max(KeepLive,.46f);
        else KeepLive=FMath::Max(0.f,KeepLive-G.GetWorld()->GetDeltaSeconds());
        S.DeskEye->bCaptureEveryFrame=KeepLive>0.f;
    }
    WriteFlag(G.Story,"IsResignation",false);
    Put(G.Story,"SlideAlpha",N.Ink>.58?Inter(N.Ink,.58,.74):1.f);
    Put(G.Story,"DocumentPhase",N.Ink>=0&&N.Ink<.58?2:1);
    if(N.Ink>=0)Put(G.Story,"StampStartedAt",G.GetWorld()->GetTimeSeconds()-N.Ink);
    T.Track=T.Place+Zed(3.1);
    G.SetCam(T.Track,Rot(3.16,T.Yaw,0),91.6f);
}
void Book::SplitOffice(FShiftDraw& D)
{
    using namespace Corridor;
    G.DissolveScenery(D,false);
    MaskedImage(D);
    if(OnBook())return;
    if(N.Exit)
    {
        float A=InOut(N.ExitTime,0,.28f,1.21f,1.43f);
        D.Haze(800,450,1540,933,.86f*A,0x532332);
        D.Line(TEXT("他们发现了我。"),800,451,28,A,650);
        return;
    }
    const double W=Width();
    if(!N.Taught||N.Balance<.5f||N.Hint>0||OverWork(G.Pointer))
    {
        V2 J(FMath::Max(24.,W),FMath::Max(27.,.826*W));
        float Brightness=Inter(N.Mask,.004,.067)*(N.Ink>=0?.18:.95);
        if(Brightness>.01)
        {
            const float Weight=26.f+6.f*Inter(N.Mask,.46,.15);
            D.Word(TEXT("J"),J.X+1,J.Y+2,Weight,0x28333e,1,true,Brightness);
            D.Word(TEXT("J"),J.X,J.Y,Weight,0xfff9df,1,true,Brightness);
        }
    }
    const V Destination=Finds[T.Stage];
    double Gap0=Gap(T.Place,Destination);
    auto P=Destination+Zed(14);
    if(Gap0<51.)
    {
        double Angle=Facing(T.Place,P,T.Yaw);
        if(FMath::Abs(Angle)<32)EchoAt(D,P-Zed(T.Stage==3?4.:7.),true);
        else D.Cue(TEXT("E"),800,661,23,true);
    }
    if((T.Gait<17&&F.Seconds>1.8&&N.Lost==0)||N.Hint>0)
        D.Line(TEXT("W  A  S  D"),1057,803,19,.96f,500);
    if(N.Hint>0&&N.Mask>.15&&N.Balance<.8)D.Line(TEXT("照看工位"),FMath::Max(69.,W*.82),1.06*W,18,.86f,185);
    if((!N.Taught&&N.Balance<.58&&N.Balance>.29)||(N.Lost&&T.Gait<15))
        D.Line(TEXT("盖一下章，把工作拉回来。"),808,728,22,.9f,755);
    if(T.Stage>0&&N.BeatTime<3.6)
    {
        const TCHAR* Descriptions[]={TEXT("纸鸟……是她折的。"),TEXT("我的蓝线还系在上面。"),TEXT("这个角，是她日记上的。")};
        D.Line(Descriptions[T.Stage-1],976,758,22,InOut(N.BeatTime,0,.35f,2.74f,3.58f),774);
    }
    else
    {
        auto P0=Landmark(T.Place,T.Stage);
        const double Angle=Facing(T.Place,P0,T.Yaw);
        if(Gap0>=51.&&((N.Idle>5||N.Hint>0||FMath::Abs(Angle)>65)&&FMath::Abs(Angle)>35))
        {
            const bool Left=Angle<0;
            D.Bird(Left?73:1532,576.,.62,Seconds(),Paper,Warm);
            D.Cue(Left?TEXT("A"):TEXT("D"),Left?74:1530,642,19);
        }
    }
}
}
