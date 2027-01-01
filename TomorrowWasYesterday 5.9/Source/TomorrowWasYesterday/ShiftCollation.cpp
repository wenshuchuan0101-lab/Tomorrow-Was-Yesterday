#include "ShiftForms.h"
#include "ProceduralMeshComponent.h"
#define Z(t) FString(TEXT(t))

namespace OfficeForms
{
namespace
{
// Both decisions and print use this table. A left/right tile is the original
// signature. The job pasted over it has no part in deciding who signed.
struct Sheet
{
    int Writer,Reader,LeftTitle,RightTitle;
    int Need()const{return (LeftTitle<0?0:1)|(RightTitle<0?0:2);}
    bool Self()const{return Writer%4==Reader%4;}
};
const Sheet Sheets[]={{1,2,-1,0},{0,4,1,-1},{0,4,3,2},{3,4,4,5},{0,4,7,6}};
constexpr double W=19.15,H=19.65,Half=10.19;
constexpr float Period=1.93f;
const V Pod(222,601,106);
const Rot Flat(0,0,24);
int Slot(const AShiftDirector& G){return FMath::Clamp(G.R.Part-((G.HitTime>0&&G.R.Bits!=0)?1:0),0,4);}
float Chew(const AShiftDirector& G){return G.HitTime>0?1-FMath::Min(1.f,G.HitTime/Period):0.f;}
int Opened(const AShiftDirector& G,int I){return G.R.Tiles.IsValidIndex(I)?G.R.Tiles[I]:0;}
bool Seen(const AShiftDirector& G)
{
    int i=Slot(G),mask=Sheets[i].Need();
    return (Opened(G,i)&mask)==mask;
}
FName Label(int I){return K(TEXT("ApprovalSeal"),I);}
FName Picture(int I){return K(TEXT("Endorsement"),I);}
FName Roll(int I){return K(TEXT("Peeled"),I);}
FName Drift(int I){return K(TEXT("Travelling"),I);}
UProceduralMeshComponent* Mesh(AShiftScenery& S,FName Id)
{
    return Cast<UProceduralMeshComponent>(S.Parts.FindRef(Id));
}
void PaperCurl(UProceduralMeshComponent* C,int Title,double T)
{
    if(!C||Title<0)return;
    // Lay a strip flat, bend it over a travelling cylinder, then continue on
    // the return tangent. The printed length never changes. Eased lift at the
    // far end lets the reverse clear the other portrait before it drops.
    constexpr int Columns=31,Rows=6;
    constexpr double Radius=1.28;
    const Block Design=Overlay(Title);
    const Block Back={1536,1536,512,512};
    TArray<V> P,N;
    TArray<FVector2D> UV;
    TArray<int> Ix;
    TArray<FColor> Color;
    const bool Construct=C->GetProcMeshSection(0)==nullptr;
    const double Arc=2.53,Run=Radius*Arc;
    const double Bend=T*(W+Run*.92);
    for(int j=0;j<=Rows;j++)for(int i=0;i<=Columns;i++)
    {
        double X=W*i/Columns,Y=H*j/Rows;
        const double F=Bend+.18*(Y-H/2.)*(1.-T*.95);
        const double D=F-X,A=FMath::Clamp(D/Radius,0.,Arc);
        const double B=FMath::Max(0.,D-Run);
        V Position=V(X-W*.5,Y-H*.5,0);
        if(D>0)
        {
            Position.X=F-W*.5-Radius*FMath::Sin(A)-B*FMath::Cos(Arc);
            Position.Z=Radius*(1.-FMath::Cos(A))+B*FMath::Sin(Arc);
        }
        double Rip=Blend(T,.73f,1.f);
        Position+=V(6*Rip,3*Rip,2*Rip);
        for(int k=0;k<2;k++)
        {
            V Norm(FMath::Sin(A),0,FMath::Cos(A));
            N.Add(k?-Norm:Norm);
            P.Add(Position-(k?Norm*.032:V::ZeroVector));
            UV.Add((k?Back:Design).Sample(X/W,Y/H));
            Color.Add(FColor::White);
            if(Construct&&i<Columns&&j<Rows)
            {
                int L=P.Num()-1,Dn=L+(Columns+1)*2;
                if(!k)Ix.Append({L,Dn+2,L+2,L,Dn,Dn+2});
                else Ix.Append({L,L+2,Dn+2,L,Dn+2,Dn});
            }
        }
    }
    if(Construct)C->CreateMeshSection(0,P,Ix,N,UV,Color,{},false);
    else C->UpdateMeshSection(0,P,N,UV,Color,{});
}

void Reprint(AShiftScenery& S,int I)
{
    auto& G=*S.Dir;
    const Sheet& Proof=Sheets[I];
    S.Times.Add("Printing",float(I));
    S.Times.Add("ReadBack",0.f);
    PrintFlat(Mesh(S,"Heading"),Heading(I),39.32,5.17);
    for(int j=0;j<2;j++)
    {
        PrintFlat(Mesh(S,Picture(j)),Portrait(j?Proof.Reader:Proof.Writer),W,H);
        int Title=j?Proof.RightTitle:Proof.LeftTitle;
        bool Clear=Title<0||(Opened(G,I)&(1<<j));
        S.Times.Add(Drift(j),Clear?1.f:0.f);
        S.Times.Add(Roll(j),Clear?1.f:0.f);
        S.Hide(Label(j),Clear);
        if(!Clear)PaperCurl(Mesh(S,Label(j)),Title,0.);
    }
}
}
void InstallCollation(AShiftScenery& S)
{
    auto* N=S.Root("Adjudicator",{});
    auto* Tongue=S.Root("Platen",Pod,Flat,N);
    S.Piece(NAME_None,"Loaf",{0,.5,-4.1},{51,37,8.1},Cherry,Rot::ZeroRotator,Tongue,.17f);
    S.Piece(NAME_None,"Tablet",{0,.15,-1.3},{46.5,30,2.4},0x702449,Rot::ZeroRotator,Tongue,.18f);
    for(int i:{-1,1})
    {
        S.Piece(NAME_None,"Loaf",{23.44*i,.1,-1.32},{4,30,5.1},Coral,Rot::ZeroRotator,Tongue,.14f);
        for(int k=0;k<6;++k)S.Piece(NAME_None,"Pea",{23.65*i,-11.38+4.36*k,.3},{2.75,3.32,3.05},k%2?0xe37863:0xffb17d,Rot(19,0,4*k),Tongue,.21f);
        S.Piece(NAME_None,"Tablet",{23.38*i,12.6,1.19},{3.85,4.6,3.3},Butter,Rot::ZeroRotator,Tongue,.31f);
    }
    auto* Letter=S.Root("ApprovalSheet",Pod,Flat,N);
    S.Piece(NAME_None,"Tablet",{0,.22,.19},{42.63,27.27,.52},0xf1bb72,Rot::ZeroRotator,Letter,.31f);
    S.Piece(NAME_None,"Sheet",{0,.21,.55},{42.14,26.93,.19},0xf4d397,Rot::ZeroRotator,Letter,.41f);
    Printed(S,"Heading",Letter,V(0,-10.03,.76));
    for(int I=0;I<2;I++)
    {
        double X=I==0?-Half:Half;
        Printed(S,Picture(I),Letter,V(X,2.93,.83));
        Printed(S,Label(I),Letter,V(X,2.93,1.04));
    }
    S.Times.Add("Printing",-1.f);
    for(int j=0;j<3;j++)
    {
        int slot=j==0?6:j==1?5:7;
        auto* Slip=S.Root(K(TEXT("FiledReceipt"),j),V(222,566,114),Rot::ZeroRotator,N);
        S.Piece(NAME_None,"Folio",{0,0,-.5},{26.,10.,1.1},j==0?Sea:j==1?Coral:Butter,Rot::ZeroRotator,Slip,.43f);
        PrintFlat(Printed(S,NAME_None,Slip,V(0,0,.49)),Heading(slot),24.67,8.71);
    }
    // Each corner of the tray returns to the lip via a living tendon.
    for(int j:{-1,1})
    {
        S.Flex(K(TEXT("Papilla"),j<0?0:1),{{222.+14*j,563,111},{222.+12*j,574,106},
            {222.+17*j,584,101},{222.+17*j,593,102}},3.5f,Cherry,.15f,.31f,0.f,N);
    }
    S.Hide("Adjudicator",true);
}

void Collate(AShiftScenery& S,float Dt,float Breath)
{
    auto& G=*S.Dir;
    const bool Active=G.R.SceneAction==12;
    S.Hide("Adjudicator",!Active);
    S.Hide("InTray",Active);
    if(!Active)
    {
        S.MoveMouth("Verdict",.21f+Breath*.07f,0);
        S.Pose("InTray",{0,1.75*Breath,0});
        return;
    }
    const int I=1;const Sheet& Proof=Sheets[I];
    const float A=Blend(G.R.ActionT,.61f,2.77f);
    const bool Biting=A>.001f;
    float Cinch=Blend(A,.071f,.382f);
    float Swallow=InOut(A,.00f,.17f,.23f,.37f);
    float Grind=Wave(A*36)*InOut(A,.29f,.36f,.56f,.67f);
    float Spit=InOut(A,.55f,.69f,.71f,.91f);
    S.MoveMouth("Verdict",.185f+Breath*.071f+Swallow*.819f+Spit*.62f+Grind*.155f,Grind+Spit*.84f);
    const bool Changed=int(S.Times.FindRef("Printing"))!=I;
    if(Changed)Reprint(S,I);
    float& Intro=S.Times.FindOrAdd("FirstTear");
    Intro=FMath::Min(1.f,Intro+Dt*2.92f);
    float Serve=1.-Blend(Intro,0.,1.);
    if(!Biting)
    {
        if(Changed)G.Sound("Paper",.45f);
        if(Seen(G))S.Times.FindOrAdd("ReadBack")+=Dt;
    }
    S.Pose("Platen",V(0,-3*Swallow,Breath*.39-1.18*Grind),Rot(0,0,-3*Spit+1.65*Swallow));
    const int Result=1;
    const double Return=Biting?Cinch*(1.-Blend(A,.837f,1.f)):Serve;
    const double Margin=Biting?Cinch:Serve;
    float PaperWave=Wave(Margin*UE_PI);
    // A correct result tears off a receipt, the next original comes out only
    // after that. For an error, the same, already uncovered, card is returned.
    double Pulled=(Biting&&Result==2)?Return:Margin;
    float Height=Breath*.39+2.54*PaperWave+8*Pulled;
    S.Pose("ApprovalSheet",V(-3*Grind,-36*Pulled,Height),Rot(0,Grind*7,-15*Pulled),Same(1.-.78*Pulled));
    S.Hide("ApprovalSheet",Biting&&Cinch>.96f&&(Result!=2||Return>.96f));
    for(int j=0;j<2;j++)
    {
        int Title=j?Proof.RightTitle:Proof.LeftTitle;
        bool Clear=Title<0||G.R.ActionT>.7f;
        float& T=S.Times.FindOrAdd(Roll(j));
        float& Dest=S.Times.FindOrAdd(Drift(j));
        float Was=T;
        Dest=Clear?1.f:0.f;
        T=FMath::FInterpConstantTo(T,Dest,Dt,G.MouseHeld&&!Clear?6.17f:2.21f);
        S.Hide(Label(j),T>.99f||Title<0);
        if(Title>=0&&(FMath::Abs(T-Was)>.00001f||Changed))PaperCurl(Mesh(S,Label(j)),Title,T);
        // The corner, not the whole portrait, catches the current.
        if(!Clear)S.Pose(Label(j),V(0,0,.054*(1+Wave(G.UIClock*4.5f+j))));
    }
    for(int j=0;j<3;j++)
    {
        FName ID=K(TEXT("FiledReceipt"),j);
        bool Show=Biting&&j==Result&&A>=.57&&A<.987;
        S.Hide(ID,!Show);
        if(!Show)continue;
        float E=Blend(A,.565f,.936f);
        double X=(Result==0?-1.:Result==1?1.:0.)*36.4;
        S.Pose(ID,V(X*E,47*E,17*Wave(E*UE_PI)-14*E),Rot(0,-X*.32*E,46-33*E),Same(.03+InOut(A,.57f,.704f,.92f,.992f)*.97));
    }
}
}
#undef Z
