#include "ShiftStationery.h"
#include "ShiftPaperMesh.h"
#include "ProfilingDebugging/CsvProfiler.h"
#include "Components/SkyAtmosphereComponent.h"
namespace OfficePress
{
bool UseDaybook(const AShiftScenery& S);
void SheetFinish(AShiftScenery& S,bool Enter);
void PaintSun(AShiftScenery& S,V Local);
static void IsolateAir(AShiftScenery& S)
{
    // Do not let the real office sky wash out the tiny book landscape.
    // Hold the original value for this play session only; FoldSet reinstates it.
    for(TActorIterator<ASkyAtmosphere> It(S.GetWorld());It;++It)
    {
        auto* A=It->GetComponent();
        if(!A||A->AerialPerspectiveStartDepth>=1.1f)continue;
        const FName Tag=Key(A->GetFName(),TEXT("_sky"),A->GetUniqueID());
        if(!S.Times.Contains(Tag))S.Times.Add(Tag,A->AerialPerspectiveStartDepth);
        A->SetAerialPerspectiveStartDepth(1.1f);
    }
}
void StartInk(AShiftScenery& S)
{
    IsolateAir(S);
    const bool StorySet=S.SceneKey>=902&&S.SceneKey<=906;
    UMaterialInterface* Master=LoadObject<UMaterialInterface>(nullptr,S.SceneKey==902?TEXT("/Game/NightShift/LateCoin/M_Daylight.M_Daylight"):StorySet?TEXT("/Game/NightShift/Press/M_PaperTheatre.M_PaperTheatre"):S.SceneKey==716?TEXT("/Game/NightShift/Press/M_DayShift.M_DayShift"):S.Dir&&S.Dir->R.Study.Id=="Bearer"?TEXT("/Game/NightShift/Press/M_Vestibule.M_Vestibule"):S.Dir&&S.Dir->R.Study.Id=="Ledger"?TEXT("/Game/NightShift/Press/M_Countersign.M_Countersign"):S.Dir&&S.Dir->R.Study.Id=="Rota"?TEXT("/Game/NightShift/Press/M_ShiftKeys.M_ShiftKeys"):UseDaybook(S)?TEXT("/Game/NightShift/Press/M_Daybook.M_Daybook"):TEXT("/Game/NightShift/Press/M_Stationery.M_Stationery"));
#if WITH_EDITOR
    // A freshly imported palette can still be compiling when the editor
    // continues a save inside the miniature. Don't flash the default checker.
    if(Master&&Master->IsCompiling())Master->EnsureIsComplete();
#endif
    S.InkPass=Master?UMaterialInstanceDynamic::Create(Master,S.EchoRoot):nullptr;
    if(StorySet&&S.InkPass)
    {
        S.InkPass->SetVectorParameterValue("StageSpace",FLinearColor(S.Studio.X,S.Studio.Y,S.Studio.Z));
        S.InkPass->SetScalarParameterValue("PaintIndex",S.SceneKey-900.f);
    }
    if(UseDaybook(S))
    {
        SheetFinish(S,true);
        if(S.Dir&&S.InkPass&&S.SceneKey!=716)
        {
            // Fibre: near chroma falloff, distant chroma falloff, air separation.
            // Linear tints keep the coloured shadows and pale warm paper distinct.
            FLinearColor Sky(.95f,.986f,1.101f),Paper(1.023f,1.013f,.98f),Fibre(.17f,.147f,.77f);
            const FName Stage=S.Dir->R.Study.Id;
            if(Stage=="LiftHouse")
            {
                Sky=FLinearColor(.929f,.982f,1.127f);
                Paper=FLinearColor(1.055f,1.013f,.969f);
                Fibre=FLinearColor(.152f,.184f,.82f);
            }
            else if(Stage=="HourBank")
            {
                Sky=FLinearColor(.90f,.953f,1.13f);
                Paper=FLinearColor(1.045f,1.012f,.95f);
                Fibre=FLinearColor(.083f,.187f,.85f);
            }
            else if(Stage=="Portrait")
            {
                Sky=FLinearColor(.896f,1.05f,1.119f);
                Paper=FLinearColor(1.046f,1.042f,1.006f);
                Fibre=FLinearColor(.101f,.104f,.96f);
            }
            else if(Stage=="Banquet")
            {
                Sky=FLinearColor(.904f,.946f,1.132f);
                Paper=FLinearColor(1.019f,1.032f,.987f);
                Fibre=FLinearColor(.191f,.189f,.76f);
            }
            else if(Stage=="Imprint")
            {
                Sky=FLinearColor(.891f,1.025f,1.12f);
                Paper=FLinearColor(1.045f,1.021f,1.f);
                Fibre=FLinearColor(.095f,.09f,.69f);
            }
            else if(Stage=="Ledger"||Stage=="Rota")
            {
                Sky=FLinearColor(.917f,.971f,1.132f);
                Paper=FLinearColor(1.042f,.984f,.943f);
                Fibre=FLinearColor(.198f,.177f,.73f);
            }
            if(Stage!="Bearer")
            {
                S.InkPass->SetVectorParameterValue("SkyDye",Sky);
                S.InkPass->SetVectorParameterValue("PaperDye",Paper);
                S.InkPass->SetVectorParameterValue("Fibre",Fibre);
            }
        }
    }
    ensureMsgf(IsValid(S.InkPass),TEXT("Missing office press material"));
}
void Grade(AShiftScenery& S,V Person,float H,float Height,V Sun,float Density)
{
    // Restores may finish streaming the sky a few frames after the miniature.
    IsolateAir(S);
    auto* M=S.InkPass.Get();if(!M)return;
    auto P=Person+S.Studio;
    M->SetVectorParameterValue("Hero",FLinearColor(P.X,P.Y,P.Z));
    M->SetScalarParameterValue("Hour",H);
    M->SetScalarParameterValue("Density",Density);
    M->SetScalarParameterValue("Lift",Height);
    if(UseDaybook(S))PaintSun(S,Person);
    M->SetVectorParameterValue("Sunward",FLinearColor(Sun.X,Sun.Y,Sun.Z));
}
void Batch::Finish(AShiftScenery& S,FName Name,USceneComponent* Parent,V Where,Rot Facing)
{
    if(Vert.IsEmpty()||!S.EchoRoot)return;
    CSV_SCOPED_TIMING_STAT_EXCLUSIVE(OfficeUpload);
    // Only immutable scenery uses the compact vertex stream. Preserve the
    // two horizon components used to match materials across the last dissolve.
    const bool InStory=S.SceneKey==700||S.SceneKey==714||S.SceneKey==716||(S.SceneKey>=902&&S.SceneKey<=906);
    bool UseSheet=InStory&&Vert.Num()>=1500&&Name!="GlassSea"&&Name!="DawnAtSill"
        &&Norm.Num()==Vert.Num()&&Print.Num()==Vert.Num()&&Surface.Num()==Vert.Num()&&Tones.Num()==Vert.Num()
        &&Tri.Num()>0&&Tri.Num()%3==0;
#if !UE_BUILD_SHIPPING
    static const bool ForceOriginal=FParse::Param(FCommandLine::Get(),TEXT("StoryOriginalBuffers"));
    UseSheet&=!ForceOriginal;
#endif
    if(UseSheet)
    {
#if DO_CHECK
        for(int32 I:Tri)check(I>=0&&I<Vert.Num());
#endif
        auto* Sheet=NewObject<UShiftPaperMesh>(S.EchoRoot);
        Sheet->TakeSheet(*this);
        Sheet->SetRelativeLocationAndRotation(Where,Facing);
        Sheet->SetMaterial(0,S.InkPass);
        S.Track(Sheet,Name,Parent);
        Local({});Family=0;Ambient=1;
        return;
    }
    UProceduralMeshComponent* M=NewObject<UProceduralMeshComponent>(S.EchoRoot);
    M->bUseAsyncCooking=false;
    M->SetCastShadow(false);
    // The printed stage uses a two-sided unlit material and its own local
    // illumination. Its decorative geometry is never sampled by office rays.
    M->SetVisibleInRayTracing(false);
    M->SetCanEverAffectNavigation(false);
    M->SetCollisionEnabled(ECollisionEnabled::NoCollision);
    M->SetRelativeLocationAndRotation(Where,Facing);
    M->CreateMeshSection(0,Vert,Tri,Norm,Print,Surface,{},{},Tones,{},false);
    M->SetMaterial(0,S.InkPass);S.Track(M,Name,Parent);
    Vert.Reset();Tri.Reset();Norm.Reset();Print.Reset();Surface.Reset();Tones.Reset();
    Local({});Family=0;Ambient=1;
}
namespace
{
    V2 UV(int T,double U,double W)
    {
        constexpr double Margin=10./512.;
        return V2(T%8+Margin+(1-2*Margin)*U,T/8+Margin+(1-2*Margin)*W)/8.;
    }
    bool Mask(int Tile){return (Tile>0&&Tile<=24)||Tile>=48;}
    FColor PaperTint(uint32 Tone){return FColor(uint8(Tone>>16),uint8(Tone>>8),uint8(Tone),255);}
}
void Batch::Face(V A,V B,V C,V D,uint32 Color,int Tile,float Gain,float Mode,V2 A0,V2 D0)
{
    int J=Vert.Num();
    V N=Frame.TransformVectorNoScale(((B-A)^(D-A)).GetSafeNormal(1e-8,V::UpVector));
    auto T=PaperTint(Color);
    V2 Shade(Mode<0?(Mask(Tile)?1:Family):Mode,Ambient*Gain);
    for(V P:{A,B,C,D})
    {
        Vert.Add(Frame.TransformPosition(P));Norm.Add(N);
        Tones.Add(T);Surface.Add(Shade);
    }
    Print.Add(UV(Tile,A0.X,A0.Y));Print.Add(UV(Tile,D0.X,A0.Y));
    Print.Add(UV(Tile,D0.X,D0.Y));Print.Add(UV(Tile,A0.X,D0.Y));
    Tri.Append({J,J+1,J+2,J,J+2,J+3});
}
void Batch::Triangle(V A,V B,V C,uint32 Color,float Gain,float Mode)
{
    int J=Vert.Num();
    V N=Frame.TransformVectorNoScale(((B-A)^(C-A)).GetSafeNormal(1e-8,V::UpVector));
    for(V P:{A,B,C})
    {
        Vert.Add(Frame.TransformPosition(P));Norm.Add(N);
        Tones.Add(PaperTint(Color));Surface.Add(V2(Mode<0?Family:Mode,Gain*Ambient));Print.Add(UV(0,.5,.5));
    }
    Tri.Append({J,J+1,J+2});
}
void Batch::Block(V Center,V Size,uint32 Color,int Top,int Side,float Gain)
{
    V A(Size.X*.5,0,0),B(0,Size.Y*.5,0),C(0,0,Size.Z*.5);
    V P=Center+C,Q=Center-C;
    Face(P+A-B,P+A+B,P-A+B,P-A-B,Color,Top,Gain);
    Face(P-A-B,P-A+B,Q-A+B,Q-A-B,Color,Side,Gain*.97f);
    Face(P+A+B,P+A-B,Q+A-B,Q+A+B,Color,Side,Gain*.91f);
    Face(P-A+B,P+A+B,Q+A+B,Q-A+B,Color,Side,Gain*.92f);
    Face(P+A-B,P-A-B,Q-A-B,Q+A-B,Color,Side,Gain*.965f);
    Face(Q-A-B,Q-A+B,Q+A+B,Q+A-B,Color,0,Gain*.84f);
}
void Batch::Slate(V Center,double Width,double Height,int Tile,uint32 Tone,float Gain)
{
    V B(0,Width*.5,0),C(0,0,Height*.5);
    Face(Center+C-B,Center+C+B,Center-C+B,Center-C-B,Tone,Tile,Gain);
}
void Batch::Tube(V A,V B,double Base,double Tip,uint32 Color,float Mode,int N,bool Caps)
{
    V T=(B-A).GetSafeNormal();
    if(T.IsNearlyZero())return;
    V Side,Up;
    T.FindBestAxisVectors(Side,Up);
    V Prev=Side;
    for(int I=1;I<=N;++I)
    {
        double W=UE_TWO_PI*I/N;
        V Next=Side*FMath::Cos(W)+Up*FMath::Sin(W);
        Face(A+Prev*Base,A+Next*Base,B+Next*Tip,B+Prev*Tip,Color,0,1.f,Mode);
        if(Caps)
        {
            Triangle(A,A+Next*Base,A+Prev*Base,Color,.95f,Mode);
            Triangle(B,B+Prev*Tip,B+Next*Tip,Color,1,Mode);
        }
        Prev=Next;
    }
}
void Batch::Ellipse(V Center,V Size,uint32 Color,float Mode,int Side,int Rows)
{
    for(int J=0;J<Rows;++J)
    {
        const double B=UE_PI*(.5-double(J)/Rows),C=B-UE_PI/Rows;
        auto Pt=[&](double Alpha,double Beta){return Center+Size*.5*About(Alpha,FMath::Cos(Beta),FMath::Sin(Beta));};
        for(int I=0;I<Side;++I)
        {
            const double A=I*UE_TWO_PI/Side,D=A+UE_TWO_PI/Side;
            if(!J)Triangle(Pt(A,B),Pt(D,C),Pt(A,C),Color,1,Mode);
            else if(J==Rows-1)Triangle(Pt(A,B),Pt(D,B),Pt(A,C),Color,1,Mode);
            else Face(Pt(A,B),Pt(D,B),Pt(D,C),Pt(A,C),Color,0,1,Mode);
        }
    }
}
void Batch::Loop(V Center,double Major,double Small,uint32 Color,int Count,float Mode)
{
    for(int I=0;I<Count;++I)
    {
        double A=UE_TWO_PI*I/Count,D=A+UE_TWO_PI/Count;
        for(int J=0;J<6;++J)
        {
            const double B=J*UE_PI/3.,C=B+UE_PI/3.;
            auto Pt=[&](double Alpha,double Beta){return Center+About(Alpha,Major+Small*FMath::Cos(Beta),Small*FMath::Sin(Beta));};
            Face(Pt(A,B),Pt(D,B),Pt(D,C),Pt(A,C),Color,0,1,Mode);
        }
    }
}
void Batch::Sheet(V Base,double Depth,double Width,int Tile,double Camber,uint32 Dye,int N)
{
    auto Point=[&](double R,double V0)
    {
        return Base+V((.5-V0)*Depth,(R-.5)*Width,Camber*(1.-FMath::Cos(V0*UE_PI*.9)));
    };
    for(int I=0;I<N;++I)
    {
        double A=double(I)/N,B=double(I+1)/N;
        Face(Point(0,A),Point(1,A),Point(1,B),Point(0,B),Dye,Tile,1,-1,{0,A},{1,B});
    }
}
void Batch::Label(V Where,double Width,double Height,int Tile,uint32 Col)
{
    V U(Width*.5,0,0),R(0,Height*.5,0);
    Face(Where+U-R,Where+U+R,Where-U+R,Where-U-R,Col,Tile);
}
void Batch::Volume(V Base,V Size,int Jacket,int Detail,double Curve,int Paper)
{
    double L=Size.X*.5,W=Size.Y*.5,H=Size.Z;
    int Design=(Jacket%12+12)%12;
    uint32 Tone=Cover(Design);
    if(Detail<1)
    {
        Block(Base-AtZ(.55*H),{2*L-.03*W,W*1.92,.79*H},0xdde0e6,0,30,.78f);
        Block(Base-AtZ(.077*H),{2*L,2*W,.154*H},Tone,Jacket%7==0?1+Design:0);
        Block(Base+V(-L,0,-.55*H),{H*.17,W*2,.9*H},Tone);
        return;
    }
    // Cloth hinge, rounded shoulders, and a slightly proud lip above each
    // signature. The walking surface stays almost planar on the lifts.
    const double Skin=H*.073,Gutter=FMath::Min(19.,.03*W);
    const int Cuts=Detail==1?4:11;
    const double Rib=.028*L;
    auto Stock=[&](double U,double V0,double Height,double Inset)
    {
        const double X=(.5-V0)*(2*L-Inset*2);
        const double Y=(U-.5)*(2*W-Inset*2);
        const double Warp=FMath::Cos(U*UE_TWO_PI+.48)+.23*FMath::Sin(4*U)-.24*V0;
        return Base+V(X,Y,-Height+Curve*W*Warp);
    };
    auto End=[&](double U,double T0)
    {
        const double Bulge=.13*H*FMath::Sin(T0*UE_PI);
        return Stock(U,1,Skin+(H-2*Skin)*T0,0)-V(Bulge,0,0);
    };
    for(int I=0;I<Cuts;++I)
    {
        double U=double(I)/Cuts,V0=double(I+1)/Cuts;
        auto Cut=[&](double Level,int Tile,uint32 Col,double R0,double R1,double Fall,float Strength=1.f)
        {
            V P=Stock(U,R0,Level,0),Q=Stock(V0,R0,Level,0);
            P.Z-=Fall;Q.Z-=Fall;
            Face(P,Q,Stock(V0,R1,Level,0),Stock(U,R1,Level,0),Col,Tile,Strength,-1,{U,R0},{V0,R1});
        };
        const int CoverTile=Paper?Paper:(Detail==1||(Detail==3&&Jacket%3))?0:1+Design;
        const uint32 Cloth=Paper?Pure:Tone;
        Cut(0,CoverTile,Cloth,0,.939,0);
        Face(Stock(U,.939,0,0),Stock(V0,.939,0,0),Stock(V0,.957,.25*Skin,0),Stock(U,.957,.25*Skin,0),
             Cloth,CoverTile,.78f,-1,{U,.939},{V0,.957});
        Cut(0,CoverTile,Cloth,.957,.974,Skin*.25,.87f);
        Cut(0,CoverTile,Cloth,.974,1,0);
        Cut(H,0,Tone,0,1,0,.69f);
        for(double M:{0.,1.})
        {
            for(double T0:{0.,H-Skin})
            {
                V AA=Stock(U,M,T0,0),BB=Stock(V0,M,T0,0);
                V CC=Stock(V0,M,T0+Skin,0),DD=Stock(U,M,T0+Skin,0);
                V J=V((M>.5?-1.:1.)*Skin*.19,0,0);
                V P=FMath::Lerp(AA,DD,.33)+J,Q=FMath::Lerp(BB,CC,.33)+J;
                Face(AA,BB,Q,P,Mix(Tone,Cotton,.17f));
                Face(P,Q,CC,DD,Tone,0,T0<1?.79f:.65f);
                Face(DD,CC,Stock(V0,M,T0+Skin,Gutter),Stock(U,M,T0+Skin,Gutter),Tone,0,.68f);
            }
        }
        Face(Stock(U,0,Skin,Gutter),Stock(V0,0,Skin,Gutter),Stock(V0,0,H-Skin,Gutter),Stock(U,0,H-Skin,Gutter),Cotton,30,.89f,-1,{U,0},{V0,1});
        int Rounds=Detail>1?6:3;
        for(int K0=0;K0<Rounds;K0++)
        {
            double T0=double(K0)/Rounds,T1=double(K0+1)/Rounds;
            Face(End(U,T0),End(V0,T0),End(V0,T1),End(U,T1),Tone,Detail==2?13+Design:0,1.f-float(.26*T0),-1,{U,(198.+96*T0)/492.},{V0,(198.+96*T1)/492.});
        }
    }
    for(double U:{0.,1.})
    {
        double Dir=U==0?-1.:1.;
        const int Stack=Detail>1?7:3;
        V Edge(0,Dir,0);
        auto Sheaf=[&](double T0,double V0,double Offset)
        {
            return Stock(U,V0,Skin+(H-2*Skin)*T0,Gutter)+Edge*Offset;
        };
        double Prev=0;
        for(int J=0;J<Stack;J++)
        {
            double T0=double(J)/Stack,T1=double(J+1)/Stack;
            double Shift=.29*Gutter*(1.+FMath::Sin(J*17.+Design+Dir));
            if(J>0)Face(Sheaf(T0,0,Prev),Sheaf(T0,1,Prev),Sheaf(T0,1,Shift),Sheaf(T0,0,Shift),0xd4c9ba,0,.76f);
            Face(Sheaf(T0,0,Shift),Sheaf(T0,1,Shift),Sheaf(T1,1,Shift),Sheaf(T1,0,Shift),J%3?0xfffaea:0xf6ede3,30,.95f-J*.028f,-1,{0,T0},{1,T1});
            Prev=Shift;
        }
        for(double T0:{0.,H-Skin})
        {
            V Q=Stock(U,0,T0,0),P=Stock(U,1,T0,0);
            Face(Q,P,P-AtZ(Skin),Q-AtZ(Skin),Tone,0,T0<1?1.f:.72f);
            Face(Q-AtZ(Skin),P-AtZ(Skin),Stock(U,1,T0+Skin,Gutter),Stock(U,0,T0+Skin,Gutter),Tone,0,.51f);
        }
        // Close off the semicircular spine at either end.
        for(int J=0;J<6;J++)
        {
            const V P=Stock(U,1,H*.5,0)+V(Gutter,0,0);
            Triangle(P,End(U,J/6.),End(U,(J+1)/6.),Tone,.73f);
        }
        Face(Stock(U,1,Skin,0),Stock(U,1,H-Skin,0),Stock(U,1,H-Skin,Gutter),Stock(U,1,Skin,Gutter),Tone,0,.73f);
        if(Detail>1)
        {
            for(int i=0;i<3;++i)
            {
                const double Center=.21+.23*i+.081*FMath::Sin(Design*5.+i);
                const uint32 Swatches[]={0xf64c68,0x45b9ff,0xc0e85a,0xffb93b,0x59e5ca};
                const V Tag=Sheaf(.16+.21*i,Center,0);
                const double H0=Rib*1.83,R0=W*(.119+.047*FMath::Cos(Design+i*17.));
                Block(Tag+Edge*R0*.4,{H0*2,R0,3.4},Swatches[(Design+i)%5]);
                Block(Tag+Edge*R0*.62+AtZ(2.5),{H0,4,1.5},Cotton);
            }
        }
    }
    if(Detail==2&&Curve>.015&&(Design%3==1))
    {
        // A loose sheet peels away from between sections instead of lying flat.
        for(int Sign:{-1,1})
        {
            V R(0,Sign,0);
            double In=Sign>0?.39:.70;
            V Ref=Stock(Sign>0?1.:0.,In,H*.44,Gutter*1.3);
            auto Curl=[&](double U,double V0)
            {
                double Lift=H*(.31*FMath::Sin(V0*3.81)-.42*V0*V0);
                return Ref+V((.5-U)*.82*L+.075*W*V0,0,Lift)+R*(W*.54*V0);
            };
            for(int J=0;J<7;J++)
            {
                double A=J/7.,C=(J+1)/7.;
                Face(Curl(0,A),Curl(1,A),Curl(1,C),Curl(0,C),Cotton,25+(Design+2+Sign)%5,.93f,0,{0,A},{1,C});
            }
        }
    }
}

void Batch::Pen(V A,V B,double R,uint32 Color,int Type)
{
    V T=B-A;
    auto Parts=[&](double L,double H,double R1,double R2,uint32 C,float Mode=-1,int N=16)
    {Tube(A+T*L,A+T*H,R1*R,R2*R,C,Mode,N);};
    Parts(.05,.80,1,1,Color,-1,Type==1?6:16);
    if(Type==1)
    {
        Parts(.8,.97,1,.22,0xffcd8d,-1,6);
        Parts(.965,1,.24,.022,Ink);
        Parts(-.01,.075,1.04,1.04,Fog,4);
        Parts(-.069,-.01,.99,1,0xef7765);
        return;
    }
    Parts(.77,.921,1.05,.98,0x252339);
    for(int J=0;J<6;++J)Parts(.78+.021*J,.785+.021*J,1.063,1.062,0x60566b,4);
    Parts(.921,.986,.98,.16,0xf1f3f2,4);
    Parts(.986,1,.16,.02,Ink);
    Parts(.315,.327,1.02,1.02,Pure,4);
    Parts(.34,.356,1.007,1.007,Pure);
    Parts(.025,.309,1.03,1.08,Color);
    Parts(.0,.032,.91,.91,Pure);
    V Offset=AtZ(R*1.29);
    Line(A+T*.076+Offset,A+T*.254+Offset,R*.13,0xcef1fa,4);
    Line(A+T*.076+Offset,A+T*.076,R*.17,0xcef1fa,4);
}
void Batch::Clip(V At,double Unit,uint32 Color)
{
    V Up=AtZ(Unit);
    for(int i:{-1,1})
    {
        V Side=V(0,Unit*i,0);
        Line(At+Side,At+Side+Up*2,.11*Unit,Color,4);
        for(int j=0;j<8;++j)
        {
            auto P=[&](double A){return At+Side*FMath::Cos(A)+Up*(2+FMath::Sin(A));};
            Tube(P(UE_PI*j/16),P(UE_PI*(j+1)/16),.11*Unit,.11*Unit,Color,4,6,false);
        }
        Line(At+.52*Side,At+.52*Side+Up*1.71,.105*Unit,Color,4);
    }
    Block(At+V(0,0,.05*Unit),{Unit*.56,Unit*2.88,Unit*.83},Ink);
}
void Batch::Sky(double Radius)
{
    for(V A:{V(Radius,0,0),V(0,Radius,0),V(0,0,Radius)})
    {
        V B(A.Z,A.X,A.Y),C(A.Y,A.Z,A.X);
        for(double Sign:{-1.,1.}) Face(A*Sign-B+C,A*Sign+B+C,A*Sign+B-C,A*Sign-B-C,Pure,0,1,8);
    }
}
void Batch::Dial(V Origin,double Radius,int Tile,uint32 Dye,int Steps)
{
    for(int i=0;i<Steps;i++)
    {
        auto A=Radial(UE_TWO_PI*i/Steps),B=Radial(UE_TWO_PI*(i+1.)/Steps);
        int J=Vert.Num();
        Triangle(Origin,Origin+A*Radius,Origin+B*Radius,Dye);
        Print[J]=UV(Tile,.5,.5);
        Print[J+1]=UV(Tile,.5+A.X*.5,.5+A.Y*.5);
        Print[J+2]=UV(Tile,.5+B.X*.5,.5+B.Y*.5);
    }
}
void Batch::Watch(V Base,double Unit)
{
    auto LocalCopy=Frame;
    Frame=FTransform(Rot(90,0,0),Base,V(Unit))*LocalCopy;
    Tube(V(0,0,-14),V(0,0,6),113,115,Ink,4,40);
    Loop(V(0,0,5),108,6,Gold,40,4);
    for(int i=0;i<40;i++)
    {
        double A0=i*UE_TWO_PI/40,A1=A0+UE_TWO_PI/40;
        V P=About(A0,104,7),Q=About(A1,104,7);
        auto T=[&](V A){return V2(.5+A.Y/212,.5-A.X/212);};
        int Index=Vert.Num();
        Triangle(AtZ(7),P,Q,Cotton);
        Print[Index]=UV(40,.5,.5);Print[Index+1]=UV(40,T(P).X,T(P).Y);Print[Index+2]=UV(40,T(Q).X,T(Q).Y);
    }
    Line(AtZ(12),{42,-23,12},5,Ink);
    Line(AtZ(13),{42,73,13},3,Ink);
    Line(AtZ(17),{-90,17,17},1.8,Ruby);
    Tube(AtZ(7),AtZ(25),8,7,Ruby);
    Frame=LocalCopy;
}
void Batch::Stamp(V Base,double Scale,uint32 Tone,int Seal)
{
    FTransform Previous=Frame;
    Frame=FTransform(FQuat::Identity,Base,Same(Scale))*Previous;
    Tube({},AtZ(7),58,58,0x812d31,0,24);
    Tube(AtZ(7),AtZ(21),64,62,0xf24234,0,24);
    Tube(AtZ(21),AtZ(32),56,50,0x211d2b,0,24);
    Tube(AtZ(32),AtZ(67),34,15,Tone,0,24);
    Tube(AtZ(66),AtZ(102),15,18,Tone,0,16);
    Loop(AtZ(86),16,3,0xd59147,20,4);
    Ellipse(AtZ(117),{61,61,69},Tone,0,20,12);
    Slate({-32,0,116},31,31,Seal);
    Frame=Previous;
}
void Batch::WorkKey(V Base,double Width,double Height,int Id,uint32 Dye)
{
    double A=Width*.5,B=Width*.415;
    for(int i=0;i<4;++i)
    {
        V a=Radial(i*UE_HALF_PI)*A,b=Radial(i*UE_HALF_PI+UE_HALF_PI)*A;
        V v=Base-AtZ(Height);
        Face(Base+(a-b)*B/A,Base+(a+b)*B/A,v+a+b,v+a-b,Dye,0,.91f);
    }
    Label(Base,Width*.83,Width*.83,Id,Dye);
}
void Batch::Dossier(V Base,double Depth,double Width,double Height,uint32 Dye,int Id)
{
    Block(Base-AtZ(Height*.52),{Depth*.96,Width*.978,Height*.88},Cotton,0,30);
    for(double L:{.06,.98})Block(Base-AtZ(Height*L),{Depth,Width,.105*Height},Dye);
    Block(Base+V(-Depth*.48,0,-.5*Height),{Depth*.06,Width,Height},Dye,0,Id);
}
}
