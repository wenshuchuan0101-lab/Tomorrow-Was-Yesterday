#include "ShiftLateCoin.h"

namespace Notebook
{
Spine& Book::Shelf(int Id,V TopPt,V Size,uint32 Hue,int Form,Rot Turn,bool Show)
{
    auto& X=Decks.AddDefaulted_GetRef();
    X.Id=Id;X.At=TopPt;X.Span=Size;X.Colour=Hue;X.Style=Form;X.Face=Turn;X.Active=Show;
    return X;
}
const Spine* Book::Deck(int Id)const
{
    for(const auto& L:Decks)if(L.Id==Id&&L.Active)return &L;
    return nullptr;
}
void Book::BuildPlan()
{
    Decks.Reset();Rungs.Reset();
    switch(Ch)
    {
        case 2:TrailPlan();break;
        case 3:DrawingPlan();break;
        case 4:WordsPlan();break;
        case 5:PalacePlan();break;
        case 6:EscapePlan();break;
        default:break;
    }
}
void Book::Plant(int Id)
{
    const bool Landed=!N.Afoot;
    int Last=T.Ground;
    N.Afoot=true;T.Ground=Id;T.Speed.Z=0;T.Jumped=false;
    N.Coyote=.124f;
    if(const auto* H=Deck(Id))
    {
        T.Place.Z=H->Surface(T.Place);
        N.Standby=H->Local(T.Place);T.LastFloor=T.Place.Z;
    }
    if(Landed)
    {
        if(T.Fade>.23f||Last!=Id)G.Sound("Paper",.285f,ESoundBus::FX,.84f);
        N.Dive=.22f;
        N.Bounce=0;
        T.Zoom=0;
    }
}
bool Book::LatchOn()
{
    if(T.Fly||N.Exit||T.Pause>0)return false;
    for(int i=0;i<Rungs.Num();++i)
    {
        const auto& L=Rungs[i];
        if(!Close(L.A,L.Radius,118)||T.Place.Z>L.B.Z-59)continue;
        T.Landing=i;T.Fly=true;T.Jumped=false;N.Afoot=false;
        T.Rail=-.246f;T.Respite=T.Place;T.Speed=V::ZeroVector;T.Ground=-1;
        N.Coyote=T.Buffer=0;
        T.Yaw=(L.B-L.A).Rotation().Yaw;
        G.Sound("Latch",.44);return true;
    }
    return false;
}
void Book::HandleRung(float Dt)
{
    if(!Rungs.IsValidIndex(T.Landing)){T.Fly=false;Recall();return;}
    const auto& L=Rungs[T.Landing];
    double Span=FMath::Max(80.,L.B.Z-L.A.Z);
    double Rise=(GoHeld(EKeys::W)||GoHeld(EKeys::Up)||GoHeld(EKeys::SpaceBar)?1.:0.)-(GoHeld(EKeys::S)||GoHeld(EKeys::Down)?1.:0.);
    bool LiftOff=T.Rail<0;
    if(LiftOff)T.Rail=FMath::Min(T.Rail+Dt,0.f);
    else if(T.Rail<1.)
        T.Rail=FMath::Clamp(float(T.Rail+Rise*Dt*155./Span),0.f,1.f);
    else T.Rail+=Dt*2.39f;
    auto Old=T.Place;
    if(T.Rail<0)T.Place=FMath::Lerp(T.Respite,L.A,Inter(T.Rail,-.246,0));
    else if(T.Rail<1)
    {
        T.Place=L.A+Zed(T.Rail*Span);
        T.Place.Z+=2.3*Wave(T.Rail*Span*.127);
        if(Rise<0&&T.Rail<.001)
        {
            T.Fly=false;T.Place=T.Respite;T.Landing=-1;T.Speed=V::ZeroVector;
            return;
        }
    }
    else
    {
        double U0=Ease(T.Rail-1);
        T.Place=FMath::Lerp(L.A+Zed(Span),L.B,U0)+Zed(18*FMath::Sin(U0*UE_PI));
        if(T.Rail>=2.)
        {
            T.Fly=false;T.Place=L.B;T.Landing=-1;T.Speed=V::ZeroVector;
            Plant(L.Id);
            MarkPoint(T.Place,L.Id);SetOffset();Save();
            G.Sound("Wing",.5f);
            return;
        }
    }
    T.Speed=(T.Place-Old)/FMath::Max(Dt,.001f);
    T.Gait+=FMath::Abs(T.Place.Z-Old.Z)/75.;
    N.Idle=T.Speed.Size()<5.?N.Idle+Dt:0;
}
void Book::Leap()
{
    if(T.Fly||LatchOn())return;
    T.Buffer=.178f;
}
void Book::Move(float Dt)
{
    if(T.Fly){HandleRung(Dt);return;}
    if(N.Afoot)
    {
        // Store feet in the supporting surface's coordinates. Motion of a page,
        // basket or tilting floor is applied once even at non-integral frame rates.
        if(const auto* H=Deck(T.Ground))
        {
            if(H->Cloth&&N.Stuck)T.Place=H->World(N.Standby);
            T.Place.Z=H->Surface(T.Place);
        }
        else N.Afoot=false;
    }
    double Run=0;
    auto From=T.Place;
    // Continuous movement of the clock is frame-rate independent and bounded at hitches.
    int Iter=FMath::Clamp(FMath::CeilToInt(Dt*120),1,18);
    for(int i=0;i<Iter&&T.Pause<=0;++i)MoveBody(Dt/Iter);
    Run=Gap(From,T.Place);
    if(T.Pause>0)return;
    if(N.Afoot)SetOffset();
    if(N.Afoot&&Run>.03)
    {
        int Step=FMath::FloorToInt(T.Gait*2.);
        T.Gait+=Run/(N.Held||GoHeld(EKeys::LeftShift)?80.:159.375);
        if(Step!=FMath::FloorToInt(T.Gait*2.))
            G.Sound("Paper",Ch==6?.08f:.107f,ESoundBus::FX,Step%2?.91f:1.13f);
    }
    N.Walk=FMath::FInterpConstantTo(N.Walk,N.Afoot&&Run>0.2?1.f:0.f,Dt,8.f);
    N.Dive=FMath::Max(0.f,N.Dive-Dt);
    N.Idle=Run>.1?0:N.Idle+Dt;
    double Fall=Ch==5?-771.:T.Check.Z-492.;
    if(Ch==6)Fall=FMath::Min(-254.,Fall);
    if(Ch==2)
    {
        // Catch a missed landing at the visible support, before sinking
        // through the keybed, parquet or stack underneath the mouse.
        if(!N.Mark[Late::Prologue])Fall=-2.;
        else if(T.CheckDeck>0)
        {
            const V P=T.Place;
            Fall=FMath::Max(Fall,1010.);
            if(P.Y>788.&&P.Y<3708.&&P.X>597.&&P.X<1630.)
            {
                double stop=P.X<794.?1108.:P.X>=1250.?1143.:1084.;
                Fall=FMath::Max(Fall,stop);
            }
            if(N.Mark[Late::Portal]==Late::Across&&P.Y>2865.&&P.Y<3680.&&P.X>1927.&&P.X<3211.)
                Fall=FMath::Max(Fall,P.X>2476.?1463.:1323.);
        }
    }
    if(T.Place.Z<Fall||T.Place.ContainsNaN()||N.Bounce>2.46f)Recall();
}
void Book::SetOffset()
{
    if(auto H=Deck(T.Ground))
    {
        N.Standby=H->Local(T.Place);
        N.Stuck=H->Cloth;
    }
    else N.Stuck=false;
}
void Book::MoveBody(float Dt)
{
    const double Forward=double(GoHeld(EKeys::W)||GoHeld(EKeys::Up))-double(GoHeld(EKeys::S)||GoHeld(EKeys::Down));
    const double Strafe=double(GoHeld(EKeys::D)||GoHeld(EKeys::Right))-double(GoHeld(EKeys::A)||GoHeld(EKeys::Left));
    V Heading=Rot(0,T.Pivot.X,0).RotateVector(V(Forward,Strafe,0).GetSafeNormal());
    bool Walking=!Heading.IsNearlyZero();
    const double Rate=(Ch==6?339.:Ch==3?280.:Ch==5?316.:327.)*(N.Held?.874:1.)*(GoHeld(EKeys::LeftShift)?.56:1.);
    V Desired=Heading*Rate;
    if(Ch==2&&N.Afoot&&T.Buffer<=0)
    {
        // Resist walking off a mechanism while it changes shape. A jump
        // still lets the player leave a moving deck at any moment.
        auto Keep=[&](double& V0,double x,double lo,double hi)
        {if((V0>0&&x>=hi)||(V0<0&&x<=lo))V0=0.;};
        if(T.Ground==24&&N.Slider[Late::Hoist]<.992f)Keep(Desired.X,T.Place.X,4245,4497);
        if(T.Ground==22&&N.Slider[Late::Gate]<.975f)Keep(Desired.X,T.Place.X,3275,3680);
        if(T.Ground==6&&N.Slider[Late::PasteTime]<.98f)Keep(Desired.Y,T.Place.Y,1980,2291);
        if(T.Ground==26&&N.Slider[Late::Sail]<.995f)
        {
            auto A=Deck(26);
            V Local=A->Face.UnrotateVector(Desired);
            Keep(Local.X,N.Standby.X,-126,115);Keep(Local.Y,N.Standby.Y,-57,57);
            Desired=A->Face.RotateVector(Local);
        }
    }
    if(Walking)T.Yaw=FMath::FixedTurn(T.Yaw,float(Heading.Rotation().Yaw),Dt*523.f);
    N.Coyote=N.Afoot?.125f:FMath::Max(0.f,N.Coyote-Dt);
    T.Buffer=FMath::Max(0.f,T.Buffer-Dt);
    if(T.Buffer>0&&(N.Afoot||N.Coyote>0))
    {
        const bool Spring=Ch==2&&(T.Ground==12||(!N.Afoot&&N.Mark[Late::Signal]==12));
        T.Speed.Z=Assist()?660.:632.;
        if(Spring)
        {
            // The tip bends down under load. Pay out the corresponding
            // extra energy so the arc clears the lip at every launch point.
            const double Gravity=1410.,clearance=123.;
            T.Speed.Z=FMath::Sqrt(2.*Gravity*(FMath::Max(0.,Late::Mug.Z-T.Place.Z)+clearance));
            double flight=(T.Speed.Z+FMath::Sqrt(2.*Gravity*clearance))/Gravity;
            T.Speed.Y=(1817.-T.Place.Y)/flight;
        }
        N.Afoot=false;T.Jumped=true;N.Bounce=0;N.Dive=0;N.Coyote=0;T.Buffer=0;
        T.Zoom=Spring?1.f:0;
        G.Sound(Spring?"Tumbler":"Feather",Spring?.65f:.35f,ESoundBus::FX,Spring?.99f:1.15f);
    }
    if(Ch==2&&T.Zoom>0&&!N.Afoot&&N.Mark[Late::Portal]==Late::Across&&
        T.Place.Y>1750.&&!GoHeld(EKeys::D)&&!GoHeld(EKeys::Right))
    {
        // Apply steering before the same swept tests as an ordinary jump.
        // Turning back releases the impulse; never write position after a hit.
        const double gravity=1410.;
        const double rise=Late::Mug.Z-T.Place.Z;
        const double remaining=(T.Speed.Z+FMath::Sqrt(FMath::Max(0.,T.Speed.Z*T.Speed.Z-2.*gravity*rise)))/gravity;
        double guide=FMath::Clamp((1817.-T.Place.Y)/FMath::Max(.122,remaining),-561.,0.);
        Desired.Y=FMath::Lerp(FMath::Min(Desired.Y,0.),guide,Inter(T.Place.Y,1762.,1850.));
        if(FMath::Abs(Forward)<.01)
            Desired.X=FMath::Clamp((2860.-T.Place.X)*4.,-146.,146.);
    }
    double Gain=N.Afoot?(Walking?2130.:3310.):(Walking?1468.:885.);
    if(Ch==6&&N.Afoot&&!Walking)Gain=5700;
    auto CurrentDir=V(T.Speed.X,T.Speed.Y,0.);
    CurrentDir+=(Desired-CurrentDir).GetClampedToMaxSize(Gain*Dt);
    if(CurrentDir.SizeSquared()<1)CurrentDir=V::ZeroVector;
    T.Speed.X=CurrentDir.X;T.Speed.Y=CurrentDir.Y;
    if(!N.Afoot)
    {
        // Tap and hold both clear the normal rise; holding carries a little farther.
        T.Speed.Z=FMath::Max(-1235.,T.Speed.Z-Dt*(T.Zoom>0?1410.:T.Speed.Z<0?1498.:GoHeld(EKeys::SpaceBar)?1420.:1518.));
        N.Bounce+=Dt;
    }
    auto Old=T.Place;
    // Horizontal capsule against oriented deck edges, followed by a swept foot
    // and head. ShapePlatforms reads these exact shapes instead of a second plan.
    for(int k=0;k<2;k++)
    {
        int Axis=(FMath::Abs(T.Speed.X)>FMath::Abs(T.Speed.Y)?k:1-k);
        if(FMath::Abs(T.Speed[Axis])<.01)continue;
        V Probe=T.Place;Probe[Axis]+=T.Speed[Axis]*Dt;
        bool Hit=false;
        if(Ch==2 && Probe.Z<820.&&FVector::DistSquared2D(Probe,V(551.,0.,0.))<FMath::Square(209.+FootR))
        {
            T.Speed[Axis]=0.;
            continue;
        }
        for(const auto& L:Decks)
        {
            // Leave room for the toes at the lips of the two transverse
            // raised keycaps. The same clearance applies when sliding past.
            const bool AtRiser=Ch==2&&N.Afoot&&
                ((T.Ground==9&&L.Id==8)||(T.Ground==3&&L.Id==34));
            const double MarginR=FootR*(AtRiser?1.62:.8);
            if(!L.Active||L.Id==T.Ground||!L.Inside(Probe,MarginR))continue;
            const double Height=L.Surface(Probe);
            if(Height<=Probe.Z+17.6||Height-L.Span.Z>Probe.Z+BodyHeight-12)continue;
            if(L.Inside(T.Place,MarginR)&&!L.Inside(Probe,2.))continue;
            if(T.Speed.Z<=0&&N.Afoot&&Height-Probe.Z<17.8)continue;
            if(Probe.Z<Height-L.Span.Z+5&&T.Speed.Z<=0&&!L.BlockHead)continue;
            Hit=true;break;
        }
        if(Hit)T.Speed[Axis]=0.;else T.Place=Probe;
    }
    T.Place.Z+=T.Speed.Z*Dt;
    if(T.Speed.Z>0)
    {
        for(const auto& L:Decks)
        {
            if(!L.Active||!L.BlockHead||!L.Inside(T.Place,11.))continue;
            double Under=L.Surface(T.Place)-L.Span.Z;
            if(Old.Z+BodyHeight<=Under+.1&&T.Place.Z+BodyHeight>=Under)
            {
                T.Place.Z=Under-BodyHeight;T.Speed.Z=0.;break;
            }
        }
    }
    double Best=-1.e8;
    int Which=-1;
    if(T.Speed.Z<=0)
    {
        for(const auto& L:Decks)
        {
            if(!L.Active||!L.Inside(T.Place,9.8))continue;
            double H=L.Surface(T.Place);
            if(Old.Z+(N.Afoot?17.8:2.8)>=H&&T.Place.Z-(N.Afoot?20.:.15)<=H&&H>Best){Best=H;Which=L.Id;}
        }
    }
    if(Which>=0)Plant(Which);
    else {N.Afoot=false;T.Ground=-1;}
}
}
