#pragma once
#include "ShiftTower.h"

namespace ShiftTower
{
constexpr uint32 China=0xf4e2bc, PageWhite=0xfff7de, Umber=0x583b4b, Binding=0x30395c, Storm=0x435e78;
constexpr uint32 Sleeve=0x244456, Pin=0x98b8bd, Ocean=0x1d8588, PalePool=0x96d0c5, Cord=0xc54a42, Carnation=0xf98053;
constexpr uint32 Sun=0xffbc4c, Neon=0xffda82, Blush=0xe9a493, Ember=0xff713e, Tin=0x6f8d9e, Shade=0x272337;
constexpr uint32 Stores[]={0x247d83,0x334c76,0xb34949,0xe4a33c,0x498798,0x80688c,0x9cbdaf};
inline V U(double x){return {x,0,0};}
inline V Side(double y){return {0,y,0};}
inline V Zed(double z){return {0,0,z};}
inline uint32 Paint(int n){return Stores[n%UE_ARRAY_COUNT(Stores)];}
struct Joinery:Batch
{
    void Round(V Pos,V Size,double Edge,uint32 Dye,double Bevel=0,float Material=-1,int Steps=3);
    void Cable(V A,V B,V C,V D,double R,uint32 Hue,int Count=12,float Material=-1);
    void Belt(double X,double Y,double Width,double Z,double Length,uint32 Dye);
    void Handrail(V A,V B,double Height,uint32 Hue,int Legs=4);
    void Stock(V Base,V Dimensions,int Count,int Seed);
    void Binder(V Base,V Size,uint32 Dye,int I);
    void Station(V Base,V Size,int Style);
    void Chain(V Base,double Height,double W,uint32 Tone);
    void Ticker(V Pos,double Scale,int I);
    void Bay(const Barrier& Item,int Colour);
    void Crest(V P,double Scale,uint32 Hue);
    void DistantOffice(V P,double Width,double Height,uint32 Tone,int I);
    void Paddle(V P,double Width,double Height,int I);
    void Wheels(V P,V Size,uint32 Dye);
    void Wires(V P,V Size,int I);
    void InkMark(V P,V Size,int Count,int Seed);
    void Namecard(V P,double Width,int I);
};
}