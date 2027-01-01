#pragma once
#include "ShiftDirector.h"
#include "ShiftOffice.h"
#include "GameFramework/PlayerController.h"

namespace OfficeCounter
{
// The chair camera belongs to the original desk. Only take over its pointing
// during close examination. Leave the room, robot and other props to the BP.
inline bool Reading(const AShiftDirector& G)
{
    if(G.Current!=EShift::Trial&&G.Current!=EShift::Duty)return false;
    return G.GetStage()==6 && !G.Memory();
}
inline bool Enlarged(const AShiftDirector& G)
{
    return G.Settings->Assist||G.Settings->Large;
}
inline double ButtonY(const AShiftDirector& G)
{
    return Enlarged(G)?515.:329.;
}
inline int Point(const AShiftDirector& G,FVector2D Location)
{
    const int Phase=OfficeBP::Number(G.Story,"DocumentPhase");
    if(Phase==0||Phase==4)return -1;
    if(G.Current==EShift::Duty&&G.R.Work)return -1;
        FVector O,D;
    int W=0,H=0;
    G.PC->GetViewportSize(W,H);
    if(W<1||H<1||!G.PC->DeprojectScreenPositionToWorld(Location.X*W/1600.,Location.Y*H/900.,O,D)||D.Z>-.05)return -1;
    auto Cross=[&](double Z){return O+D*((Z-O.Z)/D.Z);};
    // Pile, ink pad, knob and the engraved circle. Never query a generic
    // crosshair trace here. That would hit whatever is behind the paper.
    const FVector Pile=Cross(79.52)-FVector(625.3,416.8,79.52);
    if(FMath::Abs(Pile.X)<12.65&&FMath::Abs(Pile.Y)<8.7)return 301;
    if(Phase!=1)return -1;
    const FVector Pad(626,377.4,78.88);
    if(FVector::Dist2D(Cross(Pad.Z),Pad)<4.5)return 302;
    for(double Z:{81.,83.,85.,87.})
        if(FVector::Dist2D(Cross(Z),Pad)<2.72)return 302;
    if(FVector::Dist2D(Cross(77.88),FVector(635,390.9,77.88))<3.25)return 302;
    return -1;
}
}
