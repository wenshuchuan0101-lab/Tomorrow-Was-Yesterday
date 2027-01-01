#include "ShiftBook.h"
#include "Engine/Texture2D.h"
#include "Framework/Application/SlateApplication.h"
#include "Rendering/SlateRenderer.h"
#include "Styling/SlateBrush.h"

namespace Notebook
{
void Pigment(FShiftDraw& D,UTexture* Image,const TArray<V2>& Pts,const TArray<V2>& UV,
    const TArray<FColor>& Col,const TArray<SlateIndex>& Index)
{
    if(!Index.Num()||!Image||!Image->GetResource())return;
    FSlateBrush Mask;
    Mask.SetResourceObject(Image);
    Mask.DrawAs=ESlateBrushDrawType::Image;
    Mask.ImageType=ESlateBrushImageType::FullColor;
    Mask.Tiling=ESlateBrushTileType::NoTile;
    Mask.SetImageSize(FVector2f(Image->GetSurfaceWidth(),Image->GetSurfaceHeight()));
    auto Handle=FSlateApplication::Get().GetRenderer()->GetResourceHandle(Mask);
    TArray<FSlateVertex> Vert;Vert.Reserve(Pts.Num());
    for(int i=0;i<Pts.Num();i++)
        Vert.Add(FSlateVertex::Make<ESlateVertexRounding::Disabled>(D.Geo.GetAccumulatedRenderTransform(),
            FVector2f(D.Pt(Pts[i].X,Pts[i].Y)),FVector2f(UV[i]),Col[i]));
    FSlateDrawElement::MakeCustomVerts(D.Out,D.Layer++,Handle,Vert,Index,nullptr,0,0);
}
void StoryImage(FShiftDraw& D,UTexture* Image,V2 P,V2 Dims,float Alpha,uint32 Tint)
{
    TArray<V2> Corners{P,P+V2(Dims.X,0),P+Dims,P+V2(0,Dims.Y)};
    FColor C=D.Ink(Tint,Alpha).ToFColorSRGB();
    Pigment(D,Image,Corners,{{0,0},{1,0},{1,1},{0,1}},{C,C,C,C},{0,1,2,0,2,3});
}
void Book::DiaryArt()
{
    for(int i=1;i<=6;i++)
    {
        const FName Item=K(TEXT("Leaf"),i);
        if(!S.Papers.Contains(Item))
        {
            FString Path=FString::Printf(TEXT("/Game/NightShift/Six/T_Leaf%d.T_Leaf%d"),i,i);
            if(auto* Pic=LoadObject<UTexture2D>(nullptr,*Path))S.Papers.Add(Item,Pic);
            else UE_LOG(LogTemp,Error,TEXT("Notebook | missing leaf %d"),i);
        }
    }
}
// Two ribbons share the book's gutter. Curling the free sheet changes its
// depth, exposure and projected width independently along all 36 creases.
void PageCurl(FShiftDraw& D,UTexture* Image,double Flip,double Alpha,double Amount)
{
    if(!Image||Alpha<=.001)return;
    const double W=638.*Amount,H=396.*Amount,Face=FMath::Clamp(Flip*1.05,0.,1.);
    const double Sink=112.*(1.-Alpha);
    for(int Half=0;Half<2;Half++)
    {
        TArray<V2> Pts,UV;
        TArray<FColor> Colours;TArray<SlateIndex> Index;
        constexpr int Columns=39,Rows=9;
        for(int y=0;y<=Rows;y++)
        {
            const double v=double(y)/Rows;
            double X=0,Z=0;
            for(int x=0;x<=Columns;x++)
            {
                const double u=double(x)/Columns;
                const double Curl=Half?UE_PI*Face+FMath::Sin(UE_PI*Face)*(.63*u-.17+.15*v):0.;
                const double Radian=Curl-(.22*FMath::Exp(-8.*u)-.026);
                if(x>0){X+=FMath::Cos(Radian)/Columns;Z+=FMath::Sin(Radian)/Columns;}
                const double Lift=1.+Z*.28;
                const V2 At(800.+(Half?1:-1)*X*W*Lift,452.+(2*v-1)*H*Lift-18.*Z+Sink);
                const double CreaseLight=.964+.033*FMath::Cos(Radian*4.73)-.148*FMath::Exp(-u*17.);
                Pts.Add(At);UV.Add(V2(.5+.499*(Half?1:-1)*u,.001+.998*v));
                Colours.Add(FLinearColor(CreaseLight,CreaseLight,CreaseLight,Alpha).ToFColorSRGB());
                if(y&&x)
                {
                    int i=Pts.Num()-1,k=i-Columns-1;
                    Index.Add(k-1);Index.Add(k);Index.Add(i);
                    Index.Add(k-1);Index.Add(i);Index.Add(i-1);
                }
            }
        }
        Pigment(D,Image,Pts,UV,Colours,Index);
    }
}
void Book::NewJournal(int Page)
{
    if(OnBook())return;
    N.Leaf=Page;N.TurnTo=0;N.Turn=0;N.Read=0;N.Exit=0;
    G.MouseHeld=G.MenuPress=false;G.MarkProgress=0;
    G.DragNode=-1;G.Held.Reset();
    T.Speed=V::ZeroVector;
    G.Sound("Paper",.72f);
    G.Store(false);
}
void Book::ReadJournal()
{
    if(N.Leaf<=0||N.Read<.63f||N.Turn>0||N.Join>0)return;
    N.Turn=.001f;N.TurnTo=N.Leaf==5?6:0;
    G.Sound("Paper",.66f,ESoundBus::FX,1.22f);
}
void Book::Slide(float Dt)
{
    N.Read+=Dt;
    if(N.Turn<=0)return;
    N.Turn+=Dt;
    if(N.Turn>=.91f)
    {
        if(N.TurnTo==6)
        {
            N.Leaf=6;N.TurnTo=0;N.Read=.32f;N.Turn=0;
            Count("BirthdayNote",TEXT("我还留着那天答应回家的纸条。"));
            G.Store(false);
        }
        else G.OpenChapter(Ch+1);
    }
}
void Book::PaintJournal(FShiftDraw& D)
{
    if(!G.StoryReady()&&!G.StudyTip.IsEmpty())
        {D.Line(G.StudyTip,800,389,28);return;}
    const bool Entry=N.Join>0||!G.StoryReady();
    const int Page=Entry?(Ch==6?6:FMath::Max(1,Ch-1)):N.Leaf;
    auto Image=S.Papers.FindRef(K(TEXT("Leaf"),Page)).Get();
    // The birthday page is already flat underneath the turning leaf. Keep
    // its screen pose across the read checkpoint. N.Read remains the original
    // interaction gate, including when this bookmark is restored.
    const double Appear=Ch==5&&Page==6?1.:Inter(N.Read,0,.62);
    const double Turn=N.Turn>0?Inter(N.Turn,.013,.96):FMath::Min(.59f,G.MarkProgress*.67f);
    const double Fold=Entry?1.-Inter(N.Join,.07,.953):Turn;
    const double Recede=Entry?0.:N.Leaf==5?0.:Inter(N.Turn,.436,.935);
    const double Op=Entry?1.-Fold:Appear;
    const double Scale=Entry?1.49+.35*Fold:.49+.51*Appear+Recede*.536;
    D.Haze(786,468,1448,879,.68f*Op,0x1a1526);
    if(Op>.03)
    {
        D.Rect(800-649*Scale,450-406*Scale,1298*Scale,832*Scale,17,0x372f44,.88f*Op);
        D.Rect(800-647*Scale,450-406*Scale,1294*Scale,819*Scale,16,0xa34e43,.98f*Op);
    }
    if(Entry||Recede>0)
    {
        D.Box(0,0,1600,900,0xffefce,Op*(Entry?1.:Recede));
    }
    if(Entry)
    {
        if(Image)PageCurl(D,Image,0,Op*.27,Scale);
        return;
    }
    if(Turn>0)
    {
        auto Next=N.Leaf==5?S.Papers.FindRef("Leaf6").Get():nullptr;
        if(Next)PageCurl(D,Next,0,Op,Scale);
        else D.Rect(797,450-394*Scale,635*Scale,793*Scale,6,0xffedc8,Op);
    }
    if(Image)PageCurl(D,Image,Turn,Op*(1.-Inter(Turn,.59,.996)),Scale);
    if(Turn<.02&&N.Read>.58f)
    {
        double Corner=1376.+4.*Wave(5.*F.Seconds+N.Read*4.);
        D.Cue(TEXT(">"),Corner,774,17.,G.Pointer.X>845.,.88f);
        if(Ask())D.Line(TEXT("从右下角向左翻页  ·  E"),800,849,20,.95f,640);
        else if(N.Read>6.3)D.Cue(TEXT("E"),1320,774,17.,false,.73f);
    }
}
}
