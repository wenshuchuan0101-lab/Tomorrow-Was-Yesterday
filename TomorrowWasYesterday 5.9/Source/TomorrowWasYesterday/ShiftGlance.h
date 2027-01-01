#pragma once
#include "CoreMinimal.h"
class AShiftDirector;
class FShiftDraw;

namespace Margins
{
int Leaf(const AShiftDirector& G);
bool Revisitable(const AShiftDirector& G,FName Key);
void Revisit(AShiftDirector& G,int Row);
bool Read(const AShiftDirector& G);
void Confirm(AShiftDirector& G);
void View(AShiftDirector& G,float Delta);
void Return(AShiftDirector& G);
void Draw(AShiftDirector& G,FShiftDraw& Canvas);
void Toggle(AShiftDirector& G);
void Scrub(AShiftDirector& G,float Delta);
}
