#include "ShiftDraw.h"
#include "ShiftCounter.h"
#include "ShiftPaths.h"
#include "ShiftScenery.h"
#include "Framework/Application/SlateApplication.h"
#include "Rendering/SlateRenderer.h"

using namespace OfficeBP;
namespace
{
constexpr uint32 Chalk=0xfff5de,InkWash=0x191724,Amber=0xffcd8b,Tint=0xbceadd;
}

void FShiftDraw::Haze(double X,double Y,double W,double H,float Amount,uint32 Shade)
{
    if(Amount<.005f||W<1||H<1)return;
    // A soft falloff, in linear light, under a letter. There is no panel at
    // the edge, even at very low exposure or when seen against sunlit paper.
    constexpr int N=32;
    constexpr double Radius[]={.0,.37,.63,.84,1.0};
    constexpr float Opacity[]={1.f,.86f,.48f,.113f,0.f};
    TArray<FSlateVertex> Vert;TArray<SlateIndex> Faces;
    Vert.Reserve(5*N);Faces.Reserve(24*N);
    for(int r=0;r<5;r++)
    {
        const FColor Pigment=Ink(Shade,Amount*Opacity[r]).ToFColorSRGB();
        for(int j=0;j<N;j++)
        {
            double U=UE_TWO_PI*j/N;
            FVector2D Local=Pt(X+W*Radius[r]*FMath::Cos(U),Y+H*Radius[r]*FMath::Sin(U));
            Vert.Add(FSlateVertex::Make<ESlateVertexRounding::Disabled>(Geo.GetAccumulatedRenderTransform(),FVector2f(Local),FVector2f(.5f,.5f),Pigment));
            if(r)
            {
                int a=(r-1)*N+j,b=(r-1)*N+(j+1)%N;
                Faces.Add(a);Faces.Add(a+N);Faces.Add(b+N);
                Faces.Add(a);Faces.Add(b+N);Faces.Add(b);
            }
        }
    }
    auto Brush=FSlateApplication::Get().GetRenderer()->GetResourceHandle(*Paper);
    FSlateDrawElement::MakeCustomVerts(Out,Layer++,Brush,Vert,Faces,nullptr,0,0);
}
void FShiftDraw::Arc(double X,double Y,double R,double Begin,double End,uint32 Color,float Weight,float A)
{
    if(A<=.001f||End<=Begin)return;
    int Count=FMath::Clamp(FMath::CeilToInt((End-Begin)*.14),3,72);
    TArray<FVector2f> Points;Points.Reserve(Count+1);
    for(int i=0;i<=Count;i++)
    {
        const double T=FMath::DegreesToRadians(Begin+(End-Begin)*i/Count);
        Points.Emplace(Pt(X+R*FMath::Cos(T),Y+R*FMath::Sin(T)));
    }
    FSlateDrawElement::MakeLines(Out,Layer++,Geo.ToPaintGeometry(),Points,ESlateDrawEffect::None,Ink(Color,A),true,FMath::Max(.84f,Weight*FontScale));
}
void FShiftDraw::Line(const FString& S,double X,double Y,float Size,float A,double W,uint32 Tone,int Align,bool Bold)
{
    if(S.IsEmpty()||A<=.01f)return;
    const double Width=FMath::Min(W,Size*(S.Len()+1.5));
    Haze(X+(1-Align)*Width*.46,Y+Size*.75,Width*.67+44,Size*2.28,.57f*A,0x151423);
    Word(S,X,Y+1.72,Size,0x161222,Align,Bold,A*.88f,W);
    Word(S,X,Y,Size,Tone,Align,Bold,A,W);
}
void FShiftDraw::Cue(const FString& Symbol,double X,double Y,float R,bool Lit,float A)
{
    if(A<=.015f||X<=-R||Y<=-R||X>=1600.+R||Y>=900.+R)return;
    const double Radius=FMath::Clamp(double(R),6.,36.);
    Haze(X,Y,Radius*2.07,Radius*2.07,A*(Lit?.76f:.61f));
    if(Lit)Oval(X,Y,Radius,Radius,Chalk,A*.94f);
    Arc(X,Y,Radius,-90,270,Chalk,1.7f,A);
    if(Symbol==TEXT("_"))
    {
        const auto C=Lit?InkWash:Chalk;
        Rule(X-R*.58,Y+R*.22,X+R*.58,Y+R*.22,C,1.95f,A);
        for(float I:{-1.f,1.f})Rule(X+I*R*.58,Y-R*.14,X+I*R*.58,Y+R*.22,C,1.95f,A);
    }
    else if(Symbol==TEXT("+"))
    {
        const auto C=Lit?InkWash:Chalk;
        Rule(X-R*.47,Y,X-R*.14,Y+.29*R,C,2.4f,A);
        Rule(X-R*.14,Y+.29*R,X+.51*R,Y-.4*R,C,2.4f,A);
    }
    else if(Symbol==TEXT(">"))
    {
        const auto C=Lit?InkWash:Chalk;
        Rule(X-R*.13,Y-R*.36,X+R*.25,Y,C,2.2f,A);
        Rule(X-R*.13,Y+R*.36,X+R*.25,Y,C,2.2f,A);
    }
    else if(Symbol.IsEmpty())Oval(X,Y,R*.24,R*.24,Lit?InkWash:Chalk,A);
    else Word(Symbol,X,Y-R*.69,R, Lit?InkWash:Chalk,1,true,A,R*1.59);
}
bool FShiftDraw::Touch(int32 Id,const FString& Symbol,double X,double Y,double W,double H,bool Focus,bool On)
{
    const bool Hot=On&&Region(Id,X,Y,W,H);
    Cue(Symbol,X+.5*W,Y+.5*H,FMath::Clamp(float(H*.39),16.f,22.f),Hot||Focus,On?1.f:.43f);
    return Hot;
}
void FShiftDraw::ImageVoice()
{
    if(Game.Lines.IsEmpty()||!Game.Settings->Subtitles||Game.Memory()||Game.Current==EShift::Flight)return;
    auto& L=Game.Lines[0];
    const bool Dual=Game.Split();
    float Fade=FMath::Clamp(-L.Seconds*6.23f,0.f,1.f);
    if(L.Seconds>0)Fade=.7f;
    if(Game.Settings->Large&&Dual&&L.Body.Len()>18)
    {
        int K=L.Body.Len()/2;
        for(int i=FMath::Max(7,K-4);i<FMath::Min(L.Body.Len(),K+6);i++)
            if(FString(TEXT("，。？！…")).Contains(FString::Chr(L.Body[i]))){K=i+1;break;}
        Line(L.Body.Left(K),400,735,29,Fade,708);
        Line(L.Body.Mid(K),400,778,29,Fade,708);
    }
    else Line(L.Body,Dual?400:800,Dual?782:773,Game.Settings->Large?32:26,Fade,Dual?724:1314);
}

