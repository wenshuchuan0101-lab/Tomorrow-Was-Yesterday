#include "ShiftCoinCraft.h"
#include "Misc/CommandLine.h"
namespace Notebook::Late
{
namespace
{
void BookDrop(Book& B)
{
    auto& S=B.S;Craft b;
    // Hand span and elbow reach are taken from the existing Stow performance.
    // The spine lands against the back end of the same pad in both worlds.
    S.ActorBody("YaoAtWork",TEXT("Yao"),{},Rot::ZeroRotator);
    b.Stack({},V(827,671,116),0x246361,1);
    b.Round({0,0,5.},{743,590,10},13,0xffeccb,3,Pulp);
    for(int j=0;j<10;j++)b.Block({-298.+67*j,0.,11.},{2.1,476.,.46},0xc5b6a1);
    for(int i=0;i<13;i++)
    {
        b.Local({-350.+58*i,-303.,0},Rot(0,0,90));
        b.Loop({},48.,4.,Brass,19,BrassEdge);
    }
    b.Finish(S,"YaoNotebook");
    // Four bent leaves fan towards the lens. Their physical backs fill the
    // field of view for a fraction of a second before the eyelids close.
    for(int i=0;i<4;++i)
    {
        for(int j=0;j<34;++j)
        {
            auto A=[&](double u,double s)
            {
                return V(-u*1765.,s*1127.+u*241.,u*u*131.+62.*Wave(UE_PI*u));
            };
            double x=j/34.,y=(j+1.)/34.;
            b.Face(A(x,-1.),A(x,1.),A(y,1.),A(y,-1.),i%2?0xffeed0:0xffdbac,0,1,Pulp);
            if(j%3==1)b.Line(A(x,-.84)+Zed(.7),A(x,.84)+Zed(.7),.99,0xc69b74,Pulp);
        }
        b.Finish(S,Id(TEXT("NotebookFlick"),i));
    }
}
}
void WakeShot(Book& B,bool Build)
{
    auto& S=B.S;auto& N=B.N;
    if(Build)BookDrop(B);
    const double t=N.Slider[PageTime];
    bool Dream=(N.Mark[Prologue]&&t>=1.11);
#if !UE_BUILD_SHIPPING
    int Concept=0;
    if(FParse::Value(FCommandLine::Get(),TEXT("LateView="),Concept)&&Concept>0&&Concept!=95&&Concept!=96&&Concept!=97)Dream=true;
#endif
    bool Change=Build||((S.Times.FindRef("Arrival")>.5)!=Dream);
    if(Change)
    {
        S.Times.Add("Arrival",Dream?1.f:0.f);
        S.Hide("YaoAtWork",Dream);
        S.Hide("YaoNotebook",Dream);
        for(int i=0;i<4;i++)S.Hide(Id(TEXT("NotebookFlick"),i),Dream);
        // Keep the lower desktop, monitor, books, pencil, cup and plant.
        // The paper stream and articulated rack unfurl behind the blackout.
        for(FName k:{"Waterline","ThinRuler","ChainSuspension","PaperBoat","HighDock",
              "ReadingLamp","SalaryArchive","EarnedEnvelope","LampPool","PulleyFrame",
              "FoldLift","Hanger","HighTray","BrassInbox","AcrossTrays","TeaLadder","RedFolder",
              "PinWing0","PinWing2","PaperPin0","PaperPin2","FilingSky","RouteStems","RollingStrip","LegClouds","PawRelease","CityBelow","WestLeaves"})
            S.Hide(k,!Dream);
        for(int i=19;i<=21;i++)S.Hide(Id(TEXT("TeaLeaf"),i),!Dream);
    }
    S.Hide("NarrowBoards",Dream);
    if(Dream)return;
    double p=Inter(t,.028,.70);
    S.Pose("YaoAtWork",{1610,-781,0},Rot(0,126,0),V(13.8));
    S.Perform("YaoAtWork","Stow",float(.025+1.12*t),1.f,false);
    V C=FMath::Lerp(V(1210,-205,1483),V(1042,22,1198),p);
    S.Pose("YaoNotebook",C,Rot(12.-12.*p,9.-9.*p,-6.+6.*p),V(1));
    for(int i=0;i<4;i++)
    {
        float alpha=Inter(t,.16+i*.039,.81+i*.036);
        S.Hide(Id(TEXT("NotebookFlick"),i),t<.16+i*.039);
        S.Pose(Id(TEXT("NotebookFlick"),i),C+V(107.-4.*i,0,12.+9.*i),
               Rot(-107.+108.*alpha,12.*(1.-alpha),-6.+4.*i),
               V(.54+.62*alpha,.38+.51*alpha,.54+.62*alpha));
    }
}
// The knot is skinned to the chest. Two pleated streamers follow it, lagging
// behind the shoulders on a turn. End points are shared between adjacent folds.
static void Neckerchief(Book& B,bool Build,double Fade)
{
    auto& S=B.S;
    const int pieces=7;
    if(Build)
    {
        Craft b;
        for(int n=0;n<2;n++)
        {
            for(int j=0;j<pieces;j++)
            {
                const double h=n?8.6:11.5;
                const double w=n?5.3:6.52;
                const double a=w*(.78+.21*Wave(j*.45)),d=w*(.78+.21*Wave((j+1.)*.45));
                double u=j==pieces-1?.49*h:0.;
                const auto c=n?0xde2515:0xf33919;
                b.Face({1.,-a,0.},{1.,0.,1.2},{-h+u,0.,1.2},{-h,-d,.0},c,0,1,Matte);
                b.Face({1.,0.,1.2},{1.,a,.0},{-h,d,.0},{-h+u,0.,1.2},n?0xfa4323:0xff5d22,0,1,Matte);
                b.Face({1.,a,.03},{1.,a+.69,.08},{-h,d+.69,.08},{-h,d,.03},0xff9838,0,1,Matte);
                b.Finish(S,Id(TEXT("RedStream"),j+n*pieces));
            }
        }
    }
    auto* body=S.Performers.FindRef("LittleSister").Get();if(!body)return;
    auto& T=B.T;
    V knot=T.Place+Rot(0,T.Yaw,0).RotateVector(V(-12.,-2.,134.));
    int bone=body->GetBoneIndex("chest");
    if(bone>=0)
    {
        auto joint=body->GetSocketTransform("chest",RTS_Component).GetLocation();
        knot=body->GetRelativeTransform().TransformPosition(joint+V(-10.,-1.,12.));
    }
    double now=B.Seconds(),dt=ReadTime(S,"Tied",now,Build);
    auto& swing=S.Times.FindOrAdd("TieYaw",T.Yaw);
    swing=dt<.0001?T.Yaw:FMath::FixedTurn(swing,float(T.Yaw),dt*381.f);
    const double rate=FMath::Clamp(T.Speed.Size2D()/337.,0.,1.);
    for(int n=0;n<2;n++)
    {
        V link=knot;
        for(int i=0;i<pieces;i++)
        {
            auto id=Id(TEXT("RedStream"),i+n*pieces);
            const double w=double(i)/pieces;
            double phase=now*(6.2+rate*2.5)+n*.77-i*.89;
            const double drop=12.+(1.-rate)*(34.+w*10.)+(T.Fly?11.:0.);
            double curl=(10.+11.*w)*Wave(phase)-FMath::Clamp(-T.Speed.Z*.071,-23.,37.);
            double yaw=T.Yaw+w*FMath::Clamp(DeltaAngle(T.Yaw,swing),-48.,48.)+(n?-9.:4.)+12.*Wave(.76*now-i*.61);
            Rot r(FMath::Clamp(drop+curl,-37.,73.),yaw,16.*Wave(phase*.74)-13.);
            S.Hide(id,Fade>.99);
            S.Pose(id,link,r,V(FMath::Max(.007,1.-Fade)));
            link-=r.Vector()*(n?8.6:11.5)*(1.-Fade);
        }
    }
}
static void PaperLight(Book& B,bool Build)
{
    // Bind the desk lighting only to actors spawned in this stage.
    // Nothing is written to the original cast or to the six-chapter palette.
    auto& S=B.S;
    if(!S.InkPass)return;
    auto* Girl=S.Performers.FindRef("LittleSister").Get();
    if(!Girl)return;
    if(Build)
    {
        auto* WestLight=LoadObject<UMaterialInterface>(nullptr,TEXT("/Game/NightShift/LateCoin/M_April.M_April"));
        if(!WestLight)return;
#if WITH_EDITOR
        if(WestLight->IsCompiling())WestLight->EnsureIsComplete();
#endif
        auto* NewDye=UMaterialInstanceDynamic::Create(WestLight,S.EchoRoot);
        for(FName tag:{"LittleSister","YaoAtWork"})
            if(auto* who=S.Performers.FindRef(tag).Get())
                for(int id=0;id<who->GetNumMaterials();++id)who->SetMaterial(id,NewDye);
    }
    auto* Dye=Cast<UMaterialInstanceDynamic>(Girl->GetMaterial(0));
    if(!Dye)return;
    if(S.InkPass->K2_GetScalarParameterValue("WidthCM")>.01f&&Dye->K2_GetScalarParameterValue("WidthCM")<=.01f)
    {
        for(FName name:{"Easel","Horizontal","Vertical","Along"})
            Dye->SetVectorParameterValue(name,S.InkPass->K2_GetVectorParameterValue(name));
        for(FName name:{"Pixels","WidthCM"})
            Dye->SetScalarParameterValue(name,S.InkPass->K2_GetScalarParameterValue(name));
        Dye->SetTextureParameterValue("Negative",S.InkPass->K2_GetTextureParameterValue("Negative"));
        Param(Dye,"StageSpace",S.Studio);
    }
    auto* Minted0=S.Parts.FindRef("Mint").Get();
    Param(Dye,"Gold",Minted0&&B.N.Mark[Prologue]==2?Minted0->GetRelativeLocation():V(-15000.));
}
void Album(Book& B,bool Build)
{
    auto& S=B.S;auto& M=B.N.Mark;auto& L=B.N.Slider;
    Param(S.InkPass,"Stamp",S.Studio+B.T.Place);
    // A flattening at the plane itself before the folded sprite takes over.
    double phase=M[Portal]==Diving?Inter(L[PortalTime],.57,.86):
        M[Portal]==Reading?1.:M[Portal]==ComingOut?1.-Inter(L[PortalTime],.09,.39):0.;
    // Evaluate the grasp after the current frame's animation and foot placement.
    CoinShot(B,Build);
    PaperLight(B,Build);
    Neckerchief(B,Build,phase);
    if(phase>.998)S.Hide("LittleSister",true);
    else if(phase>.0001)
    {
        S.Pose("LittleSister",B.T.Place,Rot(0,LerpD(B.T.Yaw,67.,phase),0),V(1.-.986*phase,1.-.79*phase,1.-.69*phase));
    }
}
}
