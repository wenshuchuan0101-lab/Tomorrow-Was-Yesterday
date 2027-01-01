#include "ShiftLateCoin.h"
namespace Notebook::Late
{
static void Ping(Book& B,float Delay=.8f,float Rate=1.f)
{
    if(B.N.Slider[BarkDelay]<=.01f)B.G.Sound("Pup",.57f,ESoundBus::FX,Rate);
    B.N.Slider[BarkDelay]=Delay;
}
static void Claim(Book& B,int Stage,int Ground,V P)
{
    int i=Route(Ground);
    if(i<=Route(B.T.CheckDeck)&&B.T.Stage>=Stage)return;
    if(i>=Route(B.T.CheckDeck))B.MarkPoint(P,Ground);
    if(Stage>B.T.Stage)B.AdvanceStep(Stage);
    else B.Save();
}
static void NewGround(Book& B)
{
    auto& T=B.T; auto& N=B.N;auto& M=N.Mark;auto& L=N.Slider;
    const int I=T.Ground;
    if(I==M[BeforeFall])return;
    M[BeforeFall]=I;M[Signal]=I;
    const auto* H=B.Deck(I);if(!H)return;
    if(H->Style==1&&I!=31)
    {
        M[KeyTone]=I;L[Touch]=1;
        B.G.Sound("Click",.49f,ESoundBus::FX,1.f+(I%5)*.055f);
        // No input remapping. Arrow keys return a short directional push
        // in the same plane and then the girl has full traction again.
        if(I==33||I==4||I==3||I==34)
        {
            auto Nudge=I==4?Side(1):I==33?-Side(1):I==34?U(1):-U(1);
            if(T.Speed.Dot(Nudge)>=-1.)T.Speed+=132.*Nudge;
        }
    }
    if(I==5&&M[Copy]==0&&M[Dog]>=1&&L[DogTime]>=.67f)
    {
        M[Copy]=1;L[CopyTime]=0.f;
        B.G.Sound("Perforate",.61f);
        Claim(B,2,5,CKey); B.Save();
    }
    if(I==6&&M[Copy]&&!M[Paste])
    {
        M[Paste]=1;L[PasteTime]=0.f;
        B.G.Sound("Paper",.75f,ESoundBus::FX,1.23f);
        Claim(B,3,6,VKey);B.Save();
    }
    // The last set of pawprints is a return point even before Delete is
    // pressed. Falling in the slot must never send the player over the
    // same copy bridge a second time.
    if(I==9&&M[Paste])Claim(B,3,9,H->At);
    if(I==8&&M[Paste]&&!M[Erase])
    {
        M[Erase]=1;L[EraseTime]=0;M[Dog]=2;L[DogTime]=0.f;
        B.G.Sound("Snap",.72f); B.Save();
    }
    if(I==13)Claim(B,5,13,MouseAt);
    if(I==15)Claim(B,5,15,H->At);
    if(I==17)Claim(B,6,17,H->At);
    if(I==19)Claim(B,6,19,H->At);
    if(I==20)Claim(B,6,20,H->At);
    if(I==21)Claim(B,6,21,H->At);
    if(I==22&&!M[Clasp])
    {
        M[Clasp]=1;L[Gate]=L[Playhead]=0;L[DogBeat]=1.85f;
        B.G.Sound("Latch",.7f); Claim(B,7,22,H->At);B.Save();
    }
    if(I==25)Claim(B,8,25,H->At);
    if(I==27)Claim(B,9,27,V(4800,4195,3560));
}
static void StartMonitor(Book& B)
{
    auto& N=B.N;auto& T=B.T;
    N.Mark[Portal]=Diving;N.Slider[PortalTime]=0;N.Mark[OpenPage]=0;
    T.Respite=T.Place;T.Speed=V::ZeroVector;T.Fly=false;T.Ground=-1;
    N.Afoot=false;N.Bounce=0;T.Buffer=0;
    B.G.MouseHeld=B.G.MenuPress=false;B.G.DragAmount=0;
    B.G.Sound("Feather",.72f); B.Save();
}
void LeaveScreen(Book& B)
{
    auto& N=B.N;
    if(N.Mark[Portal]!=Reading)return;
    if(N.Mark[OpenPage]){N.Mark[OpenPage]=0;B.G.Sound("Paper",.57f);B.Save();return;}
    N.Mark[Portal]=ComingOut;N.Slider[PortalTime]=0;
    B.T.Pivot=V::ZeroVector;
    B.G.MouseHeld=B.G.MenuPress=false;B.G.DragAmount=0;
    B.G.Held.Reset();
    B.G.Sound("Wing",.68f); B.Save();
}
void MonitorKey(Book& B,FKey K)
{
    if(K==EKeys::R){if(!B.N.Mark[Paid])B.Recall();return;}
    if(B.N.Mark[Portal]==Reading)
    {
        if(K==EKeys::E||K==EKeys::Enter||K==EKeys::BackSpace)LeaveScreen(B);
        return;
    }
}
void Step(Book& B,float Dt)
{
    auto& N=B.N;auto& T=B.T;auto& L=N.Slider;auto& M=N.Mark;
    auto Sound=[&](FName C,float Gain=.52f,float Pitch=1.f){B.G.Sound(C,Gain,ESoundBus::FX,Pitch);};
    auto Advance=[&](int Slot,float Length){L[Slot]=FMath::Min(1.f,L[Slot]+Dt/Length);};
    auto Stop=[&]{T.Speed=V::ZeroVector;N.Walk=0;N.Bounce=0;T.Buffer=0;};
    auto Arrive=[&](int i,V P,int step)
    {
        Stop();T.Place=P;N.Afoot=true;T.Fly=false;
        B.BuildPlan();B.Plant(i);B.SetOffset();Claim(B,step,i,P);
        N.Idle=0; N.Dive=.215f; T.Zoom=0; N.Coyote=.12f;
    };
    L[BarkDelay]=FMath::Max(0.f,L[BarkDelay]-Dt);
    L[Touch]=FMath::Max(0.f,L[Touch]-Dt*3.3f);
    N.Relax=FMath::Max(0.f,N.Relax-Dt);
    if(T.Ground==0&&!T.Fly&&B.Close({308,0,0},98)&&B.GoHeld(EKeys::W))B.LatchOn();
    if(T.Ground==21&&!T.Fly&&B.Close({3166,520,2600},106)&&B.GoHeld(EKeys::W))B.LatchOn();
    // Buddy takes the next step with her own timing. Store motion beats
    // alongside the actual mechanisms so pausing or resuming is deterministic.
    if(M[Air]==2)
    {
        if(L[DogBeat]>0.f || T.Ground==20 || T.Ground==21 || T.Fly)
            L[DogBeat]=FMath::Min(1.85f,L[DogBeat]+Dt);
        if(M[Clasp]&&L[Gate]>.69f&&(T.Place.X>3595.||L[Playhead]>0.f))Advance(Playhead,1.25f);
    }
    if(T.Fly)return;
    if(M[Prologue]==0&&T.Ground==1)
    {
        M[Prologue]=1;L[PageTime]=0;T.Yaw=14;T.Pivot=V::ZeroVector;
        B.G.MouseHeld=false;B.MarkPoint(T.Place,1);Sound("Paper",.41f,.79f);B.Save();
    }
    if(M[Prologue])
    {
        float Before=L[PageTime];L[PageTime]=FMath::Min(9.f,Before+Dt);
        if(M[Prologue]==1)
        {
            Stop();
            if(Before<.68f&&L[PageTime]>=.68f){Sound("Stamp",.49f,.68f);Sound("Paper",.68f);}
            if(Before<1.19f&&L[PageTime]>=1.19f)Ping(B,1.95f,.98f);
            if(L[PageTime]>2.47f)
            {
                M[Prologue]=2;T.Yaw=47;B.AdvanceStep(1); Sound("Coin",.56f,1.08f); B.Save();
            }
            return;
        }
    }
    if(!M[Prologue])return;
    // Location starts each cue, elapsed time finishes it, even if the
    // player changes direction or stops for a better look after takeoff.
    auto Cue=[&](int Slot, float Begin, float End, bool Arrived)
    {
        if(L[Slot]<Begin||L[Slot]>=End||(!Arrived&&L[Slot]<=Begin))return;
        L[Slot]=FMath::Min(End,L[Slot]+Dt);
    };
    if(M[Portal]==Outside&&!M[Dog])
    {
        Cue(ToKeys,1.f,1.73f,T.Place.Y>496.);
        Cue(ToKeys,0.f,1.f,T.Place.Y>78.);
    }
    if(M[Portal]==Across&&!M[Air])
    {
        Cue(ToCup,1.86f,2.85f,T.Place.Y<2740.);
        Cue(ToCup,.91f,1.86f,T.Place.X>2692.&&T.Place.Y<3212.);
        Cue(ToCup,0.f,.91f,T.Place.X>2283.);
    }
    if(!M[Dog]&&T.Place.Y>=866&&T.Place.Z>995.)
    {
        M[Dog]=1; L[DogTime]=0; B.Save();
    }
    if(M[Dog])
    {
        const double Previous=L[DogTime];
        const bool Waiting=M[Dog]==2&&T.Place.Y<3230&&M[Portal]==Outside&&Previous<2.39;
        L[DogTime]=FMath::Min(Waiting?2.34f:6.f,L[DogTime]+Dt);
        if(M[Dog]==1&&Previous<.67&&L[DogTime]>=.67)Sound("Latch",.45f,1.28f);
        if(M[Dog]==2&&Previous<2.49&&L[DogTime]>=2.49)Ping(B,2.6f,1.07f);
        if(M[Dog]==2&&Previous<3.54&&L[DogTime]>=3.54)Sound("Wing",.4f,1.32f);
    }
    if(M[Copy])Advance(CopyTime,.68f);
    if(M[Paste])Advance(PasteTime,.48f);
    if(M[Erase])Advance(EraseTime,.43f);
    if(M[Clasp])Advance(Gate,1.07f);
    if(M[Portal]==Diving)
    {
        // The pup has priority in the doorway. Keep the short jump moving
        // even for a player who jumped as soon as the eraser opened.
        Stop();const double wait=M[Dog]==2?FMath::Max(0.,3.61-L[DogTime]):0.;
        if(wait<=0.)L[PortalTime]+=Dt;
        else L[PortalTime]=FMath::Min(.29f,L[PortalTime]+Dt*.55f);
        double t=Inter(L[PortalTime],0.,.86);
        T.Place=Quad(T.Respite,T.Respite+V(265,135,320),GlassAt(.255,.646,9),t);
        T.Yaw=43.;T.Speed.Z=306*(1-2*t);
        if(L[PortalTime]>=.88f)
        {
            M[Portal]=Reading;L[PortalTime]=0;M[Dog]=3;
            Sound("Chime",.43f,1.37f);
            B.G.MouseHeld=B.G.MenuPress=false;B.G.Held.Reset();
            B.Save();
        }
        return;
    }
    if(M[Portal]==Reading){Stop();L[PortalTime]+=Dt;return;}
    if(M[Portal]==ComingOut)
    {
        Stop(); L[PortalTime]+=Dt;
        const double t=Inter(L[PortalTime],.09,1.09);
        T.Place=Quad(GlassAt(.234,.67,15),V(2110,3700,2180),MouseAt,t);
        T.Yaw=-77;T.Speed.Z=385.-990.*t;
        if(L[PortalTime]>=1.09)
        {
            M[Portal]=Across;T.Yaw=0;L[PortalTime]=0;
            Arrive(13,MouseAt,5);Sound("Coin",.56f);B.Save();
        }
        return;
    }
    if(M[Paid])
    {
        Stop();L[PaidTime]+=Dt;
        const double pay=L[PaidTime];
        auto axis=(Envelope-T.Respite).GetSafeNormal2D();
        if(axis.IsNearlyZero())axis=Side(1.);
        T.Yaw=FMath::FixedTurn(T.Yaw,float(axis.Rotation().Yaw),Dt*582.f);
        const V previous=T.Place;
        const V land=Envelope-axis*45.+Zed(5.5);
        T.Place=FMath::Lerp(T.Respite,land,Inter(pay,0.,.535));
        double step=Gap(previous,T.Place);
        if(step>.041&&pay<.52){T.Gait+=step/159.375;N.Walk=.55f;}
        if(M[Paid]==1&&pay>1.575)
        {
            M[Paid]=2;T.Picked|=1;
            B.Count("LateCoin",TEXT("姐姐迟到的工资，终于落到了我手里。"));
            B.Count("LoftFound",TEXT("她在最高的地方，给一只飞不动的鸟改图。"));
            Sound("Coin",.92f);B.Save();
        }
        if(L[PaidTime]>3.86f)B.NewJournal(2);
        return;
    }
    if(M[Air]==1)
    {
        Stop();L[WindTime]+=Dt;
        const double t=L[WindTime];
        double Up=Inter(t,0.,1.72),Float=Inter(t,.73,2.15);
        T.Place=FMath::Lerp(T.Respite,V(2860,1380,1930),Inter(t,0.,.57));
        T.Place=FMath::Lerp(T.Place,V(2860,1051,1930),Float);
        double drift=double(B.GoHeld(EKeys::W))-double(B.GoHeld(EKeys::S));
        L[Rock]=FMath::Clamp(L[Rock]+float(drift*Dt*154.),-112.f,112.f);
        T.Place.X+=L[Rock]*BlendAt(t/2.15);
        T.Place.Z+=Up*550.+BlendAt(Float)*156.;
        T.Speed.Z=415*(1.-Float*2.); T.Yaw=-90.+drift*20.;
        if(t>=2.15){M[Air]=2;L[DogBeat]=0;T.Yaw=-52;Arrive(19,V(2860,1051,2480),6);Sound("Feather");}
        return;
    }
    const float load=(T.Ground==12&&!T.Jumped)?1.f:0.f;
    L[Clockwise]=FMath::FInterpTo(L[Clockwise],load,Dt,load>.5f?8.f:23.f);
    if(T.Zoom>0&&N.Bounce<=Dt*1.55)N.Relax=.84f;
    if(N.Afoot)NewGround(B);else M[BeforeFall]=-1;
    if(T.Ground==10&&M[Erase])Claim(B,4,10,V(1021,3435,1390));
    if(M[Portal]==Outside&&M[Erase]&&T.Place.Y>3290&&T.Place.X>770&&T.Place.X<1485&&T.Place.Z>=1373)
    {
        if((T.Jumped&&!N.Afoot&&T.Place.Z>1426)||T.Place.Y>3832)StartMonitor(B);
    }
    if(M[Portal]==Across&&!M[Air]&&T.Place.Y<1610&&T.Place.Y>1160&&
        FMath::Abs(T.Place.X-2860)<177&&T.Place.Z>=1892&&T.Place.Z<2195)
    {
        M[Air]=1;L[WindTime]=L[Rock]=0;T.Respite=T.Place;
        N.Afoot=false;T.Ground=-1;Stop();T.Zoom=0;Sound("Wing",.7f,.79f);
        Sound("Feather",.69f,.66f);
    }
    if(T.Ground==24&&M[Clasp]&&T.Place.X>4356&&L[Hoist]<1.)
    {
        if(L[Hoist]<=.0001f)Sound("Tumbler",.69f,.9f);
        Advance(Hoist,1.62f);
    }
    if(T.Ground==26&&T.Place.Y>792.&&!M[Ferry])
    {
        M[Ferry]=1;Sound("Paper",.72f,.85f);B.Save();
    }
    if(M[Ferry])
    {
        const auto Was=L[Fold];Advance(Fold,1.13f);
        if(Was<1.f&&L[Fold]>=1.f)Sound("Wing",.47f,.7f);
        if(L[Fold]>=1.f&&L[Sail]<1.f&&T.Ground==26)
        {
            auto t=L[Sail];
            Advance(Sail,B.GoHeld(EKeys::D)?5.7f:8.3f);
            if(t<.925&&L[Sail]>=.925)Sound("Coin",.54f,.91f);
        }
    }
    if(T.Ground==27&&B.Close(Envelope,148)&&!M[Paid]){T.Respite=T.Place;M[Paid]=1;L[PaidTime]=0;B.Save();}
    if(T.Ground>=0&&N.Idle>5.3&&L[BarkDelay]<=0&&M[Dog]<3&&M[Dog]!=2){Ping(B,18.f,.94f);}
}
}
