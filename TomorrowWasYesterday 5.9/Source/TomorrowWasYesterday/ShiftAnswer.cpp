#include "ShiftPieces.h"
#include "ShiftDraw.h"
#include "Kismet/GameplayStatics.h"
using namespace OfficeSet;
#define Z(A) FString(TEXT(A))

namespace
{
    struct LinePair{const TCHAR *Question,*Self,*Other;};
    const LinePair& VoiceAt(int Part)
    {
        static const LinePair Lines[]={
            {TEXT("请报经办人工号。"),TEXT("林遥。是我。"),TEXT("林……遥。好久没人这样叫我了。")},
            {TEXT("你带了什么来？"),TEXT("还记得你折的那只燕子吗？"),TEXT("左边短一点。它就会绕回来，等你。")},
            {TEXT("接下来，还有什么要我做的？"),TEXT("姐，今天你想做什么？"),TEXT("我想……先把这张表，空着。")}
        };
        return Lines[FMath::Clamp(Part,0,2)];
    }
    FName TalkKey(const TCHAR* Text)
    {return FName(*FString::Printf(TEXT("Line_%08X"),FCrc::StrCrc32(Text)));}
}
void AShiftDirector::TakeHerHand()
{
    if(Current!=EShift::Answer||R.Reply||R.Has("Disengaging"))return;
    Lines.Reset();R.Reply=true;R.Phase=0;Alert=0;
    R.Part=FMath::Clamp(R.Part,0,2);
    CapturePose();StopWalking();PC->SetIgnoreMoveInput(true);PC->SetIgnoreLookInput(true);
    Sound("Paper",.51f);Store();
}

void AShiftDirector::AnswerBeat(float Dt)
{
    const int P=FMath::Clamp(R.Part,0,2);
    const float Before=R.Phase;
    R.Phase+=Dt;
    const auto& Word=VoiceAt(P);
    if(Before<.17f&&R.Phase>=.17f)
    {
        R.Diary.AddUnique(Z("我  ·  ")+Word.Self);
        Sound(TalkKey(Word.Self),.85f,ESoundBus::Dialogue);
        if(P==1)Sound("Paper",.27f);
    }
    if(Before<1.68f&&R.Phase>=1.68f)Say(Z("林遥"),Word.Other,3.21f,TalkKey(Word.Other));
    if(Before<3.08f&&R.Phase>=3.08f)Store();
    if(R.Phase>=5.07f)
    {
        R.Phase=0;
        if(++R.Part>=3)
        {
            R.Reply=false;Shift(EShift::Flight);return;
        }
        Store();return;
    }
    float T=R.Phase;
    const float Hold=Blend(P*5.07f+T,0,7);
    double Drift=Settings->Gentle?0.:InOut(T,.24f,2.18f,3.74f,5.01f);
    double ToHands=Settings->Gentle||P!=1?0.:InOut(T,.1f,1.57f,2.41f,3.6f);
    const V Base(-462.-7.*Hold,245.+12.*Hold,120.-2.*Hold);
    const V Position=Base+V(4.,7.,.75)*Drift;
    const V Target=V(-452.,370.,110.7)+V(-2,3,2.7)*Drift+V(12,-35,-18.)*ToHands;
    SetCam(Position+EyeOffset(),(Target-Position).Rotation(),53.-4.*Drift-4.*Hold);
}
#undef Z
