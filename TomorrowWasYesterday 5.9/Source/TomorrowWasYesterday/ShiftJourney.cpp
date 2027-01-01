#include "ShiftLateCoin.h"
#include "ShiftTravelMesh.h"
#include "Camera/PlayerCameraManager.h"
#include "Components/SkeletalMeshComponent.h"

namespace Notebook
{
V Book::Target()const
{
    switch(Ch)
    {
    case 2:return TrailGoal();
    case 3:return DrawingGoal();
    case 4:return WordsGoal();
    case 5:return PalaceGoal();
    case 6:return EscapeGoal();
    default:return V::ZeroVector;
    }
}
void Book::Cushion(V& Eye,V At)const
{
    // Find the intersection of the camera boom with the actual rotated
    // prisms. Shape local clipping works for both tilted and moving decks.
    double FirstHit=1.;
    for(const auto& L:Decks)
    {
        if(!L.Active)continue;
        auto Begin=L.Local(At)+Zed(L.Span.Z*.5),End=L.Local(Eye)+Zed(L.Span.Z*.5);
        V Max=L.Span*.5+V(9.);
        double A=0.,B=1.;
        for(int k=0;k<3;k++)
        {
            double Direction=End[k]-Begin[k];
            if(FMath::Abs(Direction)<.01)
            {
                if(FMath::Abs(Begin[k])>Max[k]){B=-1;break;}
                continue;
            }
            double q=(-Max[k]-Begin[k])/Direction,w=(Max[k]-Begin[k])/Direction;
            if(q>w)Swap(q,w);
            A=FMath::Max(A,q);B=FMath::Min(B,w);
        }
        if(A<=B&&A>.008)FirstHit=FMath::Min(FirstHit,A-.033);
    }
    if(FirstHit<1.)
    {
        Eye=FMath::Lerp(At,Eye,FMath::Max(.17,FirstHit));
        Eye.Z+=FMath::Max(0.,.52-FirstHit)*177.;
    }
}

void Book::Lens(float Dt)
{
    if(Ch==2){Late::Follow(*this,Dt);return;}
    auto Focal=Target();
    if(N.Hint>3.38&&T.Speed.Size2D()<10&&!G.MouseHeld&&Gap(T.Place,Focal)>115.)
        T.Pivot.X=FMath::FixedTurn(float(T.Pivot.X),float((Focal-T.Place).Rotation().Yaw),Dt*168.f);
    // A pencil stroke also holds the left button. Keep the landing in
    // frame while the opposite page is being drawn, even on short strokes.
    const bool Turning=G.MouseHeld&&!(Ch==3&&G.DragNode>=0);
    V Front=Rot(0,T.Pivot.X,0).Vector(),Right=V::UpVector.Cross(Front);
    double Orbital=Ch==3?535:Ch==4?479:Ch==5?514:Ch==6?502:484;
    double Tilt=Ch==2?21.:Ch==5?28.:Ch==6?24.:26.;
    if(Ch==6&&N.Readiness<2)Tilt=17.;
    double Rack=0.;
    Tilt=LerpD(Tilt,9.,Rack);
    double Rise=FMath::DegreesToRadians(Tilt-T.Pivot.Y);
    V Pin0=T.Place+Zed(110.);
    V TravelDirection=V(T.Speed.X,T.Speed.Y,0).GetClampedToMaxSize(304.);
    V Bias=Ch==3?-Right*194.:V::ZeroVector;
    auto Camera=Pin0-Orbital*FMath::Cos(Rise)*Front+Zed(Orbital*FMath::Sin(Rise))+Bias*.63;
    auto Focus=Pin0+Front*(Ch==3?86.:140.)+TravelDirection*.144+Bias;
    const double Climb=FMath::Clamp(Focal.Z-T.Place.Z,-140.,297.);
    Focus.Z+=58.*Rack;
    if(Ch==6&&N.Readiness<2)Focus.Z+=53.;
    // A new objective can be hundreds of centimetres to the other side
    // of the player in a single tick. Ease just the automatic offset in
    // boom-local space. Never low-pass the control basis or travel speed.
    if(Ch>=3)
    {
        const V Towards=Focal-T.Place;
        const double Side0=FMath::Clamp(Towards.Dot(Right),-484.,484.);
        const double Depth0=Towards.Dot(Front);
        const double Span=FMath::Abs(Side0)+135.*(Ch==5?1.:Inter(Depth0,95.,-95.));
        const V Demand(Span,(Ch==3?.217:.415)*Side0,FMath::Clamp(.41*Depth0-96.,-248.,40.));
        const V Offset=Turning||N.Exit!=0?V::ZeroVector:Demand;
        V& Lead=S.Homes.FindOrAdd("LensRoom",Offset);
        if(F.Seconds<.06||T.Pause>0)Lead=Offset;
        else Lead=FMath::Lerp(Lead,Offset,1.-FMath::Exp(-(Turning?15.:6.3)*Dt));
        Camera-=Front*(.32*Lead.X);
        Camera.Z+=Lead.X*(Ch==5?.58:.44);
        Focus+=Right*Lead.Y+Front*Lead.Z;
        if(Ch==5&&N.Exit==0)Focus.Z+=42.*Inter(T.Place.Y,680.,880.);
    }
    if(Ch==6&&N.Exit==0&&N.Readiness<2)
    {
        // Two high files can pass between the lens and a runner taking
        // the ramp. Swing around the outside of the first before she
        // reaches its corner, then lift as the two routes reconverge.
        // The original deck sweep still clips manual or unusual angles.
        const double X=T.Place.X;
        const double Approach=Inter(Front.X,.44,.97)*Inter(FMath::Abs(T.Pivot.Y),39.,8.);
        const double Fork=Inter(X,532.,960.)*Inter(X,1555.,1130.)*Inter(T.Place.Y,320.,18.)*Approach;
        Camera=FMath::Lerp(Camera,T.Place-Front*171.+Zed(418.),Fork);
        Focus=FMath::Lerp(Focus,T.Place+Front*122.+Zed(90.),Fork);
        const double Bend=Inter(X,1490.,1932.)*Inter(X,2490.,2200.)*Inter(T.Place.Y,60.,225.)*Approach;
        const double Lane=FMath::Clamp(641.-T.Place.Y,86.,215.);
        Camera=FMath::Lerp(Camera,T.Place-Front*211.+Right*Lane+Zed(414.),Bend);
        Focus=FMath::Lerp(Focus,T.Place+Front*69.+Zed(111.),Bend);
        const double Meet=Inter(X,2310.,2670.)*Inter(X,3190.,2850.)*Approach;
        Camera=FMath::Lerp(Camera,T.Place-Front*169.+Zed(420.),Meet);
        Focus=FMath::Lerp(Focus,T.Place+Front*73.+Zed(102.),Meet);
    }
    if(Ch==6&&N.Readiness==2&&!N.Exit&&N.Threads<3)
    {
        // Clear the tall doorway behind the central release. As she moves
        // laterally, keep the distance to the protected face of the jamb.
        const double Into=Inter(T.Place.X,4010.,4370.)*Inter(T.Place.X,4890.,4590.)*Inter(Front.X,.45,.99);
        const double Margin=Camera.X-4059.;
        const double Clear=4059.+.5*(Margin+FMath::Sqrt(Margin*Margin+900.));
        Camera.X=LerpD(Camera.X,Clear,Into);
    }
    if(Ch==3&&(N.Exit==5||(OnBook()&&N.Leaf==3)))
    {
        // The page opens into the full composition. A slow lift leaves the
        // desk in the foreground before following the paper bird upwards.
        const double Flight=Inter(N.ExitTime,0.,2.93);
        const double Take=Inter(N.ExitTime,0.,1.04);
        const double Pull=Inter(Flight,.18,1.);
        const V Catch=V(3993+724*Flight,111+46*Wave(Flight*UE_PI),547+553*Flight);
        V Boom=FMath::Lerp(V(3407,56,785),V(3772,85,841),Pull);
        Camera=FMath::Lerp(Camera,Boom,Take);
        Focus=FMath::Lerp(Focus,Catch+Zed(17.+36.*Flight),Take);
    }
    if(Ch==5&&N.Exit==2)
    {
        double Reveal=Inter(N.ExitTime,.66,3.1);
        Camera=FMath::Lerp(V(-2840.,1039.,1545.),Camera,Reveal);
        Focus=FMath::Lerp(V(312.,-201.,302.),Focus,Reveal);
    }
    if(Ch==5&&(N.Exit==1||N.Leaf>=5))
    {
        // Keep both pans of the balance and the sister in view.
        V Pan=V(-2780.,522.,1385.);
        double Ticket=N.Leaf>=5?1.:Inter(N.ExitTime,1.9,5.34);
        Pan=FMath::Lerp(Pan,V(274.,-784.,674.),Ticket);
        Camera=FMath::Lerp(Camera,Pan,N.Leaf>=5?1.:Inter(N.ExitTime,0.,1.43));
        auto Goal0=FMath::Lerp(V(360,-116,188),V(336,-1532,614),Ticket);
        Focus=FMath::Lerp(Focus,Goal0,N.Leaf>=5?1.:Inter(N.ExitTime,0.,1.43));
    }
    if(Ch==6&&N.Exit==3)
    {
        Camera=T.Place+V(-368,-164,136);
        Focus=T.Place+V(190,7,111);
    }
    Cushion(Camera,Pin0);
    if(T.Track.IsNearlyZero()||F.Seconds<.06||(Camera-T.Track).Size()>3700||T.Pause>0)
    {
        T.Track=Camera;T.Aim=Focus;
    }
    else
    {
        double Weight=1.-FMath::Exp(-(Turning?19.:9.5)*Dt);
        double VWeight=1.-FMath::Exp(-(T.Fly||Turning?12.:N.Afoot?7.5:4.86)*Dt);
        auto Approach=FMath::Lerp(T.Track,Camera,Weight);
        Approach.Z=LerpD(T.Track.Z,Camera.Z,VWeight);
        T.Track=Approach;
        T.Aim=FMath::Lerp(T.Aim,Focus,Weight);
        Cushion(T.Track,Pin0);
    }
}
void Book::MoveCamera(V Eye,V At,float Field)
{
    G.SetCam(S.Studio+Eye,(At-Eye).Rotation(),Field);
}
void Book::SceneCamera()
{
    if(Ch==2){Late::Frame(*this);return;}
    if(Ch==4&&(N.Leaf==4||N.Exit||N.Parallax>.001))return;
    if(Ch==6&&(N.Exit==1||N.Exit==2||N.Exit>=4))return;
    if(Ch==6&&N.Exit==3)
    {
        // The paper bridge and the office are 180 degrees apart in world
        // space. Match the incoming focal length and both shoulder positions.
        // Only the local follow camera crosses the two unbounded grades.
        // Ease towards a neutral film response before the outgoing level
        // disappears, then back to the incoming one after it is visible.
        // Never write into any saved or streaming post-process volume.
        const float Cross=float(Inter(T.Place.X,5990.,6480.)*Inter(T.Place.X,7190.,6720.));
        if(Cross>.0001f&&G.PC&&G.PC->PlayerCameraManager)
        {
            FPostProcessSettings Bridge;
            Bridge.bOverride_ColorGainHighlights=true;
            Bridge.bOverride_ColorGainMidtones=true;
            Bridge.bOverride_ColorGainShadows=true;
            Bridge.bOverride_ColorSaturation=true;
            Bridge.bOverride_VignetteIntensity=true;
            Bridge.VignetteIntensity=.18f;
            Bridge.bOverride_LocalExposureHighlightContrastScale=true;
            Bridge.bOverride_LocalExposureShadowContrastScale=true;
            Bridge.LocalExposureHighlightContrastScale=1.f;
            Bridge.LocalExposureShadowContrastScale=1.f;
            G.PC->PlayerCameraManager->AddCachedPPBlend(Bridge,Cross,VTBlendOrder_Override);
        }
        double Return0=Inter(T.Place.X,6930.,8080.);
        MoveCamera(FMath::Lerp(T.Track,T.Place+V(-196,-12,158),Return0),
            FMath::Lerp(T.Aim,T.Place+V(37,0,137),Return0),72.-4.*Return0);
        return;
    }
    MoveCamera(T.Track,T.Aim,Ch==2?75.:Ch==3?74.:Ch==5?76.:72.);
}
void Book::Character(bool Build)
{
    if(Build)
    {
        if(auto* Body=S.ActorBody("LittleSister",Ch==4?TEXT("Yao"):Ch==2?TEXT("AprilRin"):TEXT("Rin"),V::ZeroVector,Rot::ZeroRotator))
        {
            Body->SetBoundsScale(1.5f);
            if(auto* Coat=Cast<UMaterialInstanceDynamic>(Body->GetMaterial(0)))
                Coat->SetScalarParameterValue("Nocturne",Ch==4?.37f:Ch==6?.59f:.03f);
        }
    }
    V At=T.Place;
    if(Ch==6&&N.Exit>=3)
    {
        S.Hide("LittleSister",true);return;
    }
    S.Hide("LittleSister",false);
    double Squeeze=N.Dive>0?.054*Wave(UE_PI*N.Dive/.22):0;
    Rot Face(0,T.Yaw,0);
    if(Ch==5&&N.Exit)Face.Yaw=-90;
    V Scale(1.+.59*Squeeze,1.+.59*Squeeze,1-Squeeze);
    S.Pose("LittleSister",At,Face,Scale);
    FName Action="Breathe";
    float Clip=F.Seconds;
    bool Cyclic=true;
    auto* Rig=Cast<UShiftTravelMesh>(S.Performers.FindRef("LittleSister").Get());
    const bool InAir=!N.Afoot&&!T.Fly&&T.Pause<=0;
    if(Rig)
    {
        Rig->RungWeight=0.; Rig->Dismount=0.;
        Rig->OnDeck=N.Afoot&&!T.Fly;
        Rig->Travelling=N.Walk>.07f;
        Rig->Tuck=N.Held&&InAir?1.-Inter(FMath::Abs(T.Speed.Z),48.,631.):0.;
        const Spine* Ground0=Rig->OnDeck?Deck(T.Ground):nullptr;
        Rig->DeckUp=Ground0?Face.UnrotateVector(Ground0->Up()):V::UpVector;
    }
    if(T.Fly)
    {
        Action="Rungs";Clip=T.Gait;
        if(Rungs.IsValidIndex(T.Landing))
        {
            const auto& Rail=Rungs[T.Landing];
            // In AN_Rungs a paired cycle covers 80 cm over 32 frames.
            // Derive its phase from the rendered height below the lip, not
            // the distance the player happened to run before mounting.
            double Height0=FMath::Clamp(T.Place.Z,Rail.A.Z,Rail.B.Z)-Rail.B.Z;
            if(Rig)
            {
                Rig->LipAbove=-Height0;
                Rig->Dismount=FMath::Max(0.,T.Rail-1.);
                Rig->Displacement=Face.UnrotateVector(T.Place-Rail.A);
                Rig->Displacement.Z=T.Place.Z-Rail.B.Z;
                Rig->RailDepth=Rail.Depth;
                Rig->RungWeight=Inter(T.Rail,-.162,0.);
            }
            Clip=float((Height0/80.-FMath::Floor(Height0/80.))*32./30.);
            if(T.Rail>1.)
            {
                Action="Spring";Cyclic=false;
                Clip=float((.112+.803*(T.Rail-1.))*32./30.);
            }
        }
    }
    else if(InAir&&!N.Held)
    {
        Action="Spring";Cyclic=false;
        float JumpPhase=FMath::Clamp(.5f-.5f*float(T.Speed.Z)/(T.Zoom>0?1048.f:632.f),.044f,.938f);
        Clip=JumpPhase*32.f/30;
    }
    else if(N.Held)
    {
        Action="Port";Clip=N.Walk>.07f?T.Gait:0.f;
    }
    else if(N.Walk>.12f)
    {
        Action=GoHeld(EKeys::LeftShift)?"Walk":"Sprint";Clip=T.Gait;
    }
    else if(Ch==5&&N.Exit==1)Action="Look";
    else if(Ch==2&&N.Mark[Late::Paid]){Action="MyCoin";Clip=FMath::Clamp(N.Slider[Late::PaidTime]-.515f,0.f,3.13f);Cyclic=false;}
    S.Perform("LittleSister",Action,Clip,1.f,Cyclic);
#if !UE_BUILD_SHIPPING
    if(T.Fly&&Rig&&FParse::Param(FCommandLine::Get(),TEXT("StoryRungs"))&&Rungs.IsValidIndex(T.Landing))
    {
        FString Data0;
        for(FName Key0:{FName("upperarm_L"),FName("forearm_L"),FName("hand_L"),FName("middle_01_L"),FName("middle_03_L"),FName("thigh_L"),FName("shin_L"),FName("foot_L"),
                         FName("upperarm_R"),FName("forearm_R"),FName("hand_R"),FName("middle_01_R"),FName("middle_03_R"),FName("thigh_R"),FName("shin_R"),FName("foot_R")})
        {
            auto P=Rig->GetSocketTransform(Key0,RTS_Component).GetLocation();
            Data0+=FString::Printf(TEXT(",%.3f,%.3f,%.3f"),P.X,P.Y,P.Z);
        }
        UE_LOG(LogTemp,Display,TEXT("StoryRung %d,%.5f,%.4f,%.3f%s"),T.Landing,T.Rail,Clip,T.Place.Z-Rungs[T.Landing].B.Z,*Data0);
    }
#endif
    if(Ch==5&&Rig&&N.Held>0&&N.Held<=3)
    {
        // Match the centre of the carried file to the actual wrist pair,
        // including the deck correction and the small compression on landing.
        auto* File=S.Parts.FindRef(Token(TEXT("BalanceFile"),N.Held-1)).Get();
        if(File && Rig->GetBoneIndex("hand_L")>=0&&Rig->GetBoneIndex("hand_R")>=0)
        {
            const V Pair=.5*(Rig->GetSocketTransform("hand_L",RTS_Component).GetLocation()
                            +Rig->GetSocketTransform("hand_R",RTS_Component).GetLocation());
            const V Place=At+Face.RotateVector(Scale*(Pair+V(6.1,0,-.08)));
            const double Taking=Inter(N.BeatTime,.146,.31);
            File->SetRelativeLocation(FMath::Lerp(File->GetRelativeLocation(),Place,Taking));
        }
    }
}
void Book::Compass(bool Build)
{
    if(Build)
    {
        Joinery B;
        B.Tube(V(-16,0,-3),V(24,0,3),5.,0.,Red,0,4);
        B.Finish(S,"MessageBeak");
        for(int j:{-1,1})
        {
            B.Triangle(V(14,0,3),V(-16,0,-3),V(-22,j*38,9),j==1?0xffac38:Paper,1.3f,4);
            B.Triangle(V(14,0,3),V(-22,j*38,9),V(-5,j*12,8),j==1?0xffdf79:Persimmon,1.3f,4);
            B.Triangle(V(-9,0,-.2),V(-21,j*13,3),V(-36,j*8,-6),Dove);
            B.Finish(S,j>0?"MessageRight":"MessageLeft");
        }
    }
    bool Show=!(N.Exit||OnBook()||N.Parallax>.29||T.Fly||(Ch==6&&Watchful()));
    const V Goal=Target();
    double Size=Ch==6?.68:.76;
    bool Urgent=N.Hint>0||N.Idle>7.7||T.Tries>1;
    Show=Show&&(Urgent||Ch==2||Ch==5||Ch==3||Ch==4||Ch==6);
    for(FName Part:{FName("MessageBeak"),FName("MessageLeft"),FName("MessageRight")})S.Hide(Part,!Show);
    if(!Show)return;
    double Cycle=Seconds()*2.5;
    double Dist=Gap(T.Place,Goal);
    V Dest=Goal+Zed(38.+8.*Wave(Cycle));
    if(Urgent&&Dist>320.)
    {
        double Arc=Frac(Seconds()*.58f);
        Dest=FMath::Lerp(T.Place+Zed(110),Dest,.072+.913*Ease(Arc))+Zed(88.*Wave(Arc*UE_PI));
    }
    Rot Face=Rot(10,(Goal-T.Place).Rotation().Yaw,0);
    double Flap=31.*Wave(Cycle*2.74);
    Size*=1.+FMath::Min(.45,Dist/1360.);
    S.Pose("MessageBeak",Dest,Face,Same(Size));
    S.Pose("MessageRight",Dest,Face+Rot(0,0,Flap),Same(Size));
    S.Pose("MessageLeft",Dest,Face-Rot(0,0,Flap),Same(Size));
}
void Book::ApplyGrade()
{
    // Warm window ochres, cyanotype, bruise violet, birthday apricot and
    // the blue hour are local to the streamed scene. Original office is intact.
    double Hour=Ch==2?.11:Ch==3?.018:Ch==4?.69:Ch==5?.397:.91;
    if(Ch==6&&N.Exit==3)Hour=LerpD(.91,.138,Inter(T.Place.X,5730,7370));
    if(!S.InkPass)return;
    auto* Wash=S.InkPass.Get();
    FLinearColor Warmth(1.042f,1.026f,.974f);
    FLinearColor Air(.913f,.991f,1.139f);
    if(Ch==3){Air=FLinearColor(.747f,1.08f,1.23f);Warmth=FLinearColor(.93f,1.036f,1.058f);}
    if(Ch==4){Air=FLinearColor(1.06f,.834f,1.19f);Warmth=FLinearColor(1.06f,.938f,1.041f);}
    if(Ch==5){Air=FLinearColor(1.06f,.926f,1.06f);Warmth=FLinearColor(1.091f,.947f,.896f);}
    if(Ch==6){Air=FLinearColor(.82f,.943f,1.28f);Warmth=FLinearColor(.93f,1.028f,1.101f);}
    Wash->SetVectorParameterValue("SkyDye",Air);
    Wash->SetVectorParameterValue("PaperDye",Warmth);
    Wash->SetVectorParameterValue("Fibre",FLinearColor(.094f,.107f,.86f));
    double Under=1e6;
    for(const auto& L:Decks)if(L.Active&&L.Inside(T.Place)&&L.Surface(T.Place)<=T.Place.Z+6.)
        Under=FMath::Min(Under,T.Place.Z-L.Surface(T.Place));
    if(Ch==2)
    {
        Wash->SetScalarParameterValue("PaintClock",F.Seconds);
        Wash->SetScalarParameterValue("Fantasy",S.Times.FindRef("Arrival")>.5f&&N.Mark[Late::Prologue]==0?1.f:float(Late::Wake(N)));
        Grade(S,T.Place,.075f,FMath::Max(0.,Under),V(.526,-.716,.991).GetSafeNormal(),.19f);
        return;
    }
    Grade(S,T.Place,Hour,FMath::Max(0.,Under),V(1,-.47,.29).GetSafeNormal(),Ch==6?.64f:Ch==2?.35f:Ch==3?.48f:.54f);
}
void Book::Inkwell(bool Build)
{
    if(!Build)return;
    // Thin suspended flecks catch the back light; the centre sightline is clear.
    Joinery B;
    FRandomStream Rand(17441+Ch);
    for(int i=0;i<76;i++)
    {
        double h=Rand.FRandRange(-970.f,Ch==2?5350.f:2160.f);
        V P(Rand.FRandRange(-1900,9700),Rand.FRandRange(-4700,4700),h);
        if(FMath::Abs(P.Y)<1280.)continue;
        double R=Rand.FRandRange(2.3,7.4);
        B.Triangle(P+U(R*2.),P+Side(R*3.),P+Zed(3.6*R),Ch==6?Glass:Paper,.91f,4);
    }
    B.Finish(S,"DustStorm");
}
}
