#include "ShiftPieces.h"
#include "ShiftDraw.h"
using namespace OfficeSet;
#define Z(T) FString(TEXT(T))
namespace
{
    // Each conch is a working call recorder. The holes in its rim are
    // microphone membranes. An extracted syllable closes one of the shutters.
    struct Spool
    {
        FVector Horn;
        float Facing;
        int Bits;
        const TCHAR* Desk;
        FName Record;
        const TCHAR* Speaker;
        const TCHAR* Words;
    };
    const Spool OfficeMemos[3]={
        {{568,189,14.8},90,1,TEXT("05 号   /   考勤"),"ShellMorning",TEXT("小满"),TEXT("就请一天。我妈说晚上做手术，谁能接一下线？")},
        {{416,407,16.7},-90,6,TEXT("07 号   /   咨询"),"ShellNight",TEXT("周组长"),TEXT("林遥，我帮你关过转接。可是只要你一接，剩下的都过来了。")},
        {{194,124,14.9},90,56,TEXT("02 号   /   签批"),"ShellWitness",TEXT("林遥  ·  完整录音"),TEXT("我来签收，不代签。别替小满做决定。")}
    };
    int32 NextBite(int32 Mask,int32 I)
    {
        if(I<0||I>=3)return -1;
        for(int j=0;j<6;j++)if((OfficeMemos[I].Bits&~Mask)&(1<<j))return j;
        return -1;
    }
    V ReceiverPin(int I)
    {
        const Spool& C=OfficeMemos[I];
        return C.Horn+Rot(0,C.Facing,0).Vector()*(I==2?68.:57.)-V(0,0,C.Horn.Z-4);
    }
}
int32 AShiftDirector::NextSpool() const
{
    for(int32 I=0;I<3;++I)if(NextBite(R.Switchboard,I)!=-1)return I;
    return -1;
}
void AShiftDirector::ListenMark()
{
    const int32 I=NextSpool();
    if(I<0)
    {
        if(!R.HeardNote)Targets.Emplace(V(-99,222,7),Z("门下的折页"),72,5,true);
    }
    else Targets.Emplace(ReceiverPin(I),OfficeMemos[I].Desk,35,47,true);
}
void AShiftDirector::TuneReceiver(float Dt)
{
    Playback=FMath::Max(0.f,Playback-Dt);
    Interference=FMath::Max(0.f,Interference-Dt);
    const int I=NextSpool();
    const V Where=BotPos();
    const bool Stopped=Flat(Where,LastTx)<.03;
    LastTx=Where;
    if(!Split()||R.Holder>=0||I<0||Playback>0)
    {
        Still=0;Listening=-1;return;
    }
    const double Distance=Flat(Where,ReceiverPin(I));
    if(Distance>36)
    {
        Still=0;Listening=-1;return;
    }
    Still=Stopped?Still+Dt:0.f;
    if(Still<.5f)return;
    Listening=-1;Tried=I;LastTuned=I;Still=0;
    const Spool& Relay=OfficeMemos[I];
    PlaybackSlot=NextBite(R.Switchboard,I);
    R.Switchboard|=Relay.Bits;
    Playback=1.38f;Sound("Relay",.39f,ESoundBus::FX,.92f+I*.09f);
    Claim(Relay.Record);
    R.Diary.AddUnique(FString(Relay.Speaker)+TEXT("  ·  ")+Relay.Words);
    ResetFocus();RequestSave(.1f);
}
void AShiftScenery::BuildReceivers()
{
    constexpr uint32 ConeTones[3]={0xf26b50,0x6ed7bc,0xf3ba52};
    for(int I=0;I<3;I++)
    {
        const Spool& C=OfficeMemos[I];
        const FName Mouthpiece=K(TEXT("Conch"),I);
        const Rot View(0,C.Facing,0);
        auto* Nest=Root(Mouthpiece,C.Horn,View);
        const auto Fix=[&](FName Mesh,V Pos,V Size,uint32 Tone,Rot Tilt=Rot::ZeroRotator,float Shine=.155f)
        {
            Piece(NAME_None,Mesh,Pos,Size,Tone,Tilt,Nest,Shine);
        };
        V Mark=ReceiverPin(I);
        V Foot=Mark;Foot.Z=.53;
        Piece(K(TEXT("SlotCircle"),I),"Ring",Foot,{39,39,.28},0xf7c375,Rot::ZeroRotator,nullptr,.78f);
        for(int j=-1;j<=1;j+=2)
        {
            Fix("Loaf",{0,5.*j,-C.Horn.Z+1.8},{12,6,3.1},0x663453);
            // Two back leads connect the switchboard to its actual desk.
            V Point=C.Horn+View.RotateVector(V(-2,j*3.,1));
            V End=I==1?V(491,422.+j*3,68):V(C.Horn.X+j*7,C.Horn.Y-36.,69);
            Flex(NAME_None,{Point,Point+V(j*7.,-4,13),V(End.X,End.Y+4,42),End},1.17f,j<0?0xbf5249:0x399490,.23f,.18f);
        }
        Fix("Frame",{-1,0,-1.85},{6.5,21.6,22.7},0x692d53,Rot(-8,0,0));
        Fix("Egg",{.4,0,2.6},{7.4,23.3,21.5},0xb64356);
        Fix("Egg",{5.3,0,3},{5.2,18.1,18.1},0x3b1338);
        // The helix is a continuous raised rib, tapering into a transducer.
        TArray<V> Coil;
        for(int j=0;j<=36;j++)
        {
            double Phase=j*.2894-.72;
            double Radius=2.5+j*.216;
            Coil.Add(V(8.85+.03*j,FMath::Cos(Phase)*Radius,3.+Wave(Phase)*Radius));
        }
        Flex(NAME_None,Coil,1.04f,ConeTones[I],.29f,.2f,I*.47f,Nest);
        Piece(K(TEXT("CallDrum"),I),"Egg",{9.35,0,3},{3.85,4.7,4.7},0xffdf93,Rot::ZeroRotator,Nest,.66f);
        for(int r=0;r<13;r++)
        {
            const float T=.135f+r*.238f;
            Fix("Petal",{3.48,10.95*FMath::Cos(T),3+Wave(T)*10.6},{5.2,3.6,7.8},r%3==0?Rose:Coral,Rot(0,0,90-FMath::RadiansToDegrees(T)),.26f);
        }
        for(int j=0;j<3;j++)
        {
            double Y=7.75*(j-1.);
            Fix("Roll",{5.,Y,-7.6},{6.2,6.2,6.2},0x853454,Rot(90,0,0));
            Fix("Ring",{8.8,Y,-7.6},{7.25,7.25,2.07},0xffbc7a,Rot(90,0,0));
            Piece(K(TEXT("Plug"),I,j),"Egg",{8.76,Y,-7.6},{2.26,5.04,5.04},0xa14947,Rot::ZeroRotator,Nest,.23f);
        }
        GlowAt(K(TEXT("CallLamp"),I),{27,-13,9},0xffc0a3,3.8f,61,Nest);
    }
}
void AShiftScenery::SpeakToReceivers(float Dt)
{
    const float T=Dir->Clock;
    const auto& State=Dir->R;
    for(int I=0;I<3;I++)
    {
        const bool Hot=(Dir->Current==EShift::Lane&&I==Dir->NextSpool()&&State.Holder<0);
        const bool Save=Dir->Playback>0&&Dir->LastTuned==I&&Dir->Current==EShift::Lane;
        const bool Press=Dir->Listening==I;
        Hide(K(TEXT("SlotCircle"),I),!Hot);
        const float Beat=Save?Wave(18*T)+Wave(31*T)*.43f:Wave((Hot?5.9f:1.5f)*T+I);
        Pose(K(TEXT("Conch"),I),V(0,0,.16*Beat),Rot(-1+Beat*(Press||Save?2.:.68),3*Wave(T+I),1*Beat),V(1.+Beat*.032,1.-Beat*.026,1.+Beat*.025));
        Pose(K(TEXT("CallDrum"),I),V(.29*Beat,0,0),Rot::ZeroRotator,Same(1.+Beat*(Hot||Save?.159:.08)));
        for(int j=0;j<3;j++)
        {
            const bool Patch=(Press||Save)&&j==Dir->Tried;
            bool Active=Save&&Patch;
            FName Plug=K(TEXT("Plug"),I,j);
            Pose(Plug,V(Active?1.3*Wave(13*T):-.2*Wave(6*T+j),0,0),Rot::ZeroRotator,Same(Active?1.24:.84));
            Tint(Plug,Active?0xffda9f:Patch&&Dir->Interference>0?0xc9344b:Hot?0x53b5a4:0x682944,Active?.9f:Hot?.34f:.17f);
        }
    }
}
#undef Z
