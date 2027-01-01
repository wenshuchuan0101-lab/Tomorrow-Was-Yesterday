#include "ShiftDirector.h"
#include "ShiftOffice.h"
#include "Components/AudioComponent.h"
#include "Kismet/GameplayStatics.h"
#include "Sound/SoundWave.h"
#include "Engine/Engine.h"
#include "Engine/World.h"
#include "Engine/GameViewportClient.h"
#include "GameFramework/GameUserSettings.h"
#include "GameFramework/PlayerController.h"
#include "Misc/PackageName.h"
#include "Misc/CommandLine.h"
#include "HAL/IConsoleManager.h"
#define Z(Lit) FString(TEXT(Lit))

namespace
{
const int32 Rates[]={30,60,90,120,0};
const FIntPoint Modes[]={FIntPoint::ZeroValue,{1280,720},{1600,900},{1920,1080},{2560,1440},{3840,2160}};
float& BusIndex(UShiftOptions* Config,int Row)
{
    switch(Row)
    {
        case 0:return Config->Master;
        case 1:return Config->Speech;
        case 2:return Config->Music;
        case 3:return Config->Ambience;
        default:return Config->Effects;
    }
}
bool& Access(UShiftOptions* Config,int Row)
{
    switch(Row)
    {
        case 0:return Config->Subtitles;
        case 1:return Config->DetailedHelp;
        case 2:return Config->Assist;
        case 3:return Config->Gentle;
        default:return Config->Large;
    }
}
}
FString AShiftDirector::GetSetting(int Row)const
{
    static const TCHAR* Fields[3][7]={
        {TEXT("画质预设"),TEXT("分辨率"),TEXT("窗口模式"),TEXT("最高帧率"),TEXT("步行视野"),TEXT("拖动灵敏度"),TEXT("步行呼吸感")},
        {TEXT("总音量"),TEXT("对白与通讯"),TEXT("音乐"),TEXT("环境"),TEXT("动作音效"),TEXT(""),TEXT("")},
        {TEXT("任务对话字幕"),TEXT("详细引导   F1"),TEXT("延长反应时间"),TEXT("减少闪烁"),TEXT("大字字幕"),TEXT(""),TEXT("")}
    };
    return Fields[FMath::Clamp(OptionTab,0,2)][FMath::Clamp(Row,0,6)];
}
FString AShiftDirector::GetOption(int Row)const
{
    static const TCHAR* Level[]={TEXT("低"),TEXT("中"),TEXT("高"),TEXT("极高")};
    static const TCHAR* Display[]={TEXT("窗口"),TEXT("无边框"),TEXT("全屏")};
    if(OptionTab==1)return FString::Printf(TEXT("%d %%"),FMath::RoundToInt(BusIndex(Settings,Row)*100.f));
    if(OptionTab==2)return Access(Settings,Row)?Z("开"):Z("关");
    if(Row==0)return Level[FMath::Clamp(Settings->Quality,0,3)];
    if(Row==1)
    {
        if(!Settings->Resolution||Settings->Display==1)return Z("桌面分辨率");
        auto M=Modes[FMath::Clamp(Settings->Resolution,1,5)];
        return FString::Printf(TEXT("%d × %d"),M.X,M.Y);
    }
    if(Row==2)return Display[FMath::Clamp(Settings->Display,0,2)];
    if(Row==3)return Rates[Settings->Framerate]?FString::FromInt(Rates[Settings->Framerate]):Z("不限");
    if(Row==4)return FString::Printf(TEXT("%.0f°"),Settings->Field);
    if(Row==5)return FString::Printf(TEXT("%.1f ×"),Settings->Sensitivity);
    return Settings->Bob?Z("开"):Z("关");
}
void AShiftDirector::ChangeSetting(int Row,int Inc)
{
    if(OptionTab==1 && Row>=0&&Row<5)
    {
        float& Vol=BusIndex(Settings,Row);
        Vol=FMath::Clamp(Vol+.1f*Inc,0.f,1.f);
        if(Row==1)Sound("Chime",.75f,ESoundBus::Dialogue);
        if(Row==4)Sound("Stamp",.68f);
    }
    if(OptionTab==2 && Row>=0&&Row<5)Access(Settings,Row)=!Access(Settings,Row);
    if(OptionTab==0)
    {
        switch(Row)
        {
            case 0: Settings->Quality=(Settings->Quality+4+Inc)%4;break;
            case 1:
                if(Settings->Display==1)Settings->Display=0;
                Settings->Resolution=(Settings->Resolution+6+Inc)%6;break;
            case 2:Settings->Display=(Settings->Display+3+Inc)%3;break;
            case 3:Settings->Framerate=(Settings->Framerate+5+Inc)%5;break;
            case 4:Settings->Field=FMath::Clamp(Settings->Field+5*Inc,65.f,110.f);break;
            case 5:Settings->Sensitivity=FMath::Clamp(Settings->Sensitivity+.1f*Inc,.3f,2.5f);break;
            case 6:Settings->Bob=!Settings->Bob;break;
        }
    }
    Settings->FirstRun=false;
    Cursor=Row;ApplySettings(false);
}
void AShiftDirector::ApplySettings(bool Graphics)
{
    if(!Settings)return;
    Settings->Framerate=FMath::Clamp(Settings->Framerate,0,4);
    Settings->Resolution=FMath::Clamp(Settings->Resolution,0,5);
    Settings->Quality=FMath::Clamp(Settings->Quality,0,3);
    if(!Settings->FirstRun)
    {
        UGameplayStatics::SaveGameToSlot(Settings,SettingKey,0);
        if(auto* G=GEngine->GetGameUserSettings())
        {
            // Never alter the editor window or the user's saved editor quality.
            if(GetWorld()->WorldType!=EWorldType::PIE && (!IsTest||FParse::Param(FCommandLine::Get(),TEXT("StoryVideoTest"))) && Graphics)
            {
                auto P=Modes[Settings->Resolution];
                if(P==FIntPoint::ZeroValue||Settings->Display==1)P=G->GetDesktopResolution();
                if(P.X>0&&P.Y>0)G->SetScreenResolution(P);
                G->SetFullscreenMode(Settings->Display==1?EWindowMode::WindowedFullscreen:Settings->Display==2?EWindowMode::Fullscreen:EWindowMode::Windowed);
                G->SetFrameRateLimit(Rates[Settings->Framerate]);
                G->SetOverallScalabilityLevel(Settings->Quality);
                G->ApplySettings(false);G->ConfirmVideoMode();G->SaveSettings();
            }
            else if(Graphics && GetWorld()->WorldType==EWorldType::PIE)
            {
                Explain(Z("已记住。窗口、帧率和画质在独立游戏中应用。"),4.f);
            }
        }
    }
}
float AShiftDirector::GainFor(ESoundBus Bus)const
{
    if(!Settings)return 0;
    return Settings->Master*(Bus==ESoundBus::Dialogue?Settings->Speech:Bus==ESoundBus::Ambient?Settings->Ambience:Bus==ESoundBus::Music?Settings->Music:Settings->Effects);
}
namespace
{
USoundWave* AudioFor(AShiftDirector* D,FName Id)
{
    if(Id.IsNone())return nullptr;
    if(auto* A=D->Waves.Find(Id))return A->Get();
    FString Key=Id.ToString();
    FString P=TEXT("/Game/NightShift/Audio/SW_")+Key;
    if(!FPackageName::DoesPackageExist(P)){D->Waves.Add(Id,nullptr);return nullptr;}
    auto* W=LoadObject<USoundWave>(nullptr,*(P+TEXT(".SW_")+Key));
    D->Waves.Add(Id,W);return W;
}
}
void AShiftDirector::Sound(FName Cue,float Gain,ESoundBus Bus,float Pitch)
{
    // A motor bed must never be spawned as a looping one-shot.
    if(Cue=="Servo")Cue="Relay";
    USoundWave* W=AudioFor(this,Cue);
    if(!W && Bus==ESoundBus::Dialogue)
    {
        // Per-line files override the radio tick. The script is complete even
        // when a recording is absent. No generated voice or unlicensed tracks.
        W=AudioFor(this,"Click");Pitch=1.24f;Gain=.17f;
    }
    if(!W||GainFor(Bus)<=.0001f)return;
    if(UAudioComponent* C=UGameplayStatics::SpawnSound2D(this,W,Gain*GainFor(Bus),Pitch,0,nullptr,false,true))
    {
        C->bIsUISound=true;
        if(W->bLooping)C->FadeOut(.54f,0);
        OneShots.Add(C);
    }
}
void AShiftDirector::Bed(FName Slot,FName Cue,float Gain,ESoundBus Bus)
{
    auto* C=Loops.FindRef(Slot).Get();
    if(!IsValid(C))C=nullptr;
    if(!C && !Cue.IsNone())
    {
        auto* W=AudioFor(this,Cue);if(!W)return;
        C=UGameplayStatics::CreateSound2D(this,W,FMath::Max(.001f,Gain*GainFor(Bus)),1,0,nullptr,false,false);
        if(!C)return;
        C->bIsUISound=true;Loops.Add(Slot,C);Buses.Add(Slot,Bus);C->Play();
    }
    if(!C)return;
    auto* Desired=AudioFor(this,Cue);
    if(Desired!=C->Sound)
    {
        if(Desired){C->Stop();C->SetSound(Desired);C->Play();Buses.Add(Slot,Bus);}
        else{C->FadeOut(.65f,0);C->bAutoDestroy=true;Loops.Remove(Slot);Buses.Remove(Slot);return;}
    }
    C->SetVolumeMultiplier(Gain*GainFor(Bus));
}
void AShiftDirector::UpdateAudio(float Delta)
{
    if(UIClock<.1f)return;
    if(OneShots.Num()>15) OneShots.RemoveAll([](const TObjectPtr<UAudioComponent>& A){return !IsValid(A)||!A->IsPlaying();});
    const bool Home=Page==EPage::Main||((Page==EPage::Chapters||Page==EPage::Options)&&Parent==EPage::Main);
    const bool Inner=R.Inside || Split() || (Current==EShift::TakeWing&&R.Sketch.Threads<3);
    const bool Gone=Current>=EShift::Flight;
    const bool MusicMemory=Memory()||Current==EShift::Envelope;
    float Quiet=Page==EPage::Pause?.25f:1.f;
    FName Track=Home?"Glass":Gone?"Feather":Inner?"Pulse":MusicMemory?"Glass":"";
    Bed("Music",Track,Quiet*(Home?.66f:Gone?.82f:Inner?.53f:.36f),ESoundBus::Music);
    const bool Coast=Current==EShift::Envelope&&!Home;
    Bed("Air",Gone||Coast?"Sea":"Office",Quiet*(Gone?.39f:Coast?.27f:Inner?.32f:.88f),ESoundBus::Ambient);
    Bed("Morning",Coast?"Rail":"",Quiet*(R.Part==0?.63f:R.Part==1?.49f:.38f),ESoundBus::Ambient);
    Bed("Heart",Inner&&!Gone?"PulseFX":"",Quiet*.37f,ESoundBus::Ambient);
    bool Rolling=(Split()||R.Study.Id=="Attention") && Page==EPage::Play && R.Holder<0 && ((Split()&&OfficeBP::Flat(LastBot,BotPos())>.02) || Held.Contains(EKeys::W)||Held.Contains(EKeys::S)||Held.Contains(EKeys::A)||Held.Contains(EKeys::D));
    Bed("Motor",Rolling?"Servo":"",.22f*Quiet,ESoundBus::FX);
    bool Type=!Home&&!Gone&&!Memory()&&Current>=EShift::Drawer && FMath::Fmod(Clock,9.f)<6.7f;
    Bed("Work",Type?"Keys":"",Quiet*(Split()?.39f:.51f),ESoundBus::Ambient);
    if(!Home&&Current==EShift::Interview)
    {
        if(R.Time>1.3f&&!R.Has("Clip")){R.Flags.Add("Clip");Sound("Latch",.31f);}
        if(R.Time>8.6f&&!R.Has("Lever")){R.Flags.Add("Lever");Sound("Drawer",.43f);}
    }
}
#undef Z

#include "Sound/SoundAttenuation.h"
void AShiftDirector::CallSound(FName Id,FVector At,float Strength,float Pitch)
{
    if(GainFor(ESoundBus::FX)<.001f)return;
    if(USoundWave* W=AudioFor(this,Id);W&&!W->bLooping)
    {
        USoundAttenuation* Style=NewObject<USoundAttenuation>(this);
        auto& Model=Style->Attenuation;
        Model.bAttenuate=true;Model.bSpatialize=true;
        Model.AttenuationShape=EAttenuationShape::Sphere;
        Model.AttenuationShapeExtents=FVector(93,0,0);
        Model.FalloffDistance=884;
        auto* Voice=UGameplayStatics::SpawnSoundAtLocation(this,W,At,FRotator::ZeroRotator,Strength*GainFor(ESoundBus::FX),Pitch,0.f,Style);
        if(Voice)OneShots.Add(Voice);
    }
}
