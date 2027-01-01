#pragma once
#include "ShiftStationery.h"
namespace ShiftTower
{
using namespace OfficePress;
using namespace ShiftStudy;
constexpr double Stride=123.;
constexpr double HipRadius=30.;
constexpr double First=1280., Second=2740.;
constexpr double LeftEdge=-866.,RightEdge=866.;
constexpr double Top[3]={0,First,Second};
constexpr double Pit[]={2710.,6380.};
constexpr double StopY[]={-372.,361.};
const V2 Limits0(-650.,2380.),Limits1(3040.,6050.),Limits2(6710.,10160.);
const V2 Bounds[]={Limits0,Limits1,Limits2};
const V TaskSpot[]={{1288,359,0},{4600,-434,First},{9610,0,Second}};
const V WatchPosition[]={{2430,225,564},{6060,-276,First+542},{9910,0,Second+563}};
const V Home[]={{0,0,0},{3220,-371,First},{6895,361,Second}};
enum class EType : uint8 {Stock,Desk,Trolley,Roll,Spindle,Weight,Screen,Clock};
struct Barrier
{
    V Foot;
    V Size;
    EType Type;
    float Phase=0;
    V At(float Seconds)const;
};
// Coordinates are shared by scenery, navigation, line of sight and the camera.
TConstArrayView<Barrier> Bays(int I);
V Cage(int I,float Progress);
float Duration(int I);
float Rise(float U);
struct Hall final : Instrument
{
    FOfficeTrip& T;
    Hall(AShiftDirector& Dir):Instrument(Dir),T(F.Trip){}
    int Chapters()const override{return 1;}
    int Deck()const{return FMath::Clamp(T.Stage,0,2);}
    bool Waiting()const{return T.Latch>0||T.Pause>0;}
    bool Riding()const{return T.Fly;}
    bool Collected()const{return (T.Picked&(1<<Deck()))!=0;}
    bool OnLift()const;
    bool NearLever()const;
    bool FreeToAct()const;
    V Destination()const;
    double Level()const;
    double AllowedTime()const;
    int Eye()const;
    int BellCount()const;
    float Iris()const;
    bool Occluded(V A,V B,int I,float Seconds)const;
    bool SafeAt(V Body)const;
    V Collide(V P,V Delta)const;
    V Frame(V From,V Want)const;
    void Setup() override;
    void Time(float Dt) override;
    void Key(FKey Key0) override;
    void Act(int32 N) override;
    void Draw(FShiftDraw& D) override;
    void Stage(bool Build) override;
    void Motion(float Dt);
    void Release();
    void Scan(float Dt,bool Stepping);
    void TakeLift();
    void Travel(float Dt);
    void Recover(bool Alarm);
    void Sunlight();
    void BuildSet();
    void SetCrew();
    void Direct();
    void Operate();
    void MakeCar(int I);
    void MakeStation(int I);
    void Decorate(int I);
    void Backdrop();
    void SkyTraffic();
    void MakeWatchman(int I);
    void BuildCargo();
    void MakeCard();
    void DrawStaff();
    void Lens(float Dt);
};
}