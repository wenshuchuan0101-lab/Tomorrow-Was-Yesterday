#include "ShiftPieces.h"
#include "ShiftPaths.h"
#include "Camera/CameraActor.h"
#include "Camera/CameraComponent.h"
using namespace OfficeSet;
using namespace OfficePaths;
namespace
{
struct FocusShot
{
    FVector Eye;
    FVector Point;
    float Span;
    float Field;
};
FocusShot Framing(int Id)
{
    switch(Id)
    {
        case 1: return {{698,514,91},{655,530,47},2.62f,43.f};
        case 3: return {{318,371,113},{291,401,78},2.02f,39.f};
        case 6: return {{-59,586,143},{-122,642,102},2.22f,49.f};
        case 11:return {{-20,149,158},{-117,95,156},2.17f,60.f};
        case 12:return {{177,661,143},{222,556,110},3.01f,56.f};
        case 13:return {{48,-451,145},{-4,-572,134},3.28f,56.f};
        case 14:return {{754,359,123},{684,459,76},2.53f,53.f};
        case 15:return {{-45,581,151},{-112,641,114},2.22f,47.f};
        case 16:return {{310,208,124},{264,145,89},2.60f,49.f};
        case 17:return {{708,383,132},{615,404,92},2.74f,46.f};
        case 23:return {{-646,303,141},{-746,360,124},3.22f,58.f};
        case 43:return {{-244,-255,127},{-303,-310,90},1.83f,48.f};
        case 44:return {{244,258,110},{171,226,52},1.78f,46.f};
        case 45:return {{231,263,110},{167,226,35},1.34f,44.f};
        default:return {{669,428,120},{625,402,78},2.36f,57.f};
    }
}
}
void AShiftDirector::TouchObject(int Which)
{
    if(R.SceneAction>=0||!PC||!PC->PlayerCameraManager||Current>=EShift::Flight||Memory())return;
    R.SceneAction=Which;R.ActionT=0;R.Phase=0;
    R.LastCover=Here();
    RestView=PC->PlayerCameraManager->GetCameraLocation()-EyeOffset();
    RestHeading=PC->PlayerCameraManager->GetCameraRotation();
    StopWalking();PC->SetIgnoreMoveInput(true);PC->SetIgnoreLookInput(true);
    Hush();ResetFocus();
    if(Which==1)Sound("Paper",.45f);
    if(Which==11)Sound("Relay",.43f);
    if(Which==12)Sound("Gulp",.62f);
    if(Which==14||Which==43)Sound("Latch",.67f);
    if(Which==23||Which==13)Sound("Press",.5f);
    if(Which==3||Which==6||Which==15||Which==16||Which==17)Sound("Paper",.55f);
    if(Which==44||Which==45)Sound("Tumbler",.48f);
    // Store at the interaction boundary. Resume reconstructs the object,
    // without granting its item until the player has seen the handoff.
    Store();
}
void AShiftDirector::TouchTime(float Dt)
{
    const int Act=R.SceneAction;
    if(Act<0)return;
    const FocusShot Shot=Framing(Act);
    float Old=R.ActionT;
    if(RestView.IsNearlyZero()&&PC&&PC->PlayerCameraManager)
    {
        RestView=PC->PlayerCameraManager->GetCameraLocation()-EyeOffset();
        RestHeading=PC->PlayerCameraManager->GetCameraRotation();
    }
    R.ActionT+=Dt;
    const float T=R.ActionT;
    auto Beat=[&](float N){return Old<N&&T>=N;};
    R.Phase=FMath::Max(0.f,T-.4f);
    if(Act==13||Act==23)R.Phase=FMath::Max(-.45f,T-.49f);
    if((Act==12||Act==3||Act==17||Act==67)&&Beat(1.24f))Sound("Stamp",.6f);
    if(Act==12&&Beat(2.23f))Sound("Paper",.57f);
    if(Act==14&&Beat(1.41f))Sound("Snap",.71f);
    if((Act==1||Act==15||Act==16)&&Beat(.89f))Sound("Paper",.52f);
    float Into=InOut(T,0,.61f,Shot.Span-.46f,Shot.Span);
    auto NewAngle=(Shot.Point-Shot.Eye).Rotation();
    if(Settings->Gentle)Into=InOut(T,0,.48f,Shot.Span-.4f,Shot.Span);
    if(Act!=67&&RestView.Size()>0.)
    {
        V P=FMath::Lerp(RestView,Shot.Eye,double(Into));
        const auto Rot0=FQuat::Slerp(RestHeading.Quaternion(),NewAngle.Quaternion(),Into).Rotator();
        SetCam(P+EyeOffset(),Rot0,FMath::Lerp(Settings->Field,Shot.Field,Into));
    }
    if(T<Shot.Span)return;
    R.SceneAction=-1;R.ActionT=R.Phase=0;RestView=V::ZeroVector;
    PC->ResetIgnoreMoveInput();PC->ResetIgnoreLookInput();
    if(Act!=67)ReturnView();
    ResetFocus();R.Exposure=0;R.ClockEye=0;OpenEye=WatchSoon=false;
    switch(Act)
    {
        case 1:R.Flags.AddUnique("Folded");Claim("Initial");Shift(EShift::Chair);break;
        case 3:R.Flags.AddUnique("Proof");Claim("Carbon");Shift(EShift::Rework);break;
        case 6:Claim("Shelves");Shift(EShift::Dispatch);break;
        case 11:Shift(EShift::Mouth);break;
        case 12:Shift(EShift::Duct);break;
        case 13:R.Flags.AddUnique("Printed");Claim("Slip");Shift(EShift::Bands);break;
        case 14:Shift(EShift::BreakRoom);break;
        case 15:Claim("Loose");Shift(EShift::Index);break;
        case 16:SetInnerPerception(false);Shift(EShift::Clearance);break;
        case 17:
            R.Flags.AddUnique("BothPresent");R.Flags.AddUnique("Developed");Claim("Developed");
            Shift(EShift::Door);break;
        case 23:Shift(EShift::Untie);break;
        case 43:R.Flags.AddUnique("ClipKey");R.Recover=1;break;
        case 44:R.Flags.AddUnique("FusePulled");R.Recover=2;break;
        case 45:R.Flags.AddUnique("BagLifted");break;
        case 67:Shift(EShift::Pocket);break;
    }
    ProvideTargets();RequestSave(.07f);
}

