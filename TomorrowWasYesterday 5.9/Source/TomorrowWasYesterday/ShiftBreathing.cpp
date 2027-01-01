#include "ShiftStationery.h"

// The company collects a physical copy of everything anyone does. Eight
// per-desk pneumatic runs feed a document air intake. The same stream then
// heads into the executive register. All motion is local to the inner level.
// The non-interactive trim never affects the floor robot or cover tests.
namespace OfficeSet
{
namespace
{
using namespace OfficePress;
struct Run
{
    V A,B,C,D;
    V At(double U)const
    {
        const double T=1-U;
        return A*(T*T*T)+B*(3*U*T*T)+C*(3*T*U*U)+D*(U*U*U);
    }
    V Axis(double U)const
    {
        const double T=1-U;
        return ((B-A)*(T*T)+(C-B)*(2*U*T)+(D-C)*(U*U)).GetSafeNormal(1.e-6,V::UpVector);
    }
};

constexpr uint32 Orchid=0xb65678,Lining=0x783959,Marrow=0xcb8881,InkShell=0x4b3054,
    Plum=0x462443,Copper=0xda855d,GoldLeaf=0xffb462,Damson=0x301c3a,Pewter=0x373552;
const V Hub(356,276,291);
struct Membrane:Batch
{
    TArray<V2> Route,Strand;
    void Fill(int From=-1,float Offset=0)
    {
        Route.SetNumZeroed(Vert.Num());
        Strand.SetNumZeroed(Vert.Num());
        if(From>=0)for(int J=From;J<Vert.Num();J++)Route[J]=V2(Offset,0);
    }
    void Mount(AShiftScenery& S,FName Name=NAME_None,V Where=V::ZeroVector,Rot Orient=Rot::ZeroRotator,USceneComponent* Parent=nullptr)
    {
        if(!S.InnerRoot||Vert.IsEmpty())return;
        Fill();
        auto* C=NewObject<UProceduralMeshComponent>(S.InnerRoot);
        C->bUseAsyncCooking=false;
        C->SetCastShadow(false);
        C->SetCanEverAffectNavigation(false);
        C->SetCollisionEnabled(ECollisionEnabled::NoCollision);
        C->SetBoundsScale(1.35f);
        C->SetRelativeLocationAndRotation(Where,Orient);
        C->CreateMeshSection(0,Vert,Tri,Norm,Print,Surface,Route,Strand,Tones,{},false);
        C->SetMaterial(0,S.Paints.FindRef(TEXT("Occupation")));
        S.Track(C,Name,Parent);
        *this=Membrane();
    }
    // Transport a cross-section along the curve, including its outward
    // normal. Duplicated UV seam vertices receive identical displacements.
    void Sheath(const Run& W,double Base,double Tip,double Fat,uint32 Hue,double Family0,double Phase,double Amp,
                double Rate=1.,double Flatten=1.,int Rows=24,int Corners=12,double Rib=0)
    {
        const FColor Color(uint8(Hue>>16),uint8(Hue>>8),uint8(Hue),255);
        Fill();
        V X=V::RightVector;
        if(FMath::Abs(W.Axis(0)|X)>.94)X=V::ForwardVector;
        for(int I=0;I<=Rows;I++)
        {
            const double U=double(I)/Rows;
            const double Quiet=FMath::Sin(UE_DOUBLE_PI*U);
            V P=W.At(U), Z=W.Axis(U);
            X=(X-Z*(Z|X)).GetSafeNormal(1.e-7,V::ForwardVector);
            V Y=Z^X;
            const double R=(Base*(1-U)+Tip*U+Quiet*Fat)*(1+Rib*Quiet*FMath::Cos(U*UE_DOUBLE_PI*12));
            const double Slope=(Tip-Base+Fat*UE_DOUBLE_PI*FMath::Cos(UE_DOUBLE_PI*U))/FMath::Max(5.,(W.D-W.A).Size());
            for(int J=0;J<=Corners;J++)
            {
                const double H=UE_DOUBLE_TWO_PI*(J%Corners)/Corners;
                const double L=FMath::Cos(H),M=FMath::Sin(H);
                V Slice=X*L+Y*M*Flatten;
                V N=(X*L+Y*(M/Flatten)-Z*Slope).GetSafeNormal();
                const int Id=Vert.Add(Frame.TransformPosition(P+Slice*R));
                Norm.Add(Frame.TransformVectorNoScale(N));
                Print.Add(V2(.03,.03));
                Tones.Add(Color);
                Surface.Add(V2(Family0,Ambient*(.75+.25*Quiet)));
                Route.Add(V2(Phase+Rate*U,Amp*Quiet));
                Strand.Add(V2(U,double(J)/Corners));
                if(I&&J)
                {
                    const int Back=Id-Corners-1;
                    Tri.Append({Back-1,Back,Id,Back-1,Id,Id-1});
                }
            }
        }
    }
    void Docket(int J,double Width=15)
    {
        Family=7;
        const double Size=Width*.5;
        const double Tall=Width*.716;
        V A(Tall,-Size,0),B(Tall,Size,0),C(-Tall,Size,0),D(-Tall,-Size,0);
        Block({0,0,0},{2*Tall+1.1,Width+1.02,.66},J%2?0x592349:0x3b2a61);
        V Delta(0,0,.36);
        Face(A+Delta,B+Delta,C+Delta,D+Delta,0xffe8b5,25+(J%5),.97f,5);
        Face(A-Delta,D-Delta,C-Delta,B-Delta,0xfad8a4,25+(J%5),.94f,5);
        Family=4;Block({Tall-1.6,0,0},{1.1,Width+1.74,1.21},J%2?0xff8245:0xffc343);
        Family=3;Block({Tall*.39,Size,0},{Tall*.41,2.7,1.14},0xef854a);
        const int K0=Vert.Num();
        Family=4;Tube({-Tall*.51,-Size*.41,-.51},{-Tall*.51,-Size*.41,.51},Size*.263,Size*.263,0xcd3829,4,12);
        Fill(K0,.096f*J);
    }
};
struct Chain
{
    Run Neck,Feed,Out;
    explicit Chain(int I,const V& Seat)
    {
        const int Hand=(I==1||I==4||I==5||I==7)?-1:1;
        V Point=Seat+V(20*Hand,0,82);
        bool Paired=Seat.X>210&&Seat.X<570;
        V First=Seat+V((Paired?42:51)*Hand,Paired?17:-7,231);
        V Second=Seat+V((Paired?39:59)*Hand,Paired?32:-24,282);
        // Two groups of four slots on opposite cheeks. Every seat has a
        // separate destination. Position and tangents are shared with the prop.
        int Order[]={3,2,3,1,2,0,1,0};
        const double Angle=(Order[I]-1.5)*.71;
        V Last=Hub+V(73*FMath::Sin(Angle),(Seat.Y>200.?1.:-1.)*62*FMath::Cos(Angle),-3);
        Neck={Point,Point+V(23*Hand,Paired?-4:-11,34),First,Second};
        Feed={Second,Second+(Second-First)*.51,Hub+(Last-Hub)*1.94+V(0,0,5.),Last};
        Out={Hub+V(-45,-32+I*9.,2.),V(214,211.+I*17.,305.-(I%2)*17.),V(31.,260.+I*10.,287.+(I%2)*9.),V(-88,236.+I*11,302)};
    }
    V Parcel(float T)const
    {
        if(T<.38f)return Neck.At(T/.38);
        if(T<.68f)return Feed.At((T-.38)/.30);
        return Out.At((T-.68)/.32);
    }
};

void AirIntake(AShiftScenery& S)
{
    Membrane B;
    // Open lower lip of a large concertina file. Pleats carry the same
    // brass indexing as the paper clips and the levers of the sorter.
    B.Local(Hub);
    B.Ambient=.84f;
    B.Family=7;B.Tube({0,0,2},{0,0,42},77,97,Plum,7,54);
    B.Loop({0,0,34},99,5.6,Lining,56,1);
    B.Loop({0,0,25},91,2.1,Marrow,56,3);
    B.Loop({0,0,2},77,9.2,0x872b4d,56,1);
    B.Loop({0,0,-4},73,2.6,Copper,56,3);
    B.Family=7;B.Tube({0,0,-17},{0,0,0},56,72,Damson,7,64);
    B.Loop({0,0,-16},56,4,Lining,60,1);
    B.Loop({0,0,-19},54,1.5,0xffc271,60,4);
    for(int K0=0;K0<24;++K0)
    {
        double A=K0*UE_DOUBLE_TWO_PI/24;
        V X=Radial(A),Y=Radial(A+.5*UE_DOUBLE_PI);
        Run Valve={X*92+AtZ(34),X*103+AtZ(18),X*86-Y*5,X*65-Y*9-AtZ(12)};
        B.Sheath(Valve,6,4.6,7,K0%3?0x963b55:0x623054,K0%3?1:9,.14*K0,3.1,.42,.72,12,10);
        V P=Valve.At(.58);
        B.Tube(P,P+X*9,2.54,2.1,GoldLeaf,3,8);
    }
    B.Mount(S);
    for(int K0=0;K0<12;K0++)
    {
        double U=UE_DOUBLE_TWO_PI*K0/12;
        // Thin overlaid tabs hinge out of the concertina in sequence.
        B.Ambient=.81f;
        B.Family=7;
        V A(0,-14,0),C(-41,-12,-4.2),D(-38,-27,-3.6),E(0,17,0);
        B.Face(A,E,C,D,K0%2?0x95334d:0xae445b);
        B.Tube(A,D,2.7,1.7,0xf7976d,8,8);
        B.Tube(C,D,1.7,2.13,0xe67d55,8,8);
        B.Tube({-11,-4,-2.9},{-11,-4,2.4},2.83,2.83,GoldLeaf,3,10);
        B.Mount(S,K(TEXT("ShutterTab"),K0),Hub+About(U,55,-19.4),Rot(0,K0*30,0));
    }
    B.Local(Hub);
    B.Family=4;B.Loop({0,0,-18},10,2.2,0xffa055,24,4);
    B.Mount(S);
    S.GlowAt("BureauLight",Hub+V(0,0,-61),0xff956e,86,259);
}
void Distribution(AShiftScenery& S,const V* Chairs)
{
    Membrane B;
    for(int I=0;I<8;++I)
    {
        Chain W(I,Chairs[I]);
        uint32 Color=I%2?0x9c3e54:0x70345d;
        double Start=.326*I;
        B.Ambient=.86f;
        B.Sheath(W.Neck,7.,5.5,-2.3,Color,2,Start,1.64,1.52,.95,36,12,.081);
        B.Sheath(W.Feed,5.5,8.4,1.4,Color,1,Start+1.52,1.27,1.2,.96,32,12);
        B.Sheath(W.Out,4.,3.3,-.39,I%2?0x693554:0xa34158,9,Start+2.72,.93,1.28,.93,26,10);
        B.Ellipse(W.Neck.A,{18,24,29},Color,1,12,9);
        B.Ellipse(W.Neck.D,{14,14,16},Orchid,1,12,9);
        B.Ellipse(W.Feed.D,{26,26,19},Cherry,1,14,8);
        B.Ellipse(W.Out.D,{12,12,13},InkShell,9,10,8);
        for(int Ix=0;Ix<8;++Ix)
        {
            const Run& G=Ix>4?W.Feed:W.Neck;
            double U=Ix>4?.18+(Ix-5)*.31:.07+Ix*.21;
            V P=G.At(U),Z=G.Axis(U);
            double Width=Ix>4?10.:7.3-2.2*FMath::Sin(UE_DOUBLE_PI*U);
            int Begin=B.Vert.Num();
            B.Tube(P-Z*2.8,P+Z*2.8,Width+.6,Width+.6,Plum,7,14);
            B.Tube(P-Z*1.7,P+Z*1.7,Width+1,Width+1,GoldLeaf,3,14);
            B.Tube(P-Z*.72,P+Z*.72,Width+1.14,Width+1.14,I%2?0xffae66:0x8fdaff,4,14);
            B.Fill(Begin,Start+(Ix>4?1.52+U*1.2:U*1.52));
        }
    }
    B.Mount(S);
    for(int J=0;J<8;J++)
    {
        B.Ambient=.94f;
        B.Docket(J,14.5);
        B.Mount(S,K(TEXT("MailOrder"),J));
    }
}
void FrameWindows(AShiftScenery& S)
{
    Membrane B;
    // Thick closed spines stay on the lintel. Narrow transparent spaces
    // between ribs frame the luminous district outside at seated eye height.
    for(int Axis=0;Axis<2;Axis++)
    {
        int Count=Axis==0?9:7;
        for(int J=0;J<Count;J++)
        {
            const V P=Axis==0?V(-103+111.*J,682,271):V(834,641.-111.*J,271);
            B.Local(P,Rot(0,Axis==0?0:-90,0));
            B.Ambient=.62f;
            B.Family=7;
            uint32 Cap=J%2?0x783457:0x563253;
            B.Sheath({{-55.5,0,0},{-22,0,11},{23,0,11},{55.5,0,0}},10,10,13,Cap,9,.45*J,4,.55,.86,22,12,.075);
            B.Sheath({{0,1,10},{0,-83,68},{11,-148,38},{24,-186,62}},17,3.8,-2.4,0x9e5062,1,.33*J,2.3,1.2,.64,18,12);
            for(int D:{-1,1})
            {
                B.Sheath({{55.5*D,0,0},{D*43.,-18,-32},{14.*D,-42,12},{0,-108,47}},7,7,1.2,0x935565,9,.4*J,2.,1,.82,18,10);
                B.Sheath({{55.5*D,-3,-3},{D*43.,-23,-35},{14.*D,-48,7},{0,-116,45}},1.8,1.54,.1,Copper,3,.4*J,.8,1,.82,16,8);
            }
            B.Tube({0,-21,8},{0,0,8},5.8,5.4,Pewter,7,14);
            int O=B.Vert.Num();
            B.Tube({0,-24,8},{0,-21,8},3.6,3.17,0xffac58,4,12);B.Fill(O,.12*J);
        }
    }
    // Lintel and jambs of the woven surveillance piece. The inside
    // opening remains clear over the complete eyelid and lash envelope.
    B.Local({-130,96,155});
    B.Ambient=.75f;
    for(int H:{-1,1})
    {
        double Y=H*54.;
        Run Surround={{0,Y,-119},{2,Y*1.06,-33},{4,Y*1.14,92},{0,Y,161}};
        B.Sheath(Surround,2,4,3.7,0x6f3e6b,9,H*.13,1.,1.92,.9,26,10,.063);
        B.Sheath({{1,Y*1.05,76},{0,Y,112},{3,H*16.,106},{3,0,128}},3,5,.7,Copper,3,H*.13,.7,1.,1,18,10);
        for(int J=0;J<6;J++)
        {
            V A=Surround.At(.16+.135*J);
            B.Tube(A-AtZ(1.25),A+AtZ(1.25),7.,7.,Copper,3,12);
        }
    }
    B.Mount(S);
}

struct Tower
{
    V Base;
    double Yaw;
    double Size;
    uint32 Spine;
};
const Tower Blocks[]={
    {{-1004,1637,-178},8,1.39,0x3a3559},{{-439,1345,269},-8,.84,0x27426c},
    {{50,1641,64},12,1.18,0x3e4566},{{683,1417,281},-22,.78,0x59466c},
    {{1181,1214,0},-53,1.21,0x2d345f},{{1630,637,344},-78,1.47,0x4e365d},
    {{1491,45,102},-103,.86,0x353860},{{1746,-497,-111},-84,1.13,0x423451},
    {{1370,-989,249},-105,1.31,0x35294d}
};
void District(AShiftScenery& S)
{
    Membrane B;
    for(int I=0;I<UE_ARRAY_COUNT(Blocks);++I)
    {
        const Tower& T=Blocks[I];
        B.Local(V::ZeroVector,Rot::ZeroRotator,Same(T.Size));
        B.Ambient=.79f;
        B.Family=7;
        B.Block({0,0,-410},{252,198,1878},T.Spine);
        // Interlocking in-trays, and a pair of pneumatic compression rails.
        for(int J=-16;J<=7;++J)
        {
            const double Z=J*72.;
            B.Family=7;
            B.Block({0,-11,Z+4.},{278,202,59.},J%3?T.Spine:0x443b59);
            B.Block({0,-118,Z-19},{307,86,9},0x2f294c);
            B.Family=3;
            B.Block({0,-159,Z-18},{308,7,6.},0x865064);
            B.Family=6;
            for(int L=0;L<8;++L)
            {
                int O=B.Vert.Num();
                V P((L-3.5)*29.,-113.1,Z+9.2);
                const int K0=(L*19+I*32+J*73+4000)%13;
                uint32 C=K0<3?0xfea261:K0<8?0x77c4ef:0x384172;
                V Y(11,0,0),H(0,0,13);
                B.Face(P-Y+H,P+Y+H,P+Y-H,P-Y-H,C);
                B.Fill(O,.062*(J+16)+I*.13);
            }
        }
        for(int H:{-1,1})
        {
            double X=170.*H;
            B.Family=7;B.Block({X,-103,-493},{44,52,2067},0x2a213c);
            for(int J=-6;J<=1;++J)
            {
                double Z=J*246.;
                Run R={{X,-130,Z},{X,-181,Z+84},{X+27*H,-196,Z+178},{X,-130,Z+246}};
                B.Sheath(R,20,20,13,I%2?0x77324b:0x643858,9,.45*J+.12*I,9.3,.72,1,18,10,.045);
                B.Tube(R.A-AtZ(11),R.A+AtZ(11),31,31,0xb47162,3,14);
                B.Tube(R.A-AtZ(4),R.A+AtZ(4),32,32,0x788bff,4,14);
            }
        }
        B.Mount(S,K(TEXT("OfficePress"),I),T.Base,Rot(0,T.Yaw,0));
        // The brightly lit dispatch car travels from intake to roof and
        // doubles as a shaft of moving warm light seen between the blinds.
        B.Ambient=.78f;
        B.Family=7;B.Block({0,0,0},{112,49,124},0x472e52);
        B.Family=4;B.Block({0,-26,3},{94,4,81},0xfc8858);
        B.Family=7;B.Block({0,-29,3},{4,4,98},0x4b3954);
        B.Block({0,-1,-47},{146,77,11},T.Spine);
        B.Mount(S,K(TEXT("SkyLift"),I),T.Base+Rot(0,T.Yaw,0).RotateVector(V(0,-198*T.Size,0)),Rot(0,T.Yaw,0));
        int K1=(I+1)%UE_ARRAY_COUNT(Blocks);
        if(K1>0)
        {
            B.Ambient=.55f;
            Run R{T.Base,T.Base+V(107,0,-224),Blocks[K1].Base-V(61,0,363),Blocks[K1].Base};
            for(int Q=0;Q<3;++Q)
            {
                B.Local(AtZ(-138+Q*229.));
                B.Sheath(R,42,35,-12,Q==1?0xd87568:0x422a50,Q==1?2:9,I*.31,7,1.8,1,26,12,.11);
                for(int F=1;F<5;++F)
                {
                    V A=R.At(.2*F),D=R.Axis(.2*F);
                    B.Tube(A-12*D,A+12*D,44,44,0x855567,3,12);
                    B.Tube(A-5*D,A+5*D,45,45,Q==1?0xffb570:0x947eae,Q==1?4:3,12);
                }
            }
            B.Mount(S);
        }
    }
}
}
void Breathing(AShiftScenery& S,const V* Chairs,bool Assemble,float Dt)
{
    if(Assemble)
    {
        UMaterialInterface* M=LoadObject<UMaterialInterface>(nullptr,TEXT("/Game/NightShift/Color/M_Occupation.M_Occupation"));
        if(!ensure(M))return;
        auto* LivingPaint=UMaterialInstanceDynamic::Create(M,S.InnerRoot);
        S.Paints.Add("Occupation",LivingPaint);
        AirIntake(S);
        Distribution(S,Chairs);
        FrameWindows(S);
        District(S);
    }
    auto* M=S.Paints.FindRef("Occupation").Get();
    if(!M)return;
    auto& D=*S.Dir;
    const float T=D.Clock*FMath::Max(.03f,D.Tuning()->Breathe);
    float& Energy=S.Times.FindOrAdd("BuildingPressure");
    float Need=D.Current>=EShift::Answer?.035f:D.OpenEye?1.03f:D.WatchSoon?.86f:.67f;
    Energy=Assemble?Need:FMath::FInterpTo(Energy,Need,Dt,2.8f);
    M->SetScalarParameterValue("Breath",T);
    M->SetScalarParameterValue("Contract",Energy);
    M->SetScalarParameterValue("Strength",38.f);
    for(int I=0;I<12;++I)
    {
        const double Open=.5+.5*Wave(T*4.42f-I*.524f);
        S.Pose(K(TEXT("ShutterTab"),I),{0,0,-2.*Open},Rot(15.+Energy*(28*Open-12),9*Open,3.*Open));
    }
    for(int I=0;I<8;++I)
    {
        const bool Off=D.Current>=EShift::Answer || (D.Current==EShift::Untie && !(D.R.LinkMask & (1<<(I%3))));
        FName Id=K(TEXT("MailOrder"),I);
        float U=Frac((T*4.42f/7.1f-.326f*I)/4.f);
        float Size=InOut(U,.02f,.067f,.58f,.668f)+InOut(U,.697f,.76f,.95f,.997f)*.73f;
        bool Visible=!Off&&Size>.02f;
        S.Hide(Id,!Visible);
        if(Visible)
        {
            Chain W(I,Chairs[I]);
            V P0=W.Parcel(U);
            V Front=(W.Parcel(U+.0004f)-W.Parcel(U-.0004f)).GetSafeNormal();
            double Flick=Wave(T*7+I);
            Rot Aim=Front.Rotation();Aim.Roll=21*Flick+27*Wave(U*9);
            V P=P0-Aim.RotateVector(V(0,0,9.+2*Flick));
            S.Pose(Id,P,Aim,Same(Size));
        }
    }
    for(int I=0;I<UE_ARRAY_COUNT(Blocks);++I)
    {
        const float C=Wave(T*1.2f-I*1.45f)*Energy;
        S.Pose(K(TEXT("OfficePress"),I),V(0,0,C*7.5),Rot::ZeroRotator,V(1,1,1.-.051*C));
        double Lift=Wave(T*.5f+I*2.1f);
        S.Pose(K(TEXT("SkyLift"),I),AtZ((Lift*542.-211.)*Blocks[I].Size),Rot::ZeroRotator,Same(Blocks[I].Size));
    }
}
}
