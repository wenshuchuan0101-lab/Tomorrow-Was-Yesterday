#include "ShiftDirector.h"
#include "ShiftOffice.h"
#include "ShiftScenery.h"
#include "ShiftPuzzle.h"
#include "ShiftForms.h"
#include "Camera/CameraActor.h"
#include "GameFramework/PlayerController.h"
#include "Kismet/GameplayStatics.h"
#include "Camera/PlayerCameraManager.h"
using namespace OfficeBP;
#define Z(L) FString(TEXT(L))


void AShiftDirector::EndBeat(float Dt)
{
    float T=R.Time;
    if(Current==EShift::Recognition)
    {
        // Follow the little bird across a row of identical work orders. The
        // receipts open first at the centre. When the counter opens she is there.
        const float Approach=Smooth(T/2.23f),Rise=Smooth((T-2.12f)/2.97f);
        FVector Pos=FMath::Lerp(FVector(-317,181,151),FVector(-407,216,129),Approach);
        FVector Focus=FMath::Lerp(FVector(-409,275,86),FVector(-439,264,80),Approach);
        Pos=FMath::Lerp(Pos,FVector(-442,214,113),Rise);
        Focus=FMath::Lerp(Focus,FVector(-448,367,111),Smooth((T-2.31f)/1.68f));
        float LensFov=FMath::Lerp(57.f,39.f,Approach)+8*Smooth((T-2.68f)/.91f)*(1-Smooth((T-4.f)/1.71f));
        const float Recognition=Smooth((T-4.27f)/6.27f);
        Pos=FMath::Lerp(Pos,FVector(-462,232,119),Recognition);
        LensFov-=5*Recognition;
        float Lift=Smooth((T-10.80f)/2.43f);
        Pos=FMath::Lerp(Pos,FVector(-393,175,204),Lift);
        Focus=FMath::Lerp(Focus,FVector(-444,448,212),Lift);
        LensFov=FMath::Lerp(LensFov,67.f,Lift);
        // Show the pulled wrist and the company's stamp on the same axis.
        if(T>13.52f)
        {
            float Detail=Smooth((T-13.52f)/1.34f),Pull=Smooth((T-15.27f)/2.28f);
            Pos=FMath::Lerp(FVector(-455,249,125),FVector(-450,245,117),Detail);
            Focus=FMath::Lerp(FVector(-421,307,90),FVector(-416,291,84),Detail);
            LensFov=FMath::Lerp(66.f,61.f,Detail);
            Pos=FMath::Lerp(Pos,FVector(-333,52,175),Pull);
            Focus=FMath::Lerp(Focus,FVector(-471,410,171),Pull);
            LensFov=FMath::Lerp(LensFov,72.f,Pull);
        }
        SetCam(Pos+EyeOffset(),(Focus-Pos).Rotation(),LensFov);
        if(T>4.8f&&R.Part==0){R.Part=1;Say(Z("我"),Z("那张车票……姐？"),3.5f);}
        if(T>8.7f&&R.Part==1){R.Part=2;Say(Z("林遥"),Z("我来吧。你先回家。"),3.5f);}
        if(T>12.58f&&R.Part==2)
        {
            R.Part=3;Sound("Press",.66f,ESoundBus::FX,.86f);
            Say(Z("我"),Z("她的手在往回缩。那根线，逼她按了下去。"),4.8f);
        }
        if(T>17.62f){ReturnView();Shift(EShift::Blind);}
    }
    if(Current==EShift::Answer&&R.Has("Disengaging"))
    {
        float Fall=Smooth((T-.97f)/3.27f);
        auto Start=FVector(-405,168,207),End=FVector(-484,199,127);
        auto Pos=FMath::Lerp(Start,End,Fall),Look=FMath::Lerp(FVector(-447,462,212),FVector(-447,369,110),Fall);
        SetCam(Pos+EyeOffset(),(Look-Pos).Rotation(),FMath::Lerp(68.f,42.f,Fall));
        if(T>4.52f)
        {
            R.Flags.Remove("Disengaging");
            HitFX=3.3f;
            ClueText("Released").Split(TEXT("|"),&Note,nullptr);
            PC->ResetIgnoreMoveInput();PC->ResetIgnoreLookInput();
            ReturnView();Open(EPage::Play);
            Say(Z("林遥"),Z("请签……我……我可以不签吗？"),5.f);
            ProvideTargets();Store();
        }
        return;
    }
    if(Current==EShift::Flight||Current==EShift::Credits)
    {
        if(Current==EShift::Flight && T>2.4f && !R.Has("Gust")){R.Flags.Add("Gust");Sound("Wing");}
        if(Current==EShift::Flight && T>4.3f && !R.Has("Freedom")){R.Flags.Add("Freedom");Sound("Wing",.75f);}
        if(Current==EShift::Flight && T>31.888f)Shift(EShift::Credits);
        else if(Current==EShift::Credits && T>19.8f)Finish();
    }
}
void AShiftDirector::Finish()
{
    if(ExitPending)return;
    R.Finished=true;Save->Won=true;Store(false);PrintDebug(TEXT("RollComplete"));LeaveForMenu();
}
#undef Z