void AShiftDirector::RecoveryTargets()
{
    if(R.Holder<0||R.Holder>2||R.RobotState!=2)return;
    auto Target=[&](V P,int Code,const TCHAR* What,double Range)
    {Targets.Emplace(P,What,Range,Code,false);};
    if(R.Holder==1&&!R.Has("ClipKey"))
        Target({-264,-266,105},43,TEXT("松开清洁车的搭扣"),114);
    else if(R.Holder==2&&!R.Has("FusePulled"))
        Target({241,210,79},44,TEXT("拔掉碎纸机的插头"),126);
    else if(R.Holder==2&&!R.Has("BagLifted")&&!R.Has("Overflow"))
        Target({165,224,48},45,TEXT("提起满袋的碎纸"),97);
    else Target(DisplaySpot[R.Holder],30,TEXT("接回小车"),119);
}
void AShiftDirector::RescueAction(int Which)
{
    if(R.Holder<0||R.RobotState!=2||!Targets.ContainsByPredicate([&](auto& T){return T.Id==Which&&InRange(T);}))return;
    if(Which==30)
    {
        if(R.Holder==0&&!OfficePaths::WindowSeat(R.RescueTime)&&!Settings->Assist)
        {
            Sound("Click",.28f);return;
        }
        Alert=0;ReturnBot();ResetFocus();return;
    }
    TouchObject(Which);
}
