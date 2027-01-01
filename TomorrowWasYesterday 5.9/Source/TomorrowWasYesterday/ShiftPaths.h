#pragma once
#include "CoreMinimal.h"

namespace OfficePaths
{
    constexpr int32 Roster=3;
    inline const FVector FloorMarks[Roster]={{719,167,3.52},{-52,-117,3.52},{299,195,3.52}};
    inline const FVector DisplaySpot[Roster]={{449,-633,108.2},{-306,-311,85.5},{165,224,27.5}};
    inline const FVector Lookouts[Roster]={{716,72,0},{-153,-138,0},{308,109,0}};
    inline const FVector HomeBase[Roster]={{695.7,108.9,0},{-153,-138,0},{331.7,108.9,0}};
    inline const FVector Counter[Roster]={{449,-581,0},{-306,-257,0},{217,253,0}};
    // Keyed against the eye lead in AN_Window. Close it as her head returns.
    inline bool WindowSeat(float Clock)
    {
        float Phase=FMath::Fmod(Clock,9.f);
        return Phase>=4.5f&&Phase<8.28f;
    }
    inline float UntilWindow(float Clock)
    {
        float Phase=FMath::Fmod(Clock,9.f);
        return Phase<4.5f?4.5f-Phase:13.5f-Phase;
    }
    inline float Arrival(int32 Who){return Who==0?14.36f:Who==1?7.88f:6.23f;}
    inline float CarrySeconds(int32 Who){return Arrival(Who)+1.79f;}
    inline float Turn(int32 Who){return Who==2?-151.f:-90.f;}

    // Traverse by centimetres, independent of the number of path points.
    inline FVector OnPath(const TArray<FVector>& Curve,float T,float& Distance,FRotator& Facing)
    {
        double Sum=0;
        for(int i=1;i<Curve.Num();++i)Sum+=FVector::Dist(Curve[i-1],Curve[i]);
        float U=FMath::Clamp(T,0.f,1.f);
        double Arc=Sum*U;
        Distance=Arc;
        for(int i=1;i<Curve.Num();++i)
        {
            FVector Span=Curve[i]-Curve[i-1];
            double Len=Span.Size();
            if(Arc<=Len||i==Curve.Num()-1)
            {
                FVector Unit=Span.GetSafeNormal2D();
                if(i+1<Curve.Num()&&Len-Arc<24)Unit=FMath::Lerp(Unit,(Curve[i+1]-Curve[i]).GetSafeNormal2D(),.5*(1.-(Len-Arc)/24.));
                if(i>1&&Arc<24)Unit=FMath::Lerp(Unit,(Curve[i-1]-Curve[i-2]).GetSafeNormal2D(),.5*(1.-Arc/24.));
                Facing=Unit.Rotation();
                return Curve[i-1]+Span*FMath::Clamp(Arc/FMath::Max(1.,Len),0.,1.);
            }
            Arc-=Len;
        }
        return Curve.Last();
    }
    inline TArray<FVector> Route(int i,FVector From)
    {
        if(i==0)return {From,{750,108,0},{745,36,0},{649,-75,0},{615,-118,0},{615,-183,0},{536,-213,0},{443,-235,0},{438,-383,0},{442,-519,0},Counter[0]};
        if(i==1)return {From,{-118,-125,0},{-200,-151,0},{-277,-182,0},Counter[1]};
        return {From,{297,236,0},{267,254,0},Counter[2]};
    }
}