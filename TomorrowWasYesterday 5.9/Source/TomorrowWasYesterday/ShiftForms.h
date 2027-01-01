#pragma once
#include "ShiftPieces.h"
#include "ShiftDraw.h"

// Paper and Bakelite pieces mounted in the streamed office. Units are cm.
// Faces on one atlas so the same print can become paper, a peel or a dial.
namespace OfficeForms
{
using namespace OfficeSet;
struct Block
{
    int X,Y,W,H;
    FVector2D Sample(double U,double T)const
    {
        constexpr double Gutter=2.;
        return {(X+Gutter+(W-Gutter*2)*U)/2048.,(Y+Gutter+(H-Gutter*2)*T)/2048.};
    }
};
inline Block Portrait(int I){return {512*(I%4),512*(I/4),512,512};}
inline Block Heading(int I){return {512*(I/4),1024+128*(I%4),512,128};}
inline Block Overlay(int I){return {1024+(I%4)*256,1024+(I/4)*256,256,256};}
inline Block WheelArt(int I){return {256*(I%2),1536+256*(I/2),256,256};}
inline Block PunchCard(int I){return {512+256*(I%2),1536+256*(I/2),256,256};}
inline Block KeyArt(int I){return {1024+256*(I%2),1536+256*(I/2),256,256};}
UProceduralMeshComponent* Printed(AShiftScenery& S,FName ID,USceneComponent* P,V Rest=V::ZeroVector,Rot Rotation=Rot::ZeroRotator);
void PrintFlat(UProceduralMeshComponent* Page,const Block& Tile,double Width,double Height);
void PrintDial(UProceduralMeshComponent* Page,const Block& Tile,double Radius);
void InstallDeputy(AShiftScenery& S);
void Deputy(AShiftScenery& S,float Time);
void InstallCollation(AShiftScenery& S);
void OpenCollation(AShiftDirector& G);
void Collate(AShiftScenery& S,float Dt,float Breath);
void Peel(AShiftDirector& G,int Choice);
void DrawCollation(AShiftDirector& G,FShiftDraw& D);
bool PeelKey(AShiftDirector& G,FKey K);
void PeelDrag(AShiftDirector& G,FVector2D Where);
int PeelHit(AShiftDirector& G,FVector2D Where);
void InstallSprings(AShiftScenery& S);
void OpenSprings(AShiftDirector& G);
void Springs(AShiftScenery& S,float Dt,float Breath);
void Loosen(AShiftDirector& G,int Choice);
void DrawSprings(AShiftDirector& G,FShiftDraw& D);
bool SpringKey(AShiftDirector& G,FKey K);
void Collect(AShiftDirector& G);
bool DirectControl(AShiftDirector& G);
int PartAt(AShiftDirector& G,FVector2D Pixel);
void InstallReeds(AShiftScenery& S,USceneComponent* Root,FName Reed,int I);
void Valves(AShiftScenery& S,float Dt);
void ShowPipes(AShiftDirector& G,FShiftDraw& D);
bool PipeKey(AShiftDirector& G,FKey K);

}