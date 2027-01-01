#include "ShiftPieces.h"
#include "Engine/StaticMesh.h"
#include "Engine/StaticMeshActor.h"
#include "Engine/Texture2D.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "Materials/MaterialInterface.h"
#include "Engine/Texture.h"
using namespace OfficeSet;

namespace OfficeSet
{
namespace
{
    const FName Layer=TEXT("屏幕内容");
    FName DisplayId(bool Below,int Row){return K(Below?TEXT("OfficeDown"):TEXT("OfficeUp"),Row);}
    UTexture* Picture(UMaterialInterface* Mat)
    {
        UTexture* Ink=nullptr;
        if(IsValid(Mat))Mat->GetTextureParameterValue(FMaterialParameterInfo(Layer),Ink);
        return Ink;
    }
    void Graphic(UMaterialInstanceDynamic* Surface,const FString& Art)
    {
        if(!IsValid(Surface))return;
        const FString Name=TEXT("T_")+Art;
        UTexture* Current=Picture(Surface);
        if(IsValid(Current)&&Current->GetName()==Name)return;
        if(auto* Ink=LoadObject<UTexture2D>(nullptr,*(TEXT("/Game/NightShift/Monitor/")+Name+TEXT(".")+Name)))
            Surface->SetTextureParameterValue(Layer,Ink);
    }
    FString Inbox(int Page){return TEXT("Inbox0")+FString::FromInt(Page);}
    // Never change the art of an already authored display. Keep its original
    // parent, nits, tint, mix and click/fullscreen Blueprint as-is.
    void Screen(AShiftScenery& S,UStaticMeshComponent* Mesh,bool Below,int Row)
    {
        if(!Mesh)return;
        auto* Base=Mesh->GetMaterial(0);
        UTexture* Ink=Picture(Base);
        if(!IsValid(Ink)||Ink->GetFName()!="T_Screen_Blank")return;
        auto* Live=Mesh->CreateDynamicMaterialInstance(0,Base);
        if(!Live)return;
        const FName Id=DisplayId(Below,Row);
        S.Paints.Add(Id,Live);
        S.Homes.Add(Id,Mesh->GetComponentLocation());
        Graphic(Live,Row==9?FString(TEXT("NewStaff")):Row==8?Inbox(Below?5:0):TEXT("Station0")+FString::FromInt(Row));
        UE_LOG(LogTemp,Display,TEXT("NightShift | Screen %s %s"),*Id.ToString(),*GetNameSafe(Picture(Live)));
    }
}
void FurnishDisplays(AShiftScenery& S,bool Below)
{
    if(!Below)
    {
        for(int Row=1;Row<=9;Row++)
        {
            auto* Display=Tagged(S.GetWorld(),K(TEXT("OfficeScreenContent0"),Row));
            if(IsValid(Display))Screen(S,Display->FindComponentByClass<UStaticMeshComponent>(),false,Row);
        }
    }
    else
    {
        // The original inner set has no screen tags. Only touch a matching
        // face on a monitor in that sublevel, at its surface counterpart.
        for(TActorIterator<AStaticMeshActor> It(S.GetWorld());It;++It)
        {
            if(It->GetLevel()!=S.InnerRoot->GetLevel())continue;
            V Point=It->GetActorLocation()-S.Mount;
            if(FMath::Abs(Point.Z-107.85)>.4)continue;
            for(int Row=1;Row<=8;Row++)
            {
                if(V::DistSquared(Point,S.Homes.FindRef(DisplayId(false,Row)))>.16)continue;
                Screen(S,It->GetStaticMeshComponent(),true,Row);
            }
        }
    }
    S.Times.Remove("BoardPhase");
}
void RefreshDisplays(AShiftScenery& S)
{
    AShiftDirector& D=*S.Dir;
    const EShift Step=D.Current;
    int Page=(Step<EShift::Trial)?0:Step<EShift::BlueCopy?1:Step<EShift::Pocket?2:
        Step<EShift::Dispatch?3:Step<EShift::FirstBlink?4:Step<EShift::Answer?5:6;
    const bool Prize=D.R.Has("WagePaid");
    const int32 Version=Page+10*Prize+1;
    if(S.Times.FindRef("BoardPhase")==Version)return;
    S.Times.Add("BoardPhase",Version);
    Graphic(S.Paints.FindRef(DisplayId(false,8)),Inbox(Page));
    Graphic(S.Paints.FindRef(DisplayId(false,9)),Prize?TEXT("Prize"):TEXT("NewStaff"));
    Graphic(S.Paints.FindRef(DisplayId(true,8)),Inbox(Page<6?5:6));
}
}
