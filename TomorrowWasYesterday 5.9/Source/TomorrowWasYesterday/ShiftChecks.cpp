#include "ShiftDirector.h"
#if !UE_BUILD_SHIPPING
#include "ShiftPieces.h"
#include "Framework/Application/SlateApplication.h"
#include "Widgets/SViewport.h"
#include "AudioDevice.h"
#include "ShiftPuzzle.h"
#include "Engine/LevelStreaming.h"
#include "LevelSequencePlayer.h"
#include "JsonObjectConverter.h"
#include "Kismet/GameplayStatics.h"
#include "Misc/CommandLine.h"
#include "Misc/FileHelper.h"
#include "Misc/Paths.h"
#include "Components/AudioComponent.h"
#include "Engine/GameViewportClient.h"
#include "Engine/Engine.h"
#include "GameFramework/GameUserSettings.h"
#include "GenericPlatform/GenericPlatformInputDeviceMapper.h"
#include "InputKeyEventArgs.h"
#include "UnrealClient.h"
#include "ImageUtils.h"
#include "HAL/FileManager.h"
#include "ProfilingDebugging/CsvProfiler.h"
#if PLATFORM_WINDOWS
#include "Windows/WindowsHWrapper.h"
#endif
using namespace OfficeSet;
// Local development builds only. Test plots never write game flags. Playback
// feeds a whitelist of genuine press / release events to the player controller,
// with no arbitrary console input, warps, level changes or saves. Disabled
// unless both -StoryQA and -StoryTake are explicitly present. Not linked in shipping.
namespace
{
// Opt-in local profiling avoids file-system waits in frame-time traces.
// Reuse exactly the same validated controller input as the file relay.
struct FLocalTakeBuffer
{
    bool Requested=false;
    FString Pointer;
#if PLATFORM_WINDOWS
    static constexpr int32 Capacity=262144;
    HANDLE Mapping=nullptr,Ready=nullptr,Reply=nullptr;
    uint8* View=nullptr;
    FLocalTakeBuffer()
    {
        FString Token;
        if(!FParse::Param(FCommandLine::Get(),TEXT("StoryRelay")) ||
           !FParse::Value(FCommandLine::Get(),TEXT("-StoryBuffer="),Token))return;
        Requested=true;
        FGuid Session;
        if(!FGuid::ParseExact(Token,EGuidFormats::Digits,Session))return;
        const FString Name=TEXT("Local\\InternView_")+Session.ToString(EGuidFormats::Digits);
        Mapping=::OpenFileMappingW(FILE_MAP_WRITE|FILE_MAP_READ,false,*Name);
        Ready=::OpenEventW(EVENT_MODIFY_STATE,false,*(Name+TEXT("_Frame")));
        Reply=::OpenEventW(SYNCHRONIZE,false,*(Name+TEXT("_Reply")));
        if(Mapping&&Ready&&Reply)View=static_cast<uint8*>(::MapViewOfFile(Mapping,FILE_MAP_WRITE|FILE_MAP_READ,0,0,Capacity));
    }
    ~FLocalTakeBuffer()
    {
        if(View)::UnmapViewOfFile(View);
        if(Mapping)::CloseHandle(Mapping);
        if(Ready)::CloseHandle(Ready);
        if(Reply)::CloseHandle(Reply);
    }
#endif
    bool Exchange(const FString& Snapshot,FString& Command)
    {
#if PLATFORM_WINDOWS
        if(!View)return false;
        FTCHARToUTF8 Bytes(*Snapshot);
        const int32 Count=Bytes.Length();
        if(Count<1||Count>Capacity-4)return false;
        FMemory::Memcpy(View,&Count,4);
        FMemory::Memcpy(View+4,Bytes.Get(),Count);
        if(!::SetEvent(Ready)||::WaitForSingleObject(Reply,14000)!=WAIT_OBJECT_0)return false;
        int32 Received=0;
        FMemory::Memcpy(&Received,View,4);
        if(Received<1||Received>1024)return false;
        const FUTF8ToTCHAR Input(reinterpret_cast<const ANSICHAR*>(View+4),Received);
        Command=FString(Input.Length(),Input.Get());
        return true;
#else
        return false;
#endif
    }
};
FLocalTakeBuffer& LocalTake(){static FLocalTakeBuffer Instance;return Instance;}
struct FShiftTake
{
    TMap<int32,TArray<FString>> Events;
    int32 Frame=0,Final=0;
    bool Rolling=false,Completed=false;
    double Last=0;
    const FString Home=FPaths::ProjectSavedDir()/TEXT("Review");
    FShiftTake()
    {
        TArray<FString> Lines;
        FFileHelper::LoadFileToStringArray(Lines,*(Home/TEXT("Keyboard.txt")));
        for(auto Line:Lines)
        {
            FString Id,Event;
            if(!Line.TrimStartAndEnd().Split(TEXT(" "),&Id,&Event))continue;
            int N=FCString::Atoi(*Id);if(N<=0||N>180000)continue;
            Events.FindOrAdd(N).Add(Event.TrimStartAndEnd());
            Final=FMath::Max(Final,N);
        }
        IFileManager::Get().MakeDirectory(*(Home/TEXT("Pictures")),true);
        UE_LOG(LogTemp,Display,TEXT("Keyboard QA | %d frames"),Final);
    }
    // A local controller can wait for a particular animation cue rather than
    // assuming level streaming took a fixed number of frames. Opt-in, only
    // available for a test slot, and still uses the input whitelist below.
    // Export the local game submix only, with one offline audio tick per
    // frame. This never captures a microphone or another application.
    void Mix(APlayerController* Controller,bool Start)
    {
        if(!FParse::Param(FCommandLine::Get(),TEXT("DeterministicAudio"))||
           !FParse::Param(FCommandLine::Get(),TEXT("StoryMix")))return;
        if(FAudioDevice* Audio=Controller->GetWorld()->GetAudioDeviceRaw())
        {
            if(!Audio->IsNonRealtime())return;
            if(Start){Audio->StartRecording(nullptr,510.f);return;}
            float Channels=0,Frequency=0;
            auto& PCM=Audio->StopRecording(nullptr,Channels,Frequency);
            const int64 Bytes=int64(PCM.Num())*sizeof(float);
            if(Bytes>0&&Frequency>0&&Channels>0)
            {
                auto Data=TArrayView64<const uint8>(reinterpret_cast<const uint8*>(PCM.GetData()),Bytes);
                if(FFileHelper::SaveArrayToFile(Data,*(Home/TEXT("Mix.f32le"))))
                {
                    UE_LOG(LogTemp,Display,TEXT("StoryMix %d %d %d %d"),int32(Frequency),int32(Channels),int32(PCM.Num()),Frame);
                }
            }
        }
    }
    bool ReadKeys(APlayerController* Controller,TSharedRef<FJsonObject> State)
    {
        FString Response;
        FJsonSerializer::Serialize(State,TJsonWriterFactory<TCHAR,TCondensedJsonPrintPolicy<TCHAR>>::Create(&Response));
        FString Active=Home/TEXT("Live.json");
        const bool Buffered=LocalTake().Requested;
        bool Published=Buffered;
        for(int i=0;i<120&&!Published;++i)
        {
            Published=FFileHelper::SaveStringToFile(Response,*Active,FFileHelper::EEncodingOptions::ForceUTF8WithoutBOM);
            if(!Published)FPlatformProcess::SleepNoStats(.001f);
        }
        if(!Published){UE_LOG(LogTemp,Error,TEXT("StoryRelay: failed to publish frame %d"),Frame);return false;}
        double Start=FPlatformTime::Seconds();
        const FString Path=Home/TEXT("Relay.txt");
        while(FPlatformTime::Seconds()-Start<14.)
        {
            FString Cmd,Id,List;
            const bool Gate=Buffered?LocalTake().Exchange(Response,Cmd):(FPaths::FileExists(Path)&&FFileHelper::LoadFileToString(Cmd,*Path));
            if(Gate&&Cmd.Split(TEXT(" "),&Id,&List)
                && FCString::Atoi(*Id)==Frame&&List.EndsWith(TEXT(" !")))
            {
                TArray<FString> Signals;
                List.ParseIntoArrayWS(Signals);
                for(const auto& Value:Signals)
                {
                    if(Value==TEXT("end"))return false;
                    if(Value.StartsWith(TEXT("aim=")))
                    {
                        FString A,B;
                        if(Value.Mid(4).Split(TEXT(","),&A,&B))
                        {
                            double Pitch=FCString::Atod(*A),Yaw=FCString::Atod(*B);
                            if(FMath::IsFinite(Pitch)&&FMath::IsFinite(Yaw)&&FMath::Abs(Pitch)<=88&&FMath::Abs(Yaw)<721)
                                Controller->SetControlRotation(FRotator(Pitch,Yaw,0));
                        }
                    }
                    else if(Buffered&&Value.StartsWith(TEXT("ptr="))&&Value.Len()<64)
                    {
                        LocalTake().Pointer=Id+TEXT(" ")+Value.Mid(4).Replace(TEXT(","),TEXT(" "));
                    }
                    else if(Value.Len()<20&&Value!=TEXT("!"))Events.FindOrAdd(Frame).Add(Value);
                }
                return true;
            }
            if(Buffered)break;
            FPlatformProcess::SleepNoStats(.0002f);
        }
        UE_LOG(LogTemp,Warning,TEXT("Story Relay | timed out waiting at frame %d"),Frame);
        return false;
    }
    void Pump(APlayerController* Controller,TSharedRef<FJsonObject> State)
    {
        if(Completed)return;
        ++Frame;
        if(Frame==1)Mix(Controller,true);
        if(FParse::Param(FCommandLine::Get(),TEXT("StoryMix")))
        {
            if(auto* Audio=Controller->GetWorld()->GetAudioDeviceRaw())
                State->SetNumberField(TEXT("mixTime"),Audio->GetAudioTime());
        }
        CSV_CUSTOM_STAT_GLOBAL(OfficeInputFrame,Frame,ECsvCustomStatOp::Set);
        double Now=FPlatformTime::Seconds();
        State->SetNumberField(TEXT("monitorFrame"),Frame);
        State->SetNumberField(TEXT("ms"),Last>0?(Now-Last)*1000:0);
        Last=Now;
        const bool Relay=FParse::Param(FCommandLine::Get(),TEXT("StoryRelay"));
        if(Relay)
        {
            CSV_SCOPED_TIMING_STAT_EXCLUSIVE(OfficeExternalInputWait);
            Final=ReadKeys(Controller,State)?180000:Frame-45;
        }
        if(Frame>Final+10)
        {
            Completed=true;
            Mix(Controller,false);
            if(Controller->GetWorld()->WorldType==EWorldType::PIE)
                FFileHelper::SaveStringToFile(TEXT("done"),*(Home/TEXT("Take.finished")));
            else FPlatformMisc::RequestExit(false,TEXT("End of local keyboard test"));
            return;
        }
        bool Shot=false;
        if(auto* EventsNow=Events.Find(Frame)) for(auto& Key:*EventsNow)
        {
            if(Key==TEXT("snap"))Shot=true;
            else if(Key==TEXT("record"))Rolling=true;
            else if(Key==TEXT("cut"))Rolling=false;
            else
            {
                bool Down=Key.StartsWith(TEXT("+"));
                if(!Down&&!Key.StartsWith(TEXT("-")))continue;
                for(FKey Button:{EKeys::One,EKeys::Two,EKeys::Three,EKeys::Four,EKeys::Five,EKeys::Six,EKeys::Seven,EKeys::Eight,
                    EKeys::A,EKeys::D,EKeys::S,EKeys::W,EKeys::J,EKeys::M,EKeys::P,EKeys::E,EKeys::R,EKeys::Tab,EKeys::F1,EKeys::Enter,
                    EKeys::SpaceBar,EKeys::Right,EKeys::Left,EKeys::Down,EKeys::Up,EKeys::Q,EKeys::X,EKeys::LeftShift,EKeys::Escape})
                {
                    if(Button.ToString()!=Key.Mid(1))continue;
                    auto Input=IPlatformInputDeviceMapper::Get().GetDefaultInputDevice();
                    Controller->InputKey(FInputKeyEventArgs(Controller->GetWorld()->GetGameViewport()->Viewport,Input,Button,
                        Down?IE_Pressed:IE_Released,Down?1.f:0.f,false,FPlatformTime::Cycles64()));
                    break;
                }
            }
        }
        if(Relay)Events.Remove(Frame);
        State->SetBoolField(TEXT("sample"),Shot||Rolling);
        if(Shot||Rolling)
        {
            FString Name=FString::Printf(TEXT("Pictures/view%06d.png"),Frame);
            if(Controller->GetWorld()->WorldType==EWorldType::PIE)
            {
                // Read only the game widget here. A raw scene texture will
                // omit the composited drawing feed, journal and title.
                const auto Widget=Controller->GetWorld()->GetGameViewport()->GetGameViewportWidget();
                FIntVector PixelsXY(0,0,0);
                TArray<FColor> Pixels;
                if(Widget.IsValid()&&FSlateApplication::IsInitialized()&&
                    FSlateApplication::Get().TakeScreenshot(Widget.ToSharedRef(),Pixels,PixelsXY)&&
                    Pixels.Num()==PixelsXY.X*PixelsXY.Y)
                {
                    for(auto& Pixel:Pixels)Pixel.A=255;
                    TArray64<uint8> Bytes;
                    FImageUtils::PNGCompressImageArray(PixelsXY.X,PixelsXY.Y,Pixels,Bytes);
                    FFileHelper::SaveArrayToFile(Bytes,*(Home/Name));
                }
                return;
            }
            FScreenshotRequest::RequestScreenshot(FPaths::ConvertRelativePathToFull(Home/Name),true,false);
        }
    }
};
}
// Read-only test telemetry. Dev QA uses different save slots.
void AShiftDirector::QaTick()
{
    if(!IsTest||!IsValid(PC))return;
    // In PIE the global Shot command may capture the editor viewport when a
    // scene capture invalidates it. Read this player's previous frame directly
    // for consecutive-frame tests around cuts. Files stay under Saved/Review.
    if(FParse::Param(FCommandLine::Get(),TEXT("StoryGlass")))
    {
        const FString Dir=FPaths::ProjectSavedDir()/TEXT("Review/Direct");
        FString Line;
        if(FFileHelper::LoadFileToString(Line,*(Dir/TEXT("Frame.txt"))))
        {
            static int Last=-1;
            int FrameNumber=FCString::Atoi(*Line);
            UGameViewportClient* Client=PC->GetWorld()->GetGameViewport();
            if(FrameNumber>0&&FrameNumber<1000000&&FrameNumber!=Last&&Client&&Client->Viewport)
            {
                FViewport* Screen=Client->Viewport;
                FIntPoint Size=Screen->GetSizeXY();
                TArray<FColor> Pixels;
                if(Screen->ReadPixels(Pixels)&&Pixels.Num()==Size.X*Size.Y&&Pixels.Num())
                {
                    for(FColor& C:Pixels)C.A=255;
                    TArray64<uint8> Bytes;
                    FImageUtils::PNGCompressImageArray(Size.X,Size.Y,Pixels,Bytes);
                    FFileHelper::SaveArrayToFile(Bytes,*(Dir/FString::Printf(TEXT("view%03d.png"),FrameNumber)));
                    Last=FrameNumber;
                }
            }
        }
    }
    // Offscreen PIE has no OS mouse. Exercise the same widget event path using
    // its live geometry, without moving focus or the user's hardware cursor.
    if(Overlay&&FParse::Param(FCommandLine::Get(),TEXT("StoryPointer")))
    {
        FString Path=FPaths::ProjectSavedDir()/TEXT("Review/Pointer.txt");
        const bool Buffered=LocalTake().Requested;
        if(Buffered?!LocalTake().Pointer.IsEmpty():FPaths::FileExists(Path))
        {
            FString Command=MoveTemp(LocalTake().Pointer);
            if(Buffered||FFileHelper::LoadFileToString(Command,*Path))
            {
                TArray<FString> Parts;
                Command.ParseIntoArrayWS(Parts);
                static FString LastCommand;
                if(Parts.Num()==4&&Command!=LastCommand)
                {
                    LastCommand=Command;
                    const auto& Geo=Overlay->GetCachedGeometry();
                    const FVector2D Local=FVector2D(Geo.GetLocalSize())*FVector2D(FCString::Atod(*Parts[2])/1600.,FCString::Atod(*Parts[3])/900.);
                    const auto Global=Geo.LocalToAbsolute(Local);
                    const bool Down=Parts[1]==TEXT("down");
                    TSet<FKey> PressedKeys;
                    if(Down)PressedKeys.Add(EKeys::LeftMouseButton);
                    FPointerEvent Event(0,Global,Global,PressedKeys,EKeys::LeftMouseButton,0.f,FModifierKeysState());
                    if(Down)Overlay->NativeOnMouseButtonDown(Geo,Event);
                    else if(Parts[1]==TEXT("up"))Overlay->NativeOnMouseButtonUp(Geo,Event);
                    else Overlay->NativeOnMouseMove(Geo,Event);
                }
            }
        }
    }
    auto S=MakeShared<FJsonObject>();
    auto Num=[&](const TCHAR* Field,double Value){S->SetNumberField(Field,Value);};
    auto Text=[&](const TCHAR* Field,FString Value){S->SetStringField(Field,Value);};
    auto Pt=[&](const TCHAR* Field,FVector V0)
    {
        TArray<TSharedPtr<FJsonValue>> Arr;
        for(double V1:{V0.X,V0.Y,V0.Z})Arr.Add(MakeShared<FJsonValueNumber>(FMath::RoundToDouble(V1*1000)*.001));
        S->SetArrayField(Field,Arr);
    };
    auto Face=[&](const TCHAR* Field,FRotator A){Pt(Field,V(A.Pitch,A.Yaw,A.Roll));};
    Text(TEXT("step"),SceneName());Text(TEXT("task"),Task());
    Text(TEXT("study"),R.Study.Id.ToString());
    Num(TEXT("leaf"),R.Study.Scene);Num(TEXT("imprint"),R.Study.Press);
    Num(TEXT("tool"),R.Study.Tool);Num(TEXT("found"),R.Study.Found);Num(TEXT("solved"),R.Study.Cleared);
    Num(TEXT("cooldown"),StudyCooldown);Num(TEXT("act"),ActionClock);Text(TEXT("studyTip"),StudyTip);
    {
        auto& T=R.Study.Trip;
        Pt(TEXT("shadowA"),T.Track);Pt(TEXT("shadowB"),T.Aim);Pt(TEXT("courier"),T.Place);Pt(TEXT("velocity"),T.Speed);Pt(TEXT("checkAt"),T.Check);
        const auto& N=R.Sketch;
        Num(TEXT("onMap"),StoryReady());Num(TEXT("join"),N.Join);Num(TEXT("read"),N.Read);Num(TEXT("curl"),N.Turn);
        Num(TEXT("diary"),N.Leaf);Num(TEXT("exitBeat"),N.Exit);Num(TEXT("duration"),N.ExitTime);
        Num(TEXT("afoot"),N.Afoot);Num(TEXT("jobs6"),N.Jobs);Num(TEXT("balance"),N.Balance);Num(TEXT("panelScale"),N.Mask);
        Num(TEXT("seal"),N.Ink);Num(TEXT("stumbled"),N.Lost);Num(TEXT("readCount"),N.Found);
        Num(TEXT("stepTime"),N.BeatTime);Num(TEXT("beat"),N.Beat);Num(TEXT("nearLock"),N.Locks);
        Num(TEXT("projection"),N.Parallax);Num(TEXT("aligned"),N.Aligned);Num(TEXT("piece"),N.Pieces);
        Num(TEXT("tilt"),N.Incline);Num(TEXT("weight"),N.Held);Num(TEXT("clamps"),N.Clamps);
        Num(TEXT("warning"),N.Warning);Num(TEXT("risk"),N.Risk);Num(TEXT("cutCount"),N.Threads);
        Num(TEXT("readyAt"),N.Readiness);Num(TEXT("visible"),N.OnFloor);Num(TEXT("dragging"),DragNode);
        Num(TEXT("pointerGesture"),MenuPress);Num(TEXT("pointerHit"),Hover);
        TArray<TSharedPtr<FJsonValue>> Marks;for(int I:N.Mark)Marks.Add(MakeShared<FJsonValueNumber>(I));
        S->SetArrayField(TEXT("mark"),Marks);
        TArray<TSharedPtr<FJsonValue>> Sliders;for(float I:N.Slider)Sliders.Add(MakeShared<FJsonValueNumber>(I));
        S->SetArrayField(TEXT("slider"),Sliders);
        TArray<TSharedPtr<FJsonValue>> ChapterTimeLog;for(float I:R.ChapterTimes)ChapterTimeLog.Add(MakeShared<FJsonValueNumber>(I));
        S->SetArrayField(TEXT("timings"),ChapterTimeLog);
        Num(TEXT("standing"),T.Ground);Num(TEXT("load"),T.Carry);Num(TEXT("level"),T.Stage);
    Num(TEXT("deskOffscreen"),Set?Set->DeskOffscreen.Num():0);
    Num(TEXT("deskFill"),Set?Set->DeskFill.Num():0);
        Num(TEXT("packs"),T.Picked);Num(TEXT("retried"),T.Tries);Num(TEXT("brake"),T.Braking);
        Num(TEXT("hub"),T.Score);Num(TEXT("lift"),T.Rail);Num(TEXT("eyeTime"),T.LookAhead);
        TArray<TSharedPtr<FJsonValue>> Duty;for(int Item:T.Job)Duty.Add(MakeShared<FJsonValueNumber>(Item));
        S->SetArrayField(TEXT("jobs"),Duty);
    }
    Num(TEXT("object"),R.SceneAction);Num(TEXT("actionTime"),R.ActionT);
    Num(TEXT("close"),FocusNear);Num(TEXT("focusId"),FocusId);Num(TEXT("directed"),Directed);Num(TEXT("walkHint"),Guiding);
    Num(TEXT("prompt"),PromptId);Num(TEXT("canAct"),IsSignalAction());Pt(TEXT("beacon"),Attraction);Pt(TEXT("goal"),FocusWorld);
    Num(TEXT("riding"),R.Study.Trip.Fly);Num(TEXT("deal"),R.Study.Trip.Latch);Pt(TEXT("head"),R.Study.Trip.Pivot);
    Num(TEXT("guideYaw"),R.Study.Trip.Yaw);Num(TEXT("cycle"),R.Study.Trip.Gait);Num(TEXT("reset"),R.Study.Trip.Pause);
    Num(TEXT("revision"),R.Version);
    Num(TEXT("chapter"),R.Chapter);Num(TEXT("clock"),Clock);Num(TEXT("played"),R.Played);
    Num(TEXT("page"),int(Page));Num(TEXT("part"),R.Part);Num(TEXT("score"),R.Score);
    Num(TEXT("t"),R.Time);Num(TEXT("ui"),UIClock);Num(TEXT("phase"),R.Phase);Num(TEXT("work"),R.Work);
    Num(TEXT("cursor"),Cursor);Num(TEXT("hover"),Hover);Num(TEXT("lang"),OptionTab);
    Num(TEXT("mask"),R.Bits);Num(TEXT("done"),R.ReadyToLeave);
    Num(TEXT("reply"),R.Reply);
    Num(TEXT("uplink"),R.Has("Uplink"));Num(TEXT("cut"),R.Has("Cut"));
    Num(TEXT("splice"),R.Study.Handling);Num(TEXT("timer"),R.Study.Seconds);
    Num(TEXT("witnesses"),R.Testimony);Num(TEXT("print"),R.Has("Developed"));
    Num(TEXT("timecard"),R.PunchStage);Num(TEXT("arm"),R.Punching);Num(TEXT("punch"),R.Duplicate);Num(TEXT("shade"),CheckingIn()&&Protected());Num(TEXT("warned"),R.Dismissals);
    Num(TEXT("socket"),Listening);Num(TEXT("nextSpool"),NextSpool());Num(TEXT("detent"),R.Switchboard);Num(TEXT("still"),Still);
    Num(TEXT("seat"),GetStage());Num(TEXT("split"),Split());Num(TEXT("hands"),Flag(Deploy,"RobotCarried"));
    Num(TEXT("handphase"),Number(Deploy,"RobotHandPhase"));Num(TEXT("busy"),Flag(Deploy,"RobotCarryBusy"));
    Num(TEXT("paper"),Number(Story,"DocumentPhase"));Num(TEXT("stamp"),Number(Story,"StampsTotal"));Num(TEXT("stage"),Number(Deploy,"DeploymentStage"));
    Num(TEXT("watch"),OpenEye?2:WatchSoon?1:0);Num(TEXT("seen"),Exposed);Num(TEXT("danger"),Danger);
    Num(TEXT("seconds"),Seen);Num(TEXT("alarm"),Alarm);Num(TEXT("twatch"),R.ClockEye);Num(TEXT("errors"),R.Mistakes);
    Num(TEXT("holder"),R.Holder);Num(TEXT("carried"),R.RobotState);Num(TEXT("rescue"),R.RescueFlags);
    Num(TEXT("rescueT"),R.RescueTime);Num(TEXT("clean"),R.Recover);Num(TEXT("approach"),R.Attempts);
    Num(TEXT("brief"),WaitingBadge);Num(TEXT("pass"),R.Passed);
    Num(TEXT("tick"),Sequence->GetCurrentTime().Time.AsDecimal());Num(TEXT("running"),Sequence->IsPlaying());
    Num(TEXT("paused"),UGameplayStatics::IsGamePaused(this));Num(TEXT("hit"),HitTime);
    Num(TEXT("inner"),Flag(Office,"PlayerInside"));Num(TEXT("ready"),Flag(Office,"Ready"));
    Num(TEXT("fold"),R.Memo);Num(TEXT("office"),R.Clock);Num(TEXT("San"),R.Focus);
    Num(TEXT("entries"),R.Clues.Num());Num(TEXT("writes"),Save->Revision);
    Num(TEXT("preview"),ChapterPreview);Num(TEXT("books"),Save->Bookmarks.Num());Num(TEXT("won"),Save->Won);
    Num(TEXT("target"),ActiveTarget());Num(TEXT("npc"),InSight);Num(TEXT("live"),Set&&Set->InsideReady);
    Num(TEXT("canmove"),!PC->IsMoveInputIgnored());Num(TEXT("canlook"),!PC->IsLookInputIgnored());Num(TEXT("eye"),R.Exposure);
    Num(TEXT("tray"),Flag(ArchiveDrawer,"DrawerOpen"));Num(TEXT("leg"),R.LinkMask);
    Pt(TEXT("at"),Here());Pt(TEXT("bot"),BotPos());Face(TEXT("turn"),Bot->GetActorRotation());
    Face(TEXT("facing"),PC->GetControlRotation());Pt(TEXT("mouse"),V(Pointer.X,Pointer.Y,0));
    if(auto CM=PC->PlayerCameraManager){Pt(TEXT("camera"),CM->GetCameraLocation());Face(TEXT("lens"),CM->GetCameraRotation());Num(TEXT("zoom"),CM->GetFOVAngle());
        const auto& L=CM->GetCameraCacheView();
        Num(TEXT("cameraGate"),L.AspectRatio); Num(TEXT("film"),L.FOV);
        Num(TEXT("policy"),L.AspectRatioAxisConstraint.IsSet()?int32(L.AspectRatioAxisConstraint.GetValue()):-1);
        Num(TEXT("padded"),L.bConstrainAspectRatio);
    }
    Text(TEXT("view"),GetNameSafe(PC->GetViewTarget()));Text(TEXT("possess"),GetNameSafe(PC->GetPawn()));Text(TEXT("form"),GetNameSafe(DirectorDoor));
    Text(TEXT("toast"),Alert>0?Toast:FString());
    FString Layer;
    for(auto* L:GetWorld()->GetStreamingLevels())if(L&&L->IsLevelVisible())
        Layer+=FPaths::GetBaseFilename(L->GetWorldAssetPackageName())+TEXT(",");
    Text(TEXT("lights"),Layer);
    TArray<TSharedPtr<FJsonValue>> Values;
    for(int N:R.Tiles)Values.Add(MakeShared<FJsonValueNumber>(N));
    S->SetArrayField(TEXT("board"),Values);
    FString Traces;
    for(auto& It:Targets)Traces+=FString::Printf(TEXT("%d,"),It.Id);
    Text(TEXT("near"),Traces);
    for(int i=0;i<Doors.Num();i++)
    {
        auto* Door=ReadObject<AActor>(Doors[i],"Subject");
        if(Door)Num(*FString::Printf(TEXT("door%d"),i),Door->GetRootComponent()->GetRelativeRotation().Yaw);
    }
    if(Set)
    {
        Num(TEXT("actors"),Set->Performers.Num());Num(TEXT("studio"),Set->SceneKey);
        for(FName Key:{FName("ManDay"),FName("YuDay"),FName("YanDay"),FName("YaoDay"),FName("YaoInner")})
        {
            auto Mesh=Set->Performers.FindRef(Key);
            if(!Mesh)continue;
            Pt(*Key.ToString(),Mesh->GetComponentLocation());
            Text(*(Key.ToString()+TEXT("Film")),Set->CurrentClips.FindRef(Key).ToString());
        }
        if(Set->Loom)
        {
            Num(TEXT("hem"),Set->Loom->GetPosition());
            Pt(TEXT("lid"),Set->Loom->GetSocketLocation(TEXT("Hem_09")));
        }
    }
    // Editor playback is restricted to the explicitly requested, isolated
    // review process. An ordinary PIE session never reads these inputs.
    const bool EditorSession=GetWorld()->WorldType==EWorldType::PIE &&
        FParse::Param(FCommandLine::Get(),TEXT("StoryPIEReview"))&&
        FParse::Param(FCommandLine::Get(),TEXT("StoryRelay"));
    UGameViewportClient* View=GetWorld()->GetGameViewport();
    const bool Replay=(GetWorld()->WorldType==EWorldType::Game||EditorSession)&&
        FParse::Param(FCommandLine::Get(),TEXT("StoryTake"))&&View&&View->Viewport;
    if(Replay)
    {
        static FShiftTake Review;
        Review.Pump(PC,S);
        FIntPoint Size=View->Viewport->GetSizeXY();
        Num(TEXT("width"),Size.X);Num(TEXT("height"),Size.Y);
        Num(TEXT("volume"),Settings->Master);Num(TEXT("voice"),Settings->Speech);
        Num(TEXT("sub"),Settings->Subtitles);Num(TEXT("big"),Settings->Large);
        Num(TEXT("quality"),Settings->Quality);Num(TEXT("screen"),Settings->Resolution);
        Num(TEXT("window"),Settings->Display);Num(TEXT("field"),Settings->Field);
        Num(TEXT("rate"),Settings->Framerate);Num(TEXT("turnspeed"),Settings->Sensitivity);
        Num(TEXT("bounce"),Settings->Bob);Num(TEXT("gentle"),Settings->Gentle);
        Num(TEXT("extra"),Settings->Assist);Num(TEXT("guide"),Settings->DetailedHelp);
        for(auto& Item:Loops) if(IsValid(Item.Value.Get())&&Item.Value->IsPlaying())
            Num(*(TEXT("gain")+Item.Key.ToString()),Item.Value->VolumeMultiplier);
    }
    if(Replay&&LocalTake().Requested&&!FParse::Param(FCommandLine::Get(),TEXT("StoryTelemetry")))return;
    CSV_SCOPED_TIMING_STAT_EXCLUSIVE(OfficeTestOutput);
    ObserverState.Reset();
    auto Writer=TJsonWriterFactory<TCHAR,TCondensedJsonPrintPolicy<TCHAR>>::Create(&ObserverState);
    FJsonSerializer::Serialize(S,Writer);
    if(Replay)FFileHelper::SaveStringToFile(ObserverState+TEXT("\n"),*(FPaths::ProjectSavedDir()/TEXT("Review/Session.jsonl")),
        FFileHelper::EEncodingOptions::ForceUTF8WithoutBOM,&IFileManager::Get(),FILEWRITE_Append);
    if(FParse::Param(FCommandLine::Get(),TEXT("StoryTelemetry")))
        FFileHelper::SaveStringToFile(ObserverState,*(FPaths::ProjectSavedDir()/TEXT("StoryQA.json")),FFileHelper::EEncodingOptions::ForceUTF8WithoutBOM);
}
#endif
