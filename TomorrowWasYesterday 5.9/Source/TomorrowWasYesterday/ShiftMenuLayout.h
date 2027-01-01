#pragma once
#include "ShiftDirector.h"

// Use the same 1600x900 virtual coordinates for drawing and the input event.
// A click can arrive between two Slate paints, especially after a page change.
namespace ShiftMenu
{
struct FRow
{
    double X,Y,W,H;
    bool Contains(const FVector2D& Point) const
    {
        return Point.X>=X&&Point.X<X+W&&Point.Y>=Y&&Point.Y<Y+H;
    }
};
inline int32 Count(EPage Page)
{
    switch(Page)
    {
    case EPage::Main:return 5;
    case EPage::Chapters:case EPage::Pause:return 6;
    case EPage::Confirm:return 2;
    default:return 0;
    }
}
inline FRow Bounds(EPage Page,int32 Index)
{
    switch(Page)
    {
    case EPage::Main:return {117,351.+74.*Index,397,63};
    case EPage::Pause:return {589,263.+76.*Index,421,60};
    case EPage::Chapters:return Index==98?FRow{1001,746,214,54}:FRow{388,213.+85.*Index,823,68};
    case EPage::Confirm:return {503.+324.*Index,499,263,64};
    default:return {};
    }
}
inline bool Enabled(EPage Page,int32 Index,bool HasSave)
{
    return HasSave||!((Page==EPage::Main&&Index==1)||(Page==EPage::Pause&&Index==2));
}
inline int32 Hit(EPage Page,FVector2D Point,bool HasSave)
{
    if(Page==EPage::Chapters&&Bounds(Page,98).Contains(Point))return 98;
    for(int32 i=0;i<Count(Page);++i)
        if(Enabled(Page,i,HasSave)&&Bounds(Page,i).Contains(Point))return i;
    return INDEX_NONE;
}
}
