#include "ShiftLateCoin.h"
#include "Camera/PlayerCameraManager.h"
#include "Misc/CommandLine.h"
#include "Engine/LocalPlayer.h"
#include "GameFramework/PlayerController.h"

namespace Notebook::Late
{
static double ReadingWeight(const Book& B)
{
    const int mode=B.N.Mark[Portal];
    if(mode==Reading)return 1.;
    if(mode==ComingOut)return 1.-Inter(B.N.Slider[PortalTime],.16,1.13);
    if(mode==Diving)return .407+.593*Inter(B.N.Slider[PortalTime],.03,.88);
    if(mode==Outside&&B.N.Mark[Erase])
        return .407*Inter(B.T.Place.Y,2975.,3450.);
    return 0.;
}
void Follow(Book& B,float Dt)
{
    auto& T=B.T; auto& N=B.N; auto& S=B.S;
    const auto& M=N.Mark;const auto& L=N.Slider;
    const bool Drag=B.G.MouseHeld && M[Portal]!=Reading;
    const V Front=Rot(0,T.Pivot.X,0).Vector(), Right=V::UpVector.Cross(Front);
    const V Goal=B.TrailGoal(), Foot=T.Place, Pin0=Foot+Zed(98);
    const double FollowLead=FMath::Clamp((Goal-Foot).Dot(Right),-502.,502.);
    const double Along0=FMath::Clamp((Goal-Foot).Dot(Front),-346.,497.);
    const double Facing=Inter(Front.X,.31,1.)*(1.-Inter(FMath::Abs(T.Pivot.Y),10.,33.));
    const double Board=Inter(Foot.Y,447,840)*Inter(Foot.X,2030,1430);
    const double LateSky=Inter(Foot.Z,2610.,3020.);
    const double OnBook=Inter(Foot.Z,875,1080);
    const double Crossing=Inter(Foot.X,1950,2700)*Inter(Foot.Y,3500,2900)*Inter(Foot.Z,2610,2180);
    const double Boat=Inter(Foot.X,4150,4670)*Inter(Foot.Z,3280,3540);
    const double Entry=(1.-Inter(L[PageTime],3.78,6.7))*(1.-Inter(Foot.Y,32.,513.))*OnBook;
    const double Floor=1.-OnBook;
    const double Rung=T.Fly?1.:0.;
    const double Pressing=Inter(Foot.X,3030,3430)*Inter(Foot.X,4560,4210);
    const double Read=ReadingWeight(B);
    const double Slope=FMath::Clamp(FollowLead/246.,-1.,1.);
    const double Tilt=LerpD(25.+Board*9.+Crossing*6.+Pressing*11.+Boat*2.-Floor*7.,6.,Rung);
    double Ang=FMath::DegreesToRadians(Tilt-T.Pivot.Y);
    double Length=748.+Board*105.+LateSky*89.+Boat*236.+Crossing*130.-Rung*135.-Floor*72.;
    V Eye=Pin0-Front*Length*FMath::Cos(Ang)+Zed(Length*FMath::Sin(Ang));
    V Aim=Pin0+Front*FMath::Clamp(Along0*.38,0.,158.)+Zed(FMath::Clamp((Goal.Z-Foot.Z)*.21,-37.,79.));
    Aim+=Right*(Drag?0.:Slope*139.);
    Aim+=V(T.Speed.X,T.Speed.Y,0.).GetClampedToMaxSize(327.)*.126;
    if(T.Fly||M[Air]==1)
    {
        Aim+=Zed(52.);
        Eye+=Right*(118.*Facing);
    }
    if(Facing>.001)
    {
        double Hold=Entry*Facing;
        if(M[Prologue])
        {
            Eye=FMath::Lerp(Eye,Foot+V(-514,-64,160),Hold);
            Aim=FMath::Lerp(Aim,Foot+V(672,541,250),Hold);
        }
        else
        {
            Eye+=Side((-116.+152.*Rung)*Facing);
            Aim+=Zed((28.+70.*(1.-Inter(B.F.Seconds,.75,2.8)))*Facing);
        }
        // Put the girl's profile against the page and the little dog on the
        // first wedge of sunlight. Move the boom clear before the keys.
        if(M[Prologue]==1||(!M[Prologue]&&T.Fly&&Foot.Z>865))
        {
            const double Intro=(1.-Inter(L[PageTime],.85,1.62))*(M[Prologue]?1.:Inter(Foot.Z,865.,1070.));
            Eye=FMath::Lerp(Eye,Foot+V(-787,-132,250),Intro);
            Aim=FMath::Lerp(Aim,Foot+V(810,-173,405),Intro);
        }
        double Green=Crossing*Facing*Inter(Foot.Y,2120.,1590.);
        Eye+=Side(Green*203.);
        double Rack=Pressing*Facing;
        Eye+=Side(Rack*223.)+Zed(126.*Rack);
        if(Boat>0.)
        {
            double drift=BlendAt(L[Sail]);
            Aim+=Side(Boat*(123.+54.*drift)*Facing)+Zed(151.*drift);
            Eye+=Zed(Boat*(98.-139.*drift))+Side(-266.*drift);
        }
        if(M[Paid])
        {
            const auto q=Inter(L[PaidTime],.025,1.49);
            const double hold=Inter(L[PaidTime],1.68,2.94);
            const double finish=Inter(L[PaidTime],2.1,3.68);
            V axis=(Envelope-T.Respite).GetSafeNormal2D();
            if(axis.IsNearlyZero())axis=Side(1.);
            auto RightSide=V::UpVector.Cross(axis);
            if(RightSide.X>.0)RightSide=-RightSide;
            V establish=Foot+RightSide*(277.-finish*97.)+axis*(170.+finish*41.)+Zed(116.+hold*24.);
            Eye=FMath::Lerp(Eye,establish,q);
            Aim=FMath::Lerp(Aim,Foot+axis*27.+Zed(72.+hold*44.),q);
        }
    }
    B.Cushion(Eye,Pin0);
    if(Read>0.)
    {
        // The external set remains in this camera. Only the monitor plane
        // owns the screen texture, including the cursor and flat puppy.
        const double ZoomIn=M[Portal]==Reading?Inter(L[PortalTime],0.,.78):M[Portal]==ComingOut?1.-Inter(L[PortalTime],0.,.5):0.;
        const V ScreenEye=FMath::Lerp(V(-212,2222,2000),V(447,2514,2076),ZoomIn);
        const V ScreenAim=FMath::Lerp(V(1960,4135,1970),V(1916,4322,1982),ZoomIn);
        Eye=FMath::Lerp(Eye,ScreenEye,Read);
        Aim=FMath::Lerp(Aim,ScreenAim,Read);
    }
    bool Snap=T.Track.IsNearlyZero()||Dt<=.0001||B.F.Seconds<.05||T.Pause>0;
    double Approach=Snap?1.:1.-FMath::Exp(-(Drag?22.:Read>0?9.:7.6)*Dt);
    const double Height=Snap?1.:1.-FMath::Exp(-(T.Fly||Drag||Read>0.?12.:N.Afoot?7.42:4.58)*Dt);
    double z=LerpD(T.Track.Z,Eye.Z,Height);
    T.Track=FMath::Lerp(T.Track,Eye,Approach);T.Track.Z=z;
    T.Aim=FMath::Lerp(T.Aim,Aim,Approach);
    if(Read<.015)B.Cushion(T.Track,Pin0);
    (void)S;
}
void Frame(Book& B)
{
    const double Read=ReadingWeight(B);
    int W=1600,H=900;
    if(!B.G.PC||!B.G.PC->PlayerCameraManager)return;
    B.G.PC->GetViewportSize(W,H);
    // Preserve the whole glass and its stand. With MaintainY the engine
    // already widens the view on wide displays. Do not widen it twice.
    const auto* Player=B.G.PC->GetLocalPlayer();
    const auto& Lens=B.G.PC->PlayerCameraManager->GetCameraCacheView();
    const auto Axis=Lens.AspectRatioAxisConstraint.Get(Player?Player->AspectRatioAxisConstraint.GetValue():AspectRatio_MaintainYFOV);
    const bool LockX=Axis==AspectRatio_MaintainXFOV||(Axis==AspectRatio_MajorAxisFOV&&W>H);
    double Aspect=W>0&&H>0?double(W)/H:16./9.;
    double Ratio=Aspect*9./16.;
    double Fit=Lens.bConstrainAspectRatio?1.:LockX?FMath::Max(Ratio,1.):FMath::Max(1./Ratio,1.);
    const double Wake=B.N.Mark[Prologue]?(1.-Inter(B.N.Slider[PageTime],3.23,6.35))*
        Inter(B.N.Slider[PageTime],1.1,2.)*(1.-Inter(B.T.Place.Y,42.,446.)):0.;
    double FOV=FMath::RadiansToDegrees(2.*FMath::Atan(Fit*FMath::Tan(FMath::DegreesToRadians(LerpD(37.5+2.75*Wake,32.5,Read)))));
#if !UE_BUILD_SHIPPING
    int Take=0;
    if(FParse::Value(FCommandLine::Get(),TEXT("LateView="),Take))
    {
        if(Take==95&&B.N.Mark[Prologue]==2)
            Take=FMath::FloorToInt(B.N.Slider[PageTime]*1.25f)%6+1;
        if(Take==90)Take=FMath::FloorToInt(B.F.Seconds/1.6f)%6+1;
        if(Take==96&&B.N.Mark[Prologue]==2&&B.N.Slider[Sail]>.275f&&B.N.Slider[Sail]<.745f)
        {
            Take=B.N.Slider[Sail]<.42f?4:B.N.Slider[Sail]<.59f?1:6;
        }
        if(Take==97&&B.T.Fly)
        {
            const auto at=B.T.Place+V(22,0,86);
            B.MoveCamera(at+V(-137,256,23),at,61.);return;
        }
        if(Take==91)Take=FMath::FloorToInt(B.F.Seconds/1.6f)%6+11;
        if(Take>=11&&Take<=16)
        {
            double Angle=60.*(Take-11)+B.T.Yaw;
            auto at=B.T.Place+Zed(94);
            auto p=at+Rot(0.,Angle,0.).Vector()*322.+Zed(38.);
            B.MoveCamera(p,at,63.);return;
        }
        if(Take==1){B.MoveCamera({-6040,3510,4690},{2280,2230,1785},59.f);return;}
        if(Take==2){B.MoveCamera({-576,-141,1300},{2100,1385,1620},79.);return;}
        if(Take==3){B.MoveCamera({245,2568,2040},{2130,4125,1955},69.);return;}
        if(Take==4){B.MoveCamera({-6660,371,4025},{2190,1830,1760},56.7f);return;}
        if(Take==6){B.MoveCamera({-5060,-2360,4910},{2260,1810,1690},64.f);return;}
        if(Take==5){B.MoveCamera({1115,5280,2850},{3120,1170,2210},65.);return;}
    }
#endif
    B.MoveCamera(B.T.Track,B.T.Aim,FOV);
}
}
