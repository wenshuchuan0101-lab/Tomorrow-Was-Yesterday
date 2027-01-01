#include "ShiftAlbum.h"

namespace Margins
{
void Print::Journal(AShiftScenery& S,float Bright)
{
    if(!Vert.Num())return;
    FName InkName=K(TEXT("Flyleaf"),FMath::RoundToInt(100*Bright));
    auto& Pigment=S.Paints.FindOrAdd(InkName);
    if(!Pigment)
    {
        UMaterialInterface* Master=LoadObject<UMaterialInterface>(nullptr,TEXT("/Game/NightShift/Press/M_Footnotes.M_Footnotes"));
        if(!Master)return;
        Pigment=UMaterialInstanceDynamic::Create(Master,&S);
        Pigment->SetScalarParameterValue("Glow",Bright);
    }
    UProceduralMeshComponent* Mesh=NewObject<UProceduralMeshComponent>(S.Scope);
    Mesh->SetCastShadow(false);Mesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);
    for(auto& N:Norm)N*=-1.;
    Mesh->CreateMeshSection(0,Vert,Tri,Norm,Batch::Print,Surface,{},{},Tones,{},false);
    Mesh->SetMaterial(0,Pigment);S.Track(Mesh,NAME_None,nullptr);
    Vert.Reset();Tri.Reset();Norm.Reset();Batch::Print.Reset();Surface.Reset();Tones.Reset();
    Local({});Family=0;Ambient=1;
}
void Print::Soft(V P,V Size,double Radius,uint32 Pigment,float Style)
{
    double R=FMath::Min(Radius,.495*FMath::Min(Size.X,Size.Y));
    V Up=AtZ(Size.Z*.5);
    TArray<V,TInlineAllocator<36>> Outline;
    for(int I=0;I<4;I++)
    {
        V Q=P+V((I==0||I==3?1:-1)*(Size.X*.5-R),((I<2)?1:-1)*(Size.Y*.5-R),0);
        for(int J=0;J<=7;J++)Outline.Add(Q+Radial((I+J/7.)*UE_DOUBLE_PI*.5)*R);
    }
    for(int J=0;J<Outline.Num();J++)
    {
        V A=Outline[J],B=Outline[(J+1)%Outline.Num()];
        Triangle(P+Up,A+Up,B+Up,Pigment,1,Style);
        Triangle(P-Up,B-Up,A-Up,Pigment,.83f,Style);
        Face(A-Up,B-Up,B+Up,A+Up,Pigment,0,.94f,Style);
    }
}
void Print::Handle(V Start,V Across,V Up,double R,uint32 Tone)
{
    V Prev=Start-Up;
    for(int J=1;J<=20;J++)
    {
        double Q=J*UE_DOUBLE_PI/20.;
        V Next=Start+Across*FMath::Sin(Q)-Up*FMath::Cos(Q);
        Tube(Prev,Next,R,R,Tone,6,12,false);Ellipse(Next,Same(2*R),Tone,6,10,5);Prev=Next;
    }
}
void Print::Ribbed(V P,double R,double H,int Count,uint32 Tone)
{
    for(int I=0;I<Count;++I)
    {
        V Edge=P+Radial(I*(2.*UE_DOUBLE_PI)/Count)*R;
        Tube(Edge,Edge+AtZ(H),.96,.96,Tone,4,6);
    }
}

