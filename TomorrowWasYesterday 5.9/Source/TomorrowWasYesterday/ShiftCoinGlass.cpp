#include "ShiftCoinCraft.h"
#include "GameFramework/PlayerController.h"
#include "Misc/CommandLine.h"
#include "Camera/PlayerCameraManager.h"
namespace Notebook::Late
{
static const V2 IconCentre[]={{0.,0.},{1080.,195.},{1323.,458.},{1024.,642.},{1470.,769.},{1458.,123.},{1458.,212.}};
static void Glasshouse(Book& B)
{
    auto& S=B.S; Craft b;
    // Everything in the player's reach is physically on one side of this pane.
    auto* R=S.Root("BayFrame",ScreenAt,ScreenFace);
    b.Local(V(51,0,0),Rot(90,0,0));
    b.Round({},{FH+112,FW+100,70},54,Petrol,20,Keys,8);
    b.Round({0,0,33},{FH+89,FW+89,28},47,0x132535,11,Alloy,8);
    b.Trim({0,0,49},{FH+73,FW+72,0},39,4.6,0xcd9c62);
    b.Round({0,0,48},{FH+30,FW+30,4},22,0x052735,2,Pupil,8);
    b.Local({});
    b.Ellipse({-4,795,-549},{8,17,8},0xb2e7cb,GoldGlow);
    b.Round({61,0,-783},{94,153,444},36,0x295867,18,BrassEdge);
    b.Round({61,0,-603},{101,158,28},26,Brass,6,Alloy);
    b.Round({42,0,-1015},{491,799,53},109,0x244d57,19,Alloy,7);
    b.Trim({42,0,-990},{453,758,0},92,4,0xf3c081);
    b.Round({42,0,-1053},{469,748,24},86,0x272537,9,Matte);
    b.Cable({103,0,-532},{482,163,-751},{284,-312,-1004},{137,-415,-1041},15,Petrol,32,Keys);
    b.Cable({137,-415,-1041},{-228,-643,-1050},{-468,-693,-1048},{-808,-815,-1047},14,Petrol,22,Keys);
    b.Finish(S,"OliveDisplay",R);
    auto L=Side(FW*.5),H=Zed(FH*.5);
    b.Glass(-L+H,L+H,L-H,-L-H);
    b.Glaze(S,"DeskFolio",V::ZeroVector,Rot::ZeroRotator,true,R);
}
static bool Locate(Book& B,V2 P,V2& Uv)
{
    int32 w=0,h=0;auto* pc=B.G.PC.Get();
    if(!pc)return false;
    pc->GetViewportSize(w,h);
    if(w<1||h<1)return false;
    V Eye,Dir;if(!pc->DeprojectScreenPositionToWorld(P.X*w/1600.,P.Y*h/900.,Eye,Dir))return false;
    V p=ScreenFace.UnrotateVector(Eye-B.S.Studio-ScreenAt);
    V d=ScreenFace.UnrotateVector(Dir);
    if(d.X<.00001||p.X>0)return false;
    auto point=p-d*(p.X/d.X);
    Uv=V2(.5+point.Y/FW,.5-point.Z/FH);
    return Uv.X>=0&&Uv.X<1&&Uv.Y>=0&&Uv.Y<1;
}
static int PickIcon(Book& B,V2 UV)
{
    const V2 hit(UV.X*1600.,UV.Y*900.);
    int sheet=B.N.Mark[OpenPage];
    auto Over=[&](int i,double a,double h){V2 p=hit-IconCentre[i];return FMath::Abs(p.X)<a&&FMath::Abs(p.Y)<h;};
    if(sheet)return (hit-IconCentre[sheet==3?6:5]).Size()<=78.?5:0;
    if((hit-IconCentre[4]).Size()<99)return 4;
    if(Over(1,231,136))return 1;
    if(Over(2,193,137))return 2;
    if(Over(3,149,175))return 3;
    return 0;
}
bool Click(Book& B,V2 P,bool Down,bool Moving)
{
    auto& M=B.N.Mark;
    if(M[Portal]!=Reading)return Halt(B.N);
    if(Moving)return true;
    V2 UV;const int i=Locate(B,P,UV)?PickIcon(B,UV):0;
    if(Down){B.G.PointerDown=P;B.G.MenuPress=(i>0);B.S.Times.Add("PanePress",i);return true;}
    bool GoodClick=B.G.MenuPress&&i>0&&B.S.Times.FindRef("PanePress")==i;
    B.G.MouseHeld=B.G.MenuPress=false;
    if(!GoodClick)return true;
    if(i>=4)LeaveScreen(B);
    else
    {
        M[OpenPage]=i;M[ReadPages]|=1<<(i-1);
        B.G.Sound(i==1?"Feather":"Paper",.63f,ESoundBus::FX,1.12f);
        B.Save();
    }
    UE_LOG(LogTemp,Display,TEXT("Late Coin | paper %d, read %d, glass %.3f %.3f"),i,M[ReadPages],UV.X,UV.Y);
    return true;
}
void ScreenUpdate(Book& B,bool Build)
{
    auto& S=B.S;
    if(Build)Glasshouse(B);
    auto* I=DyeOf(S,"DeskFolio");if(!I)return;
    const auto& M=B.N.Mark;const auto& L=B.N.Slider;
    const bool Control0=M[Portal]==Reading;
    float Pup=M[Dog]==2?FMath::Max(0.f,L[DogTime]-3.59f):0.f;
    if(Control0)Pup=1.f;
    V2 uv(.255,.646);
    bool Over=Control0&&Locate(B,B.G.Pointer,uv)&&B.G.Page==EPage::Play;
    int hit=Over?PickIcon(B,uv):0;
    B.G.PC->CurrentMouseCursor=Over?EMouseCursor::None:EMouseCursor::Default;
    I->SetScalarParameterValue("Hover",hit);
    // The red kerchief lands at the tip of a paper pointer. Do not
    // warp the system mouse or accept clicks at the animated landing.
    double TipAlpha=Over?1.:0.;
    if(M[Portal]==Diving)
    {
        TipAlpha=Inter(L[PortalTime],.71,.851);
        uv=V2(.255,.623);
    }
    if(Control0&&!Over&&!M[OpenPage]&&B.G.Page==EPage::Play)
    {
        double t=Inter(L[PortalTime],.0,.735);
        uv=V2(.255+.168*t,.623+.018*t-.085*BlendAt(t));
        TipAlpha=1.-Inter(L[PortalTime],1.12,1.51);
    }
    if(M[Portal]==ComingOut)
    {
        TipAlpha=1.-Inter(L[PortalTime],.045,.268);
        uv=V2(.234,.641);
    }
    I->SetScalarParameterValue("ActiveCursor",TipAlpha);
    I->SetScalarParameterValue("HasRead",M[ReadPages]?1.f:0.f);
    I->SetScalarParameterValue("ClockInk",B.F.Seconds);
    I->SetScalarParameterValue("PupTime",Pup);
    I->SetScalarParameterValue("Page",M[OpenPage]);
    I->SetScalarParameterValue("Ready",M[Erase]?Inter(L[DogTime],.69,1.38):0.);
    Param(I,"Mouse",V(uv.X,uv.Y,0.));
#if !UE_BUILD_SHIPPING
    if(Control0&&L[PortalTime]>1.85&&B.G.PC->PlayerCameraManager&&
       V::Dist(B.G.PC->PlayerCameraManager->GetCameraLocation(),S.Studio+V(447,2514,2076))<3.&&
       !S.Times.FindRef("PaneHits")&&FParse::Param(FCommandLine::Get(),TEXT("StoryQA")))
    {
        int32 W,H;B.G.PC->GetViewportSize(W,H);
        for(int i=1;i<=6;i++)
        {
            auto Center=IconCentre[i]; V2 At;
            if(B.G.PC->ProjectWorldLocationToScreen(S.Studio+GlassAt(Center.X/1600.,Center.Y/900.),At))
                UE_LOG(LogTemp,Display,TEXT("Late Coin | target %d at %.1f %.1f"),i,At.X*1600./W,At.Y*900./H);
        }
        S.Times.Add("PaneHits",1);
    }
#endif
}
}