void FShiftDraw::QuietHud()
{
    auto& G=Game;
    const auto S=G.Current;
    const auto& R=G.R;
    if(G.WaitingBadge)
    {
        Touch(0,TEXT("E"),641,699,318,58);return;
    }
    if(G.Memory())return;
    ImageVoice();
    if(G.Cinematic()||S<EShift::Drawer||R.SceneAction>=0||R.RobotState==1||S>=EShift::Flight)return;
    const bool Seated=G.GetStage()==6, Dual=G.Split();
    const bool Assist=G.AskedForHelp();
    const bool Distant=G.FocusValid&&!G.FocusNear;
    const bool Saw=G.Lines.Num()&&G.Settings->Subtitles;
    const bool Warning=G.WatchVisible()&&(G.OpenEye||G.WatchSoon||G.Alarm>.02f);
    const bool Taking=Flag(G.Deploy,"RobotCarryBusy");
    if(Dual&&G.Danger>=0)
    {
        const float Risk=FMath::Clamp(G.Seen/(G.Tuning()->Notice*(G.Settings->Assist?1.8f:1.f)),0.f,1.f);
        Haze(1200,85,56,46,.54f);
        Eye(1200,85,22,.1f+.9f*Risk,0xffb47a);
        Arc(1200,85,30,-90,-90+360*Risk,0xffb47a,2.4f);
    }
    else if(Warning)
    {
        const double X=Dual?400:800;
        auto Color=G.OpenEye?0xffab83:0xffdb91;
        Haze(X,79,62,48,.55f);
        const float AlertAlpha=G.WatchSoon?.29f+.07f*FMath::Max(0,G.BeatIndex):1.f;
        Eye(X,79,22,AlertAlpha,Color,G.OpenEye);
        if(G.Alarm>.015f)Arc(X,79,29,-90,-90+360.*G.Alarm,Color,2.6f);
    }
    // With explicit help, replace the key legend instead of adding a second panel.
    if(Assist&&!Saw&&!G.Task().IsEmpty())
        Line(G.Task(),Dual?1200:800,792,G.Settings->Large?27:22,1,Dual?654:1140);
    const double R0=G.Settings->Large?23:19;
    auto KeyAt=[&](FVector Point,double U,double V,const TCHAR* Cap=TEXT("E"),bool Filled=false)
    {
        auto XY=Project(Point);
        if(XY.X<50||XY.X>1550||XY.Y<86||XY.Y>878)XY={U,V};
        else XY.Y-=39;
        Cue(Cap,XY.X,XY.Y,R0,Filled);
    };
    if(OfficeCounter::Reading(G))
    {
        if((S==EShift::Duty&&R.Work>0)||S==EShift::Rework)return;
        const int Phase=Number(G.Story,"DocumentPhase");
        const int Pick=OfficeCounter::Point(G,G.Pointer);
        if(Phase==1)
            KeyAt({635.,390.9,77.88},718,654,TEXT("E"),Pick==302);
        else if(Phase==5||(Phase==2&&G.GetWorld()->GetTimeSeconds()-Number(G.Story,"StampStartedAt")>.63))
            KeyAt({625.3,416.8,79.52},374,391,TEXT("E"),Pick==301);
        return;
    }
    if(Dual)
    {
        if(S==EShift::Archive)Cue(TEXT("E"),395,684,R0);
        else if(S==EShift::Lane&&G.Still>.01f)
            Arc(1200,660,15,-90,-90+360.*FMath::Clamp(G.Still/.5f,0.f,1.f),Chalk,2.6f);
        else if(S==EShift::Pilot&&R.Time>1.1f&&!G.Held.Num()&&R.Time<7.)
            Line(TEXT("W  A  S  D"),1200,708,20,.92f,305);
        return;
    }
    if(G.GetStage()==11){Cue(TEXT("E"),800,694,R0);return;}
    if(Seated)
    {
        if(Taking||G.UnsafeHand())return;
        if(S==EShift::Pocket&&!Flag(G.Deploy,"RobotCarried"))
            KeyAt(G.BotPos()+FVector(0,0,4)+G.EyeOffset(),800,682);
        else Cue(R.Booted&&(S==EShift::Pilot||S==EShift::Lane)?TEXT("F"):TEXT("E"),800,682,R0);
        return;
    }
    if(Taking)return;
    if(G.IsSignalAction()&&G.FocusId!=42)
    {
        if(G.FocusChange>0)return;
        bool NeedShift=S==EShift::Clearance&&((G.FocusId>=31&&G.FocusId<=33&&R.Inside)||
                            (G.FocusId>=34&&G.FocusId<=36&&!R.Inside));
        KeyAt(G.FocusWorld+G.EyeOffset(),800,677,NeedShift?TEXT("M"):TEXT("E"));
        return;
    }
    if(!Warning&&Distant&&G.PromptId>=0)
    {
        KeyAt(G.Attraction+G.EyeOffset(),800,681);
        return;
    }
    if(Distant&&G.Guiding&&!G.UnsafeHand())
    {
        auto Bird=Project(G.Attraction+G.EyeOffset());
        if((Bird.X<0||Bird.X>1600||Bird.Y<0||Bird.Y>900)&&G.StillHere>3.5f&&!Assist&&!Saw)
            Cue(TEXT("Q"),800,698,15,false,.74f);
    }
}
void FShiftDraw::QuietStudy()
{
    auto& G=Game;
    if(G.AskedForHelp()&&G.CueDelay>0&&!G.StudyTip.IsEmpty())
        Line(G.StudyTip,800,107,23,FMath::Min(1.f,G.CueDelay*4),1280);
}
