#include "ShiftStudy.h"
#include "GameFramework/PlayerController.h"
#include "Components/PrimitiveComponent.h"

using namespace ShiftStudy;
using namespace OfficeSet;
#define Z(L) FString(TEXT(L))
namespace ControlFloor
{
    constexpr float Wheel=3.24f;
    const V Sockets[]={{-226.,212.,3.52},{-446.,293.,3.52},{-622.,387.,3.52}};
    const V Leads[]={{-306.,336.,110},{-473.,220.,103},{-611.,361.,108}};
    const V Post={-101.,213.,3.52};
    const uint32 WireHue[]={0x73dbc9,0xffb77b,0xd22160};
    const TCHAR* Devices[]={TEXT("门槛的考勤线"),TEXT("桌下的代签线"),TEXT("椅后的任命线")};
    const TCHAR* Report[]={TEXT("考勤只认工号。下一根在桌底下。"),TEXT("笔在抖。最后一根连着那把椅子。"),TEXT("它一直在拨她的分机。")};
    struct Cable final: Instrument
    {
        using Instrument::Instrument;
        int Chapters()const override{return 1;}
        int Index()const{return FMath::Clamp(F.Tool,0,2);}
        double Yaw()const{return F.Handling/1000.;}
        bool Live()const{return F.Tool>0&&F.Tool<3&&!F.Cleared;}
        float Off()const{return (F.Tool>=2?4.15f:5.18f)*(Assist()?1.85f:1.f);}
        float Signal()const{return FMath::Fmod(F.Seconds,Off()+4.6f);}
        int Eye()const{return !Live()?0:Signal()<Off()?0:Signal()<Off()+1.54f?1:2;}
        V Previous()const{return F.Tool>0?Sockets[Index()-int(F.Tool<3)]:Post;}
        V Target()const{return Sockets[Index()];}
        double Bearing()const{return FMath::FindDeltaAngleDegrees(Yaw(),(Target()-G.BotPos()).Rotation().Yaw);}
        void Face(double Heading)
        {
            F.Handling=FMath::RoundToInt(FRotator::NormalizeAxis(Heading)*1000.);
            Put(G.Bot,"DriveHeading",Yaw());G.Bot->SetActorRotation(Rot(0,Yaw(),0));
        }
        void Place(bool Recall)
        {
            if(!G.Bot)return;
            if(Recall)
            {
                G.Bot->SetActorLocation(Previous(),false,nullptr,ETeleportType::TeleportPhysics);
                G.Veil=.24f;F.Seconds=F.Press=0;
                if(!F.State.IsEmpty())F.State[0]=0;
            }
            Face((Target()-G.BotPos()).Rotation().Yaw);
        }
        void Setup()override
        {
            F.State={0,0,0};F.Moves.Empty();
            auto Start=G.BotPos();
            // Keep the same pawn and its last floor coordinates. Only an absent,
            // carried, or out-of-service rover is returned by the pneumatic dock.
            bool CallBack=Start.Z<-.4||Start.Z>7||Flat(Start,Post)>158.||Flag(G.Deploy,"RobotCarried");
            G.Bot->DetachFromActor(FDetachmentTransformRules::KeepWorldTransform);
            G.Bot->SetActorEnableCollision(true);
            WriteFlag(G.Bot,"DriveEnabled",false);WriteFlag(G.Deploy,"RobotCarried",false);
            WriteFlag(G.Deploy,"RobotCarryBusy",false);WriteFlag(G.Deploy,"RobotNeedsFloor",false);
            Put(G.Deploy,"RobotHandPhase",0);
            if(auto* Arms=ReadObject<AActor>(G.Deploy,"DeploymentArms"))Arms->SetActorHiddenInGame(true);
            if(G.DirectorDoor)
            {
                auto* Door=ReadObject<AActor>(G.DirectorDoor,"Subject");
                if(Door&&Door->GetRootComponent())Door->GetRootComponent()->SetRelativeRotation(Rot(0,Number(G.DirectorDoor,"OpenYaw"),0));
            }
            Place(CallBack);
            if(CallBack)G.StudyHint(Z("退件槽把小车送到了门口。"),3.2f);
        }
        bool MoveWheel(double Distance)
        {
            V Last=G.BotPos();
            V Advance=Rot(0,Yaw(),0).Vector()*Distance;
            if(Advance.IsNearlyZero())return false;
            // Sweep on the authored collision floor shared by both viewpoints.
            // Only the camera and living set use the streamed room offset.
            FCollisionQueryParams Query(SCENE_QUERY_STAT(NightShiftCable),false,G.Bot);
            Query.AddIgnoredActor(G.Walker);Query.AddIgnoredActor(G.Set);
            FHitResult Hit;
            V P0=Last;
            for(int j=0;j<2&&!Advance.IsNearlyZero();++j)
            {
                FVector End=P0+Advance;
                if(G.GetWorld()->SweepSingleByChannel(Hit,P0,End,FQuat::Identity,ECC_Pawn,FCollisionShape::MakeSphere(Wheel),Query))
                {
                    const double U=FMath::Max(0.,Hit.Time-.03);
                    P0+=Advance*U;
                    Advance=V::VectorPlaneProject(Advance*(1.-U),Hit.Normal);
                    Advance.Z=0.;
                }
                else{P0=End;break;}
            }
            P0.Z=3.52;
            if(P0.X<-815||P0.X>-17||P0.Y<46||P0.Y>469)return false;
            G.Bot->SetActorLocation(P0,false,nullptr,ETeleportType::TeleportPhysics);
            return Flat(Last,P0)>.01;
        }
        void Connect()
        {
            if(F.Cleared)return;
            if(Flat(Target(),G.BotPos())>25.)
            {G.StudyHint(Z("沿着线靠近发光的插头，在小圆环里停一下。"));return;}
            int N=Index();
            F.Found|=1<<N;F.Tool++;
            F.Seconds=F.Press=0;F.State[0]=F.State[1]=0;
            Move(30+N,.61f,"Latch");G.Sound("Chime",.44f,ESoundBus::FX,.84f+N*.15f);
            if(F.Tool==3){Win(Z("我    /    总机的底片"),Z("那不是一张桌子，是大楼的手。她替这栋楼签了十七天的字。"));return;}
            G.StudyHint(FString(Report[N]),3.2f);
            Mark(Z("我"),FString(Report[N]));Save();
        }
        void Act(int Code)override
        {
            if(Code==70){if(F.State.Num()&&F.State[0]>=460)Connect();return;}
            if(Code==80)
            {
                Place(true);Move(80,.34f,"Servo");G.StudyHint(Z("已回到最近接通的插头。"));Save();return;
            }
            if(Code==81)
            {
                Face((Target()-G.BotPos()).Rotation().Yaw);Move(81,.21f,"Click");Save();return;
            }
        }
        void Key(FKey K0)override
        {
            if(K0==EKeys::R)Act(80);
            else if(K0==EKeys::Q)Act(81);
            else if(Go(K0))Act(70);
        }
        void Time(float Dt)override
        {
            if(!G.Bot||!S.InsideReady||F.Cleared||G.ActionClock>.001f||F.State.Num()<3)return;
            bool Up=G.Held.Contains(EKeys::W)||G.Held.Contains(EKeys::Up);
            bool Down=G.Held.Contains(EKeys::S)||G.Held.Contains(EKeys::Down);
            bool Left=G.Held.Contains(EKeys::A)||G.Held.Contains(EKeys::Left);
            bool Right=G.Held.Contains(EKeys::D)||G.Held.Contains(EKeys::Right);
            if(Left!=Right)Face(Yaw()+(Right?1:-1)*FMath::Min(114.f,73.f*G.Settings->Sensitivity)*Dt);
            bool Moved=Up!=Down&&MoveWheel((Up?1.:-1.)*55.*Dt);
            int Now=Eye();
            if(Now!=F.State[1])
            {
                if(Now==1)G.Sound("Warn",.48f);
                else if(Now==2)G.Sound("Servo",.38f);
                else G.Sound("Click",.55f);
                F.State[1]=Now;
            }
            int MarkMs=FMath::RoundToInt(Dt*1000);
            const bool Sheltered=Flat(G.BotPos(),Previous())<27||Flat(G.BotPos(),Target())<=25;
            F.Press=FMath::Clamp(F.Press+(Moved&&Now==2&&!Sheltered?MarkMs:-2*MarkMs),0,1000);
            if(F.Press>=(Assist()?950:560))
            {
                Place(true);Move(80,.39f,"Warn");G.StudyHint(Z("被识别成了快件。红眼亮起请松开 W / S，转向不受影响。"),4.8f);
                F.State[2]++;Save();return;
            }
            if(!Moved&&Flat(G.BotPos(),Target())<=25)F.State[0]+=MarkMs;
            else F.State[0]=0;
            if(F.State[0]>=500){Connect();return;}
            if(FMath::Fmod(F.Seconds,3.5f)<Dt)Save();

        }