namespace
{
// A rotating shaft, trim, and printed face on the actual wall. The seven
// chapters advance the dial; the player never has to wait for real hours.
void WallClock(AShiftScenery& S,Print& B,V P)
{
    const auto Tilt=Rot(90,90,0);
    S.Piece(NAME_None,"Disk",P,{58,58,6},Marine,Tilt);
    S.Piece(NAME_None,"Ring",P+V(0,2.6,0),{58,58,6},0x9b5e42,Tilt);
    S.Piece(NAME_None,"Disk",P+V(0,3.23,0),{52.2,52.2,1.44},Milk,Tilt);
    B.Portrait(P+V(0,4.1,0),V(25.96,0,0),V(0,0,25.96),9);
    for(int H=0;H<3;H++)
    {
        auto* Axis=S.Root(K(TEXT("Waiting"),H),P+V(0,4.45+.35*H,0));
        S.Piece(NAME_None,"Loaf",{0,0,5.6+1.91*H},{H==2?.58:H?1.2:1.76,.29,H==2?26.:H?22.:17.},H==2?Coral:Marine,Rot::ZeroRotator,Axis);
    }
    S.Piece(NAME_None,"Disk",P+V(0,5.56,0),{3.57,3.57,1},Coral,Tilt);
}
void PictureWall(AShiftScenery& S,Print& B)
{
    V L(454,-689.93,171);
    S.Piece(NAME_None,"Tablet",L,{144,3.1,98},0x754356);
    S.Piece(NAME_None,"Frame",L+V(0,1.6,0),{139,1.74,93.2},0xb6754e);
    S.Piece(NAME_None,"Frame",L+V(0,2.65,0),{132,.92,86},0xe4b475);
    for(int j=0;j<4;j++)
    {
        V At=L+V(j?41.+(j-2)*2.2:-26.,3.43+(.68*j),j==0?.78:j==1?19.:j==2?-15.:-21.);
        double W=j==0?72.:j==1?42.:j==2?39.:24.1;
        double H=j==0?74.:j==1?25.:j==2?23.:21.;
        if(j==3)At.X-=37;
        double A=j==0?-.018:j==1?.086:j==2?-.096:.15;
        V Right(FMath::Cos(A),0,-FMath::Sin(A)),Up(FMath::Sin(A),0,FMath::Cos(A));
        S.Piece(NAME_None,"Sheet",At,{W,.36,H},Milk,Rot(-FMath::RadiansToDegrees(A),0,0));
        int Fields[]={10,16,17,21};
        B.Panel(At+V(0,.29,0),Right*(W*.5-1.61),Up*(H*.5-1.61),Fields[j]);
        S.Piece(NAME_None,"Egg",At+V(0,1.24,0)+Up*(H*.5-1.37),{3.,2.91,2.96},j%2?Sea:Coral);
    }
    // A tiny row of office plants on a high floating shelf.
    S.Piece(NAME_None,"Tablet",{772,-680,122},{118,21.7,3.17},0x805042);
    for(int i=0;i<3;i++)
    {
        double X=816.-i*16;
        V R(X,-681,130);
        S.Piece(NAME_None,"Roll",R,{13.3,13.3,13.8},i==0?Coral:i==1?Sea:Milk);
        S.Piece(NAME_None,"Disk",R+AtZ(6.93),{11.3,11.3,.72},Wine);
        for(int j=0;j<7;j++)
        {
            const double A=2.41*j+.65*i, Reach=10.25+j;
            S.Piece(NAME_None,"Leaf",R+About(A,3.4,Reach),{4.6,7.82,16.7},j%3==0?0x80aa53:j%3==1?0x48846b:0x85ac75,Rot(47-j*4.,FMath::RadiansToDegrees(A),22));
        }
    }
    for(int i=0;i<5;i++)
    {
        double X=725.+i*6;
        double H=21.+3.*i-4.41*(i%2);
        V R(X,-680,123.76+H*.5);
        S.Piece(NAME_None,"Loaf",R,{5.86,14.7,H},i%2?Marine:0x5b8e8d);
        S.Piece(NAME_None,"Sheet",R+V(0,7.41,-3.),{3.1,.24,8.8},Milk);
        S.Piece(NAME_None,"Disk",R+V(0,7.54,H*.33),{1.,1.,.21},Iron,Rot(90,90,0));
    }
}
void SurfaceLabels(AShiftScenery& S,Print& B)
{
    // A few personal effects. The central offer and both sets of hands keep
    // their original volume and hit-targets.
    S.Piece(NAME_None,"Frame",{743,-376,77.68},{41,33,1.2},0x356987,Rot(0,-7,0));
    S.Piece(NAME_None,"Frame",{741,-376,78.69},{37,31,1.1},Milk,Rot(0,-3,0));
    B.Local({741,-376,79.31},Rot(0,-93,0));
    B.Flat(V::ZeroVector,29,35,10);B.Local({});
    S.Piece(NAME_None,"Roll",{719,-375,77.62},{.98,.98,19.5},0xb3453b,Rot(84,72,0));
    S.Piece(NAME_None,"Roll",{522,-414,82.4},{9.76,9.76,10.69},0x377887);
    S.Piece(NAME_None,"Disk",{522,-414,87.78},{8.65,8.65,.18},0x163738);
    for(int i=0;i<4;i++)
        S.Piece(NAME_None,"Roll",{520.5+i,-415.+(i%2)*1.89,89.4+i},{.94,.94,17.89},i%2?Milk:Coral,Rot(-11.+i*8.,18,2.+i));
    // The print on the forms is readable before the player picks them up.
    auto Down=[&](V P,double Yaw,double W,double H,int Panel){
        B.Local(P,Rot(0,Yaw,0));B.Flat(V::ZeroVector,W,H,Panel);B.Local({});
    };
    Down({-241,647,94.88},62,18.8,21.2,1);
    Down({-304,-368,90.99},180,24,14.9,20);
    Down({508,405,79.26},-5,9.1,9.1,4);
    Down({193,-627,86.11},-118,15.3,19.1,7);
    B.Panel({833.32,162,104},V(0,17.71,0),AtZ(18.25),6);
    B.Panel({520,-126.29,127},V(10.3,0,0),AtZ(12.8),8);
}
}
void BuildOffice(AShiftScenery& S)
{
    Print B;
    WallClock(S,B,{761,-688.61,189});
    PictureWall(S,B);
    SurfaceLabels(S,B);
    B.Journal(S,1.36f);
}
void AnimateOffice(AShiftScenery& S)
{
    const int Hours[]={8,9,10,11,13,15,17,18};
    auto& D=*S.Dir;
    if(D.Here().X<335||D.Here().Y>40)return;
    const int Shift=Hours[FMath::Clamp(int(D.R.Clock)-1,0,7)];
    double Angle=FMath::FloorToDouble(D.Clock)*6;
    const double Minute=17.+FMath::Fmod(Angle/360.,1.);
    S.Pose("Waiting0",V::ZeroVector,Rot(-30*Shift-Minute*.5,0,0));
    S.Pose("Waiting1",V::ZeroVector,Rot(-6*Minute,0,0));
    S.Pose("Waiting2",V::ZeroVector,Rot(-Angle,0,0));
}
}
