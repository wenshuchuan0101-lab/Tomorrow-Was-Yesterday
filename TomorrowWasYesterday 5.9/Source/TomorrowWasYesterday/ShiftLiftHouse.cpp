#include "ShiftTower.h"
#include "Engine/World.h"
#define Z(VALUE) FString(TEXT(VALUE))
namespace ShiftTower
{
V Barrier::At(float Seconds)const
{
    if(Type==EType::Trolley)return Foot+V(0,411*FMath::Sin(Seconds*.49f+Phase),0);
    return Foot;
}
TConstArrayView<Barrier> Bays(int Deck)
{
    // Clear aisle widths refer to the collision hull, not the larger sheets,
    // which have turned-up corners. All moving cases can pass a waiting body.
    static const Barrier Typeset[]={
        {{209,-691,0},{395,301,269},EType::Stock},
        {{-81,679,0},{576,231,299},EType::Roll},
        {{723,-374,0},{304,925,246},EType::Desk},
        {{869,799,0},{487,116,312},EType::Spindle},
        {{1293,662,0},{218,318,232},EType::Weight},
        {{1710,347,0},{232,1001,266},EType::Stock},
        {{1931,-804,0},{466,130,187},EType::Roll},
        {{2276,233,0},{157,477,212},EType::Spindle}
    };
    static const Barrier NightCall[]={
        {{3334,543,First},{543,550,232},EType::Desk},
        {{3810,0,First},{224,482,247},EType::Trolley,2.56f},
        {{4205,757,First},{454,188,234},EType::Stock},
        {{4600,-710,First},{196,311,226},EType::Weight},
        {{4704,231,First},{307,524,268},EType::Roll},
        {{5105,-570,First},{244,592,197},EType::Desk},
        {{5570,0,First},{276,465,235},EType::Trolley,.12f},
        {{5986,-391,First},{111,612,223},EType::Spindle}
    };
    static const Barrier Executive[]={
        {{7100,-607,Second},{620,412,232},EType::Clock},
        {{7410,390,Second},{218,902,294},EType::Screen},
        {{7900,0,Second},{216,457,229},EType::Trolley,.85f},
        {{8292,-435,Second},{285,811,215},EType::Stock},
        {{8660,593,Second},{320,480,226},EType::Desk},
        {{8844,-710,Second},{521,223,277},EType::Clock},
        {{9156,35,Second},{203,578,261},EType::Spindle},
        {{9856,0,Second},{382,543,198},EType::Weight}
    };
    if(Deck==0)return MakeArrayView(Typeset);
    if(Deck==1)return MakeArrayView(NightCall);
    return MakeArrayView(Executive);
}
float Rise(float U)
{
    U=FMath::Clamp(U,0.f,1.f);
    return U*U*U*(10.f+U*(-15.f+6.f*U));
}
V Cage(int I,float Progress)
{
    return {Pit[I],StopY[I],FMath::Lerp(Top[I],Top[I+1],Rise(Progress))};
}
float Duration(int I){return I?7.8f:6.9f;}
bool Hall::OnLift()const
{
    if(Deck()>1)return false;
    return FMath::Abs(T.Place.X-Pit[Deck()])<297.&&FMath::Abs(T.Place.Y-StopY[Deck()])<327.;
}
bool Hall::NearLever()const
{
    return !Collected()&&Flat(T.Place,TaskSpot[Deck()])<(Deck()==2?147.:137.);
}
bool Hall::FreeToAct()const
{
    return !Waiting()&&!Riding()&&!F.Cleared&&NearLever()&&(Eye()!=2||SafeAt(T.Place));
}
V Hall::Destination()const
{
    if(!Collected()||Deck()==2)return TaskSpot[Deck()];
    return Cage(Deck(),T.Rail);
}
double Hall::Level()const{return T.Fly&&Deck()<2?Cage(Deck(),T.Rail).Z:Top[Deck()];}
double Hall::AllowedTime()const
{
    return (5.17-.78*Deck())*(Assist()?1.49:1.);
}
int Hall::Eye()const
{
    if(Riding()||Waiting()||F.Cleared||T.Place.X<248.)return 0;
    return T.LookAhead<AllowedTime()?0:T.LookAhead<AllowedTime()+2.09?1:2;
}
int Hall::BellCount()const
{
    return Eye()==1?1+FMath::Clamp(int((T.LookAhead-AllowedTime())/.697),0,2):Eye()==2?4:0;
}
float Hall::Iris()const
{
    if(Eye()==0)return .012f;
    const float Beat=T.LookAhead-AllowedTime();
    return .09f+.27f*Blend(Beat,0.f,1.32f)+.64f*Blend(Beat,1.79f,2.22f);
}
namespace
{
// Segment against a finite prism. Shared by the optical sensor and boom so
// the user can learn a blind spot by putting an actual object in the way.
bool Prism(V A,V B,V Foot,V Size,double Margin,double& Ratio)
{
    double Lo=0,Hi=1;
    const V C=Foot+V(0,0,Size.Z*.5),Wide=Size*.5+V(Margin);
    for(int d=0;d<3;++d)
    {
        const double Length=B[d]-A[d],Pos=A[d]-C[d];
        if(FMath::Abs(Length)<.00001){if(FMath::Abs(Pos)>Wide[d])return false;continue;}
        double L=(-Wide[d]-Pos)/Length,R=(Wide[d]-Pos)/Length;
        if(R<L)Swap(L,R);
        Lo=FMath::Max(Lo,L);Hi=FMath::Min(Hi,R);
        if(Lo>Hi)return false;
    }
    Ratio=Lo;return true;
}
}
bool Hall::Occluded(V A,V B,int I,float Seconds)const
{
    int Index=0;
    for(const auto& Case:Bays(I))
    {
        // The mast is the base of this sensor. The rest of the physical
        // stack, including a moving trolley, can shelter her.
        ++Index;
        if((I<2&&Index==8)||(I==2&&Case.Type==EType::Weight))continue;
        double Time=1.;
        if(Prism(A,B,Case.At(Seconds),Case.Size,-2,Time))return true;
    }
    return false;
}
bool Hall::SafeAt(V P)const
{
    const int I=Deck();
    if(T.Fly||T.Latch>0||T.Pause>0||P.X<Home[I].X+144)return true;
    return Occluded(P+V(0,0,128),WatchPosition[I],I,F.Seconds);
}
V Hall::Frame(V From,V Want)const
{
    double Max=1;
    for(int i=0;i<3;i++)for(const auto& Box:Bays(i))
    {
        double Time=1;
        if(Prism(From,Want,Box.At(F.Seconds),Box.Size,16,Time))Max=FMath::Min(Max,Time);
    }
    V End=FMath::Lerp(From,Want,Max);
    if(Max<.68)
    {
        V Lift=Want+V(0,0,380.);
        double Stop=1;
        for(const auto& Case:Bays(Deck()))
        {
            double Time=1;
            if(Prism(From,Lift,Case.At(F.Seconds),Case.Size,20,Time))Stop=FMath::Min(Stop,Time);
        }
        V Backup=FMath::Lerp(From,Lift,Stop);
        if(Stop>Max+.19)End=Backup;
    }
    End.Z=FMath::Max(End.Z,Level()+118.);
    return End;
}
V Hall::Collide(V P,V Delta)const
{
    const int I=Deck();
    const auto& Rails=Bounds[I];
    V Proposed=P+Delta;
    const double Right=Rails.Y,Left=I?Rails.X-580.:Rails.X;
    const double Radius=HipRadius;
    // A boarding space exists only on the landing the car currently serves.
    if(T.Fly)
    {
        Proposed.X=FMath::Clamp(Proposed.X,Pit[I]-276.,Pit[I]+276.);
        Proposed.Y=FMath::Clamp(Proposed.Y,StopY[I]-288.,StopY[I]+288.);
        Proposed.Z=Level();
        return Proposed;
    }
    auto KeepIn=[&](V& U)
    {
        U.Y=FMath::Clamp(U.Y,LeftEdge+Radius,RightEdge-Radius);
        U.X=FMath::Max(U.X,Left+Radius);
        if(I&&U.X<Rails.X+Radius)
        {
            if(FMath::Abs(P.Y-StopY[I-1])>298)U.X=Rails.X+Radius;
            else U.Y=FMath::Clamp(U.Y,StopY[I-1]-298.,StopY[I-1]+298.);
        }
        if(I<2&&Collected()&&FMath::Abs(P.Y-StopY[I])<300.)
        {
            U.X=FMath::Min(U.X,Pit[I]+274.);
            if(U.X>Right-Radius)U.Y=FMath::Clamp(U.Y,StopY[I]-294.,StopY[I]+294.);
        }
        else U.X=FMath::Min(U.X,Right-Radius);
    };
    KeepIn(Proposed);
    for(int pass=0;pass<2;pass++)for(const auto& Box:Bays(I))
    {
        const V C=Box.At(F.Seconds);
        V Side=Box.Size*.5;
        V Nearest(FMath::Clamp(Proposed.X,C.X-Side.X,C.X+Side.X),FMath::Clamp(Proposed.Y,C.Y-Side.Y,C.Y+Side.Y),Proposed.Z);
        V Push=Proposed-Nearest;
        double Range=Push.Size();
        if(Range<Radius&&Range>.001)Proposed+=Push*(Radius/Range-1.);
        else if(Range<=.001)Proposed.X=C.X+FMath::Sign(P.X-C.X)*(Side.X+Radius);
    }
    KeepIn(Proposed);Proposed.Z=Level();return Proposed;
}


void Hall::Setup()
{
    T={};
    T.Active=true;T.Place=Home[0];T.Check=T.Place;T.Ground=0;
    T.Pivot=V(0,0,0);T.Yaw=0;
    T.Track=T.Place+V(-418,69,218);T.Aim=T.Place+V(150,0,131);
    T.Job.Init(0,3);T.Travel.Init(0,3);
    F.State={0,0,0};
    F.Tool=F.Press=0;
    G.ResetFocus();
    G.Sound("Tumbler",.43f);
}
void Hall::Act(int32 K)
{
    if(K==61)Release();
}
void Hall::Key(FKey K)
{
    if(Go(K)){Release();return;}
    if(K==EKeys::Q)
    {
        V Dir=Destination()-T.Place;
        G.Directed=.81;
        T.Pivot.Z=Dir.GetSafeNormal2D().Rotation().Yaw;
    }
    if(K==EKeys::R&&!Waiting()&&!Riding())Recover(false);
}
void Hall::Release()
{
    if(!FreeToAct())return;
    const int I=Deck();
    T.Latch=.001f;T.Speed=V::ZeroVector;T.LookAhead=T.Braking=0;
    F.Press=0;
    T.Picked|=1<<I;
    T.Job[I]=1;
    T.Pivot.Z=0;G.Directed=.74;
    G.Sound("Latch",.63f);
    if(I==0){G.Claim("Copy",G.Tuning()->Echo);G.R.Flags.AddUnique("LiftHelp");}
    if(I==1){G.Claim("Help",G.Tuning()->Echo);G.R.Flags.AddUnique("LiftNight");}
    if(I==2){G.Claim("Pay",G.Tuning()->Echo);G.R.Flags.AddUnique("LiftEnd");}
    Save();
}
void Hall::Recover(bool Alarm)
{
    if(Waiting()||Riding())return;
    if(Alarm)
    {
        ++T.Tries;
        G.Sound("Warn",.53f);
        G.Veil=G.Settings->Gentle?.24f:.49f;
        if(!G.R.Has("Census")){G.R.Flags.AddUnique("Census");G.R.Focus=FMath::Max(0,G.R.Focus-G.Tuning()->Alarm);G.Sanity=G.R.Focus;}
    }
    T.Pause=.46f;T.Place=T.Check;T.Speed=V::ZeroVector;
    T.LookAhead=T.Braking=0;F.Press=F.Tool=0;
    T.Track=T.Place+V(-381.,70.,224.);T.Aim=T.Place+V(112.,0.,136.);
    T.Yaw=T.Pivot.X=T.Pivot.Y=T.AutoPan=0;
    Save();
}
void Hall::Scan(float Dt,bool Stepping)
{
    if(T.Place.X<225||T.Pause>0||Riding()||Waiting()){T.LookAhead=0;return;}
    T.LookAhead+=Dt;
    const double Complete=AllowedTime()+2.09+2.73+.22*Deck();
    if(T.LookAhead>Complete)
    {
        T.LookAhead=0;
        if(!Stepping&&T.Place.X>T.Check.X+64.)T.Check=T.Place;
    }
    int Phase=Eye();
    const bool Hidden=SafeAt(T.Place);
    if(BellCount()!=F.Tool)
    {
        F.Tool=BellCount();
        if(F.Tool==4)G.Sound("Relay",.61f,ESoundBus::FX,.82f);
        else if(F.Tool>0)G.Sound("Click",.66f,ESoundBus::FX,.78f+.16f*F.Tool);
        else G.Sound("Paper",.54f);
    }
    if(Phase==2&&Stepping&&!Hidden)
    {
        T.Braking+=Dt;
        if(T.Braking>=(Assist()?1.18f:.58f))
        {
            if(!G.R.Has("Observed"))
            {
                G.R.Flags.AddUnique("Observed");G.Sound("Warn",.6f);T.Braking=0;T.LookAhead=0;T.Pause=.43f;Save();
            }
            else Recover(true);
            return;
        }
    }
    else T.Braking=FMath::Max(0.f,T.Braking-1.85f*Dt);
    F.Press=FMath::RoundToInt(T.Braking*1000);
    if(T.Place.X>T.Check.X+249.&&(!Phase||Hidden))
    {
        bool Rolling=false;
        for(const auto& B:Bays(Deck()))if(B.Type==EType::Trolley&&FMath::Abs(B.Foot.X-T.Place.X)<B.Size.X*.5+HipRadius+19)Rolling=true;
        if(!Rolling){T.Check=T.Place;Save();}
    }
}
void Hall::TakeLift()
{
    if(Deck()==2||!Collected()||T.Fly)return;
    T.Fly=true;T.LookAhead=0;T.Braking=0;T.Rail=0;F.Tool=0;
    T.Speed=V::ZeroVector;T.Buffer=0;T.AutoPan=0;
    G.Sound("Press",.72f,ESoundBus::FX,.65f);Save();
}
void Hall::Travel(float Dt)
{
    const int I=Deck();
    const float Old=T.Rail;
    T.Rail=FMath::Min(1.f,T.Rail+Dt/Duration(I));
    T.Place.Z=Level();
    if(Old<.17f&&T.Rail>=.17f)G.Sound("Tumbler",.61f,ESoundBus::FX,.78f);
    if(Old<.55f&&T.Rail>=.55f)
    {
        G.Sound("Wing",.47f);
        G.SetLighting(5+I);
        if(I==0)G.Claim("Stone",G.Tuning()->Echo);
    }
    if(T.Rail>=1)
    {
        T.Fly=false;T.Stage++;T.Ground=T.Stage;T.Rail=0;
        T.Travel[I]=1;T.Braking=0;T.Buffer=0;
        G.Sound("Chime",.5f,ESoundBus::FX,.91f+.21f*I);
        T.Check=Home[T.Stage];T.LookAhead=-.54f;
        T.AutoPan=0;T.Pivot.Z=0;G.Directed=.97f;
        Save();
    }
}
void Hall::Motion(float Dt)
{
    auto Held=[&](FKey A,FKey B){return G.Held.Contains(A)||G.Held.Contains(B);};
    double Forward=int(Held(EKeys::W,EKeys::Up))-int(Held(EKeys::S,EKeys::Down));
    double Right=int(Held(EKeys::D,EKeys::Right))-int(Held(EKeys::A,EKeys::Left));
    V Push=Rot(0,T.Pivot.X,0).RotateVector(V(Forward,Right,0).GetSafeNormal2D());
    double Velocity=147.-7.*T.Carry;
    if(Riding())Velocity=119.;
    auto Desired=Push*Velocity;
    if(Push.IsNearlyZero())T.Speed=V::ZeroVector;
    else T.Speed=FMath::VInterpTo(T.Speed,Desired,Dt,21.);
    V P=T.Place;
    const int Steps=FMath::Max(1,FMath::CeilToInt(Dt*90.));
    for(int I=0;I<Steps;I++)T.Place=Collide(T.Place,T.Speed*(Dt/Steps));
    double Dist=Flat(P,T.Place);
    bool Walk=Dist>.025&&!Push.IsNearlyZero();
    if(Walk)
    {
        const float Old=T.Gait;
        T.Gait+=Dist/Stride;
        if(int(T.Gait*30/16.)!=int(Old*30/16.))
            G.Sound("Click",.083f,ESoundBus::FX,.47f+.09f*(int(Old*30/16.)%2));
        T.Yaw=FMath::FixedTurn(float(T.Yaw),float((T.Place-P).Rotation().Yaw),Dt*529.f);
    }
    T.Zoom=FMath::FInterpTo(T.Zoom,Walk?1.f:0.f,Dt,21.f);
    if(!Walk)T.Speed=V::ZeroVector;
    if(!Riding())Scan(Dt,Walk);
    if(Deck()<2&&Collected()&&!Riding()&&OnLift()&&T.Place.X>Pit[Deck()]-80.)
    {
        T.Buffer+=Dt;
        if(T.Buffer>.32f)TakeLift();
    }
    else T.Buffer=0;
}
void Hall::Time(float Dt)
{
    if(F.Cleared||T.Job.Num()<3||T.Travel.Num()<3)return;
    if(T.Latch>0)
    {
        const int I=Deck();
        const float Before=T.Latch;T.Latch+=Dt;
        const float Time=T.Latch;
        auto At=[&](float K){return Before<K&&Time>=K;};
        V Face=(TaskSpot[I]+V(I==2?121:0,I==0?212:I==1?-212:0,0)-T.Place);
        T.Yaw=FMath::FixedTurn(float(T.Yaw),float(Face.Rotation().Yaw),Dt*382.f);
        T.Zoom=0;
        if(At(.73f)){G.Sound("Paper",.51f);T.Carry=I+1;}
        if(At(1.14f)){G.Sound("Stamp",.76f);T.Job[I]=2;}
        if(At(1.85f)&&I<2){G.Sound("Tumbler",.46f,ESoundBus::FX,.75f);T.Check=T.Place;}
        if(I==2)
        {
            if(At(2.64f))G.Sound("Press",.7f);
            if(At(4.64f))G.Sound("Gulp",.55f);
            if(Time>=6.12f)
            {
                G.StudyDone();return;
            }
        }
        else if(Time>2.79f){T.Latch=0;T.AutoPan=0;Save();}
    }
    else if(T.Pause>0){T.Pause=FMath::Max(0.f,T.Pause-Dt);T.Speed=V::ZeroVector;}
    else
    {
        if(Riding())Travel(Dt);
        Motion(Dt);
    }
    T.Fade+=Dt;
    if(T.Fade>4.f){T.Fade=0;Save();}
    Lens(Dt);
}


void Hall::Lens(float Dt)
{
    const bool Drag=G.MouseHeld&&G.DragAmount>4.f;
    if(Drag){G.Directed=0;T.AutoPan=4.2f;}
    else if(G.Directed>0)
    {
        G.Directed-=Dt;T.AutoPan=2.1f;
        T.Pivot.X=FMath::FixedTurn(float(T.Pivot.X),float(T.Pivot.Z),262*Dt);
        T.Pivot.Y=FMath::FInterpTo(T.Pivot.Y,0.,Dt,6.f);
    }
    else if(!T.Fly&&!T.Latch)
    {
        T.AutoPan=FMath::Max(0.f,T.AutoPan-Dt);
        if(!T.AutoPan&&T.Speed.IsNearlyZero())
        {
            T.Pivot.X=FMath::FixedTurn(float(T.Pivot.X),0,Dt*32.f);
            T.Pivot.Y=FMath::FInterpTo(T.Pivot.Y,0.,Dt,2.f);
        }
    }
    double Ratio=G.Settings->Gentle?.41:1.;
    double Yaw=T.Pivot.X;
    double Back=392.,Height=208.;
    if(T.Fly&&!Drag&&T.AutoPan<=0)
    {
        const double Motion=InOut(T.Rail,.028f,.34f,.67f,.98f);
        Yaw+=(Deck()==0?27.:-28.)*Motion*Ratio;
        Height+=Motion*94.*Ratio;
        Back+=Motion*91.*Ratio;
    }
    if(T.Latch>0)
    {
        float Tilt=InOut(T.Latch,0,.83f,1.85f,2.78f);
        Yaw+=(Deck()==0?19.:-17.)*Tilt*Ratio;
        Height-=19.*Tilt;Back-=46.*Tilt;
    }
    V Pivot=T.Place+V(0,0,135);
    Rot Orient(0,Yaw,0);
    V Behind=Rot(0,Yaw,0).RotateVector(V(-Back,54,Height));
    V Look=Pivot+Orient.RotateVector(V(134,0,26.+T.Pivot.Y));
    V Goal=Frame(Pivot,T.Place+Behind);
    if(T.Latch>0&&Deck()==2)
    {
        const float Through=Blend(T.Latch,1.1f,5.62f);
        Goal=FMath::Lerp(Goal,WatchPosition[2]+V(-226,0,-60),double(Through));
        Look=FMath::Lerp(Look,WatchPosition[2],double(Blend(T.Latch,.66f,3.15f)));
    }
    double Rate=Drag?19.:T.Fly?8.:10.3;
    T.Track=FMath::VInterpTo(T.Track,Goal,Dt,Rate);
    T.Aim=FMath::VInterpTo(T.Aim,Look,Dt,Rate);
    // Enforce the boom after interpolation as well as on the desired orbit.
    if(T.Latch<=1.f||Deck()!=2)
    {
        V Safe=Frame(Pivot,T.Track);
        if(V::Dist(Safe,T.Track)>10.)T.Track=Safe;
    }
}
void Hall::Stage(bool Build)
{
    if(Build)BuildSet();
    if(T.Job.Num()!=3)return;
    Operate();DrawStaff();Direct();Sunlight();SkyTraffic();
    float Field=FMath::Clamp(70.f+(G.Settings->Field-90.f)*.46f,59.f,85.f);
    if(Deck()==2&&T.Latch>0)Field-=Blend(T.Latch,2.32f,5.92f)*16.f;
    InnerCamera(T.Track,T.Aim,Field);
}
void Hall::Draw(FShiftDraw& D)
{
    if(T.Latch>0||T.Fly||F.Cleared)return;
    if(Eye()>0)
    {
        const uint32 Colour=Eye()==2?0xff9e78:0xffde93;
        D.Haze(800,75,61,46,.5f);
        D.Eye(800,75,22,Eye()==2?1.f:.41f,Colour,Eye()==2);
        if(T.Braking>0)D.Arc(800,75,30,-90,-90+360.*T.Braking/(Assist()?1.18:.58),Colour,2.34f);
    }
    if(FreeToAct())
    {
        auto XY=D.Project(S.Studio+Destination()+V(0,0,162));
        if(XY.X<69.||XY.Y<136.||XY.Y>774.||XY.X>1530.)XY={800,653};
        D.Touch(61,TEXT("E"),XY.X-56,XY.Y-48,112,71);
    }
    if(G.AskedForHelp())
    {
        const TCHAR* Message=Eye()==2?TEXT("停在它看不见的地方"):Collected()?TEXT("走进亮起来的工牌，站到中央"):
            Deck()==0?TEXT("去接下同事抱着的那摞纸"):Deck()==1?TEXT("去帮接不完电话的人"):TEXT("去取自己的工牌");
        D.Line(Message,800,788,23,1,860);
    }
    else if(F.Seconds>1.28f&&F.Seconds<6.37f&&T.Gait<.37f)D.Line(TEXT("W  A  S  D"),800,789,20,.87f,355);
}
}
TUniquePtr<ShiftStudy::Instrument> ShiftStudy::MakeLiftHouse(AShiftDirector& G)
{
    return MakeUnique<ShiftTower::Hall>(G);
}
#undef Z