        void FloorMesh()
        {
            for(int i=0;i<3;++i)
            {
                const V Here=Sockets[i],Before=i?Sockets[i-1]:Post;
                float Heading=(Before-Here).Rotation().Yaw;
                auto* Coupler=S.Root(K(TEXT("PulseJack"),i),Here,Rot(0,Heading,0));
                auto Cap=[&](FName Form,V At,V Size,uint32 Color,Rot R0=Rot::ZeroRotator,float Shine=.34f)
                { S.Piece(NAME_None,Form,At,Size,Color,R0,Coupler,Shine); };
                Cap("Disk",{0,0,-3},{48.,48.,.85},Marine);
                Cap("Ring",{0,0,-2.35},{46,46,.84},Mint,Rot::ZeroRotator,.91f);
                Cap("Ring",{0,0,-2.1},{36,36,.47},GoldTone(),Rot::ZeroRotator,.5f);
                Cap("Pillow",{-8,0,3},{16,23,11},Heel);
                for(int j:{-1,1})
                {
                    Cap("Loaf",{-6,9.*j,4},{14,4,10},WireHue[i],Rot(10,-j*9,26*j));
                    Cap("Disk",{-4,8.6*j,5},{5,5,10},0xe8a961,Rot(90,0,0));
                    Cap("Ring",{1.6,8.6*j,5},{4,4,.6},0xffdd93,Rot(90,0,0));
                }
                for(int n=0;n<=i;++n)Cap("Loaf",{0,(n-i*.5)*2.8,6.7},{.8,1.5,3.9},Milk,Rot::ZeroRotator,.87f);
                FName Lid=K(TEXT("Insulator"),i);
                S.Piece(Lid,"Roll",{-3.,0,4},{9.,9.,12},TomatoTone(),Rot(90,0,0),Coupler,.8f);
                S.Piece(K(TEXT("JackStatus"),i),"Ring",{3.2,0,4},{7.,7.,1.},WireHue[i],Rot(90,0,0),Coupler,.93f);
                V Mid=(Here+Before)*.5;
                S.Flex(NAME_None,{Before-V(0,0,2.53),FMath::Lerp(Before,Here,.25)-V(1,2.2,2.67),Mid+V(1,3,-2.7),FMath::Lerp(Before,Here,.75)-V(1,2.2,2.54),Here-V(0,0,2.62)},
                    .86f,i==0?0x517d9e:0x935178,.45f);
                S.Piece(K(TEXT("Train"),i),"Pea",V::ZeroVector,{2.4,2.52,1.8},Butter,Rot::ZeroRotator,nullptr,1.07f);
                S.GlowAt(K(TEXT("JackGlow"),i),Here+V(0,0,14),WireHue[i],28,55);
                if(i>0)
                {
                    // Desk supervision survives the upper cameras. Its line of
                    // sight only follows the currently live length of wire.
                    V Optic=Here+(Here-Before).GetSafeNormal()*41.+V(0,0,17);
                    S.EyeRig(K(TEXT("UnderScan"),i),Optic,Rot(-8,Heading,0),.79f);
                    S.Flex(NAME_None,{Optic,Optic+V(0,1,10),Optic+V(15,10,25),Optic+V(15,10,49)},2.21f,Cherry,.31f,.27f);
                    S.GlowAt(K(TEXT("ScanGlow"),i),Optic+V(0,0,10),0xff7956,16,78);
                }
            }
        }
        static uint32 TomatoTone(){return 0xf45045;}
        static uint32 GoldTone(){return 0xffc965;}
        void Stage(bool Build)override
        {
            if(Build)FloorMesh();
            const V Pos=G.BotPos(),Origin=Pos+V(0,0,2.58);
            Rot Look(3.62,Yaw(),0);
            G.SetCam(Origin+Look.Vector()*1.25+G.EyeOffset(),Look,87.f);
            float T=F.Seconds;
            for(int i=0;i<3;++i)
            {
                const bool Connected=F.Found&(1<<i);
                const bool Phase=Index()==i&&!F.Cleared;
                float Sink=Connected?(G.StudyAction==30+i?Blend(Lerp(),.02f,.78f):1.f):0.f;
                S.Pose(K(TEXT("PulseJack"),i),V(0,0,-14.4*Sink));
                V At=Sockets[i],Before=i?Sockets[i-1]:Post;
                float Gain=Connected?.08f:Phase?.97f:.24f;
                S.Tint(K(TEXT("Insulator"),i),Connected?Sea:Phase?TomatoTone():Cherry,Gain);
                S.Tint(K(TEXT("JackStatus"),i),Connected?Sea:Phase?Milk:Iron,Gain);
                S.Hide(K(TEXT("Train"),i),!Phase);
                if(Phase)S.Pose(K(TEXT("Train"),i),FMath::Lerp(Before,At,double(Frac(T*.57f)))+V(0,0,-1.66));
                S.Flex(K(TEXT("CordUnder"),i),{At+V(0,0,5+Sink*63),At+V(-11,2.3*Wave(T),7+Sink*61),At+V(-19,11,23+Sink*48),FMath::Lerp(At,Leads[i],.66)+V(4,6,14),Leads[i]},
                    1.33f,WireHue[i],.34f,Connected?.08f:.43f,T*.94f+i*.76f);
                if(i>0)
                {
                    const FName Watch=K(TEXT("UnderScan"),i);
                    float Visible=Phase?Eye()==2?1.f:Eye()==1?.45f:.018f:.01f;
                    float& Value=S.Times.FindOrAdd(Watch);
                    Value=FMath::FInterpTo(Value,Visible,FApp::GetDeltaTime(),8.f);
                    S.Pose(Watch,V(0,0,31*Sink));
                    S.MoveEye(Watch,Value,Origin,Phase?1.f:.6f);
                }
            }
        }
        void Draw(FShiftDraw& D) override
        {
            if(F.Cleared)return;
            if(Live()&&(Eye()||F.Press))
            {
                const uint32 Hue=Eye()==2?0xff9577:0xffdc9c;
                D.Haze(800,76,69,52,.56f);
                D.Eye(800,76,24,Eye()==2?1.f:.41f,Hue,Eye()==2);
                if(F.Press>0)D.Arc(800,76,31,-90,-90+360.*FMath::Min(1.,F.Press/(Assist()?950.:560.)),Hue,3.f);
            }
            if(Flat(Target(),G.BotPos())<26 && F.State.Num())
                D.Arc(800,695,15,-90,-90+360.*FMath::Clamp(F.State[0]/500.,0.,1.),Milk,3.2f);
            if(G.AskedForHelp())
            {
                const TCHAR* Tip=Eye()==2?TEXT("停住，等它闭眼"):FMath::Abs(Bearing())>37? (Bearing()<0?TEXT("向左转，找亮起的线头"):TEXT("向右转，找亮起的线头")):TEXT("沿电线靠近插头，停在亮环里");
                D.Line(Tip,800,781,24,1,935);
            }
        }
    };
}
TUniquePtr<Instrument> ShiftStudy::MakeCable(AShiftDirector& G){return MakeUnique<ControlFloor::Cable>(G);}
#undef Z
