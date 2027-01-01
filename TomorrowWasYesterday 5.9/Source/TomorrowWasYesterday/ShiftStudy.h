#pragma once
#include "ShiftPieces.h"
#include "ShiftDraw.h"
#include "Camera/CameraActor.h"
#include "Camera/CameraComponent.h"

// A study runs one rule set. The story still owns the room, NPCs, inventory
// and chapter. After a load, Build reads the snapshot without triggering rewards.
namespace ShiftStudy
{
    using namespace OfficeSet;
    struct Instrument
    {
        AShiftDirector& G;
        AShiftScenery& S;
        FShiftStudy& F;
        explicit Instrument(AShiftDirector& Dir):G(Dir),S(*Dir.Set),F(Dir.R.Study){}
        virtual ~Instrument()=default;
        virtual int Chapters() const=0;
        virtual void Setup(){}
        virtual void Stage(bool Construct)=0;
        virtual void Draw(FShiftDraw& D)=0;
        virtual void Act(int32 Code)=0;
        virtual void Key(FKey K)=0;
        virtual void Time(float Dt){}
        virtual void Next()
        {
            if(F.Scene+1>=Chapters()){G.StudyDone();return;}
            ++F.Scene;
            G.StudySetup();
        }
        void Save(){G.RequestSave(.075f);}
        void Move(int Code,float Seconds,FName Effect="Paper")
        {
            G.StudyAction=Code;G.ActionClock=Seconds;
            G.StudyCooldown=Seconds;
            if(!Effect.IsNone())G.Sound(Effect,.69f);
            G.StudyTip.Reset();
        }
        float Lerp() const{return G.StudyCooldown>.0001f?1.f-G.ActionClock/G.StudyCooldown:1.f;}
        bool Assist()const{return G.Settings->Assist;}
        static bool Go(FKey K){return K==EKeys::Enter||K==EKeys::SpaceBar||K==EKeys::E||K==EKeys::J;}
        static int Step(FKey K)
        {
            if(K==EKeys::W||K==EKeys::Up||K==EKeys::Left||K==EKeys::A)return -1;
            if(K==EKeys::S||K==EKeys::Down||K==EKeys::Right||K==EKeys::D)return 1;
            return 0;
        }
        static int Digit(FKey K)
        {
            const FKey Codes[]={EKeys::One,EKeys::Two,EKeys::Three,EKeys::Four,EKeys::Five,EKeys::Six,EKeys::Seven,EKeys::Eight};
            for(int I=0;I<8;++I)if(K==Codes[I])return I;
            return -1;
        }
        void Mark(FString Who,FString Words)
        {
            G.R.Diary.AddUnique(Who+TEXT("  ·  ")+Words);
        }
        void Win(FString Speaker,FString Words)
        {
            if(F.Cleared)return;
            F.Cleared=true;
            G.StudyTip.Reset();
            Mark(Speaker,Words);G.Sound("Chime",.62f);Save();
        }
        void InnerCamera(V Where,V Look,float Fov)const
        {
            S.FocusCamera(S.Studio+Where,S.Studio+Look,Fov);
        }
        V World(FName ID)const
        {
            auto* Item=S.Parts.FindRef(ID).Get();
            return Item?Item->GetComponentLocation():S.Studio;
        }
    };
    TUniquePtr<Instrument> MakeLiftHouse(AShiftDirector&);
    TUniquePtr<Instrument> MakeCable(AShiftDirector&);
}
