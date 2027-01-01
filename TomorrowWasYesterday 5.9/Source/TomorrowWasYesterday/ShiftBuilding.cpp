#include "ShiftPieces.h"
#include "ShiftForms.h"
#include "ShiftPuzzle.h"
#include "Animation/AnimSingleNodeInstance.h"
#include "Animation/AnimSequence.h"
using namespace OfficeSet;
using ShiftPuzzle::Conduit;
namespace OfficeSet::CopyRoom { void Pulse(AShiftScenery& S,int i,float Drive,float Time); }
namespace OfficeSet {void TeaSet(AShiftScenery& S);void Breathing(AShiftScenery& S,const V* Chairs,bool Assemble,float Dt);}

namespace
{
    const V Eyelines[]={{752,273,190},{-5,-555,171},{-250,66,148},{-753,114,154},{-675,440,145}};
    const Rot Angles[]={{-18,180,0},{-12,90,0},{-5,122,0},{0,30,0},{-8,-55,0}};
    const V Pins[]={{-306,336,110},{-611,361,108},{-473,220,103}};
    const V Fingers[]={{-436,340,82},{-485,342,82},{-473,384,92}};
    const V Seats[]={{694,462,0},{457,445,0},{694,106,0},{330,105,0},{458,107,0},{94,475,0},{330,455,0},{78,118,0}};
    const uint32 Pipes[]={0xf67a62,0xd86684,0x8265a4};
    const uint32 Light[]={0xffbd69,0xffb2ce,0x9bdcff};
}
void AShiftScenery::CreateOffice()
{
    auto Nest=Root("DeskNest",{621,530,42},{0,0,0});
    PaperBird("Ticket",{4,0,3},14,Milk,0xec9059,Nest);
    Piece(NAME_None,"Sheet",{1,0,0},{21,8.4,.24},Butter,Rot(0,8,0),Nest);
    for(int j=0;j<7;++j)
        Piece(NAME_None,"Sheet",{7+.4*j,0,.21},{.19,5,.11},Iron,Rot::ZeroRotator,Nest);
    OfficePaper("Carbon",{290,401,78},{0,-9,0},17.3f,0x2e8dcb);
    Piece(NAME_None,"Frame",{-124,644,90.6},{58,39,1.9},0x236f91);
    for(int i=0;i<5;i++)OfficePaper(K(TEXT("BlueBack"),i),{-122,640,92.+i*2.75},{0,i*2.-5,0},24.6f,i%2?Sea:0x33639a);
    OfficePaper("Loans",{-241,647,91.1},{0,62,0},21.7f,0x473846);
    OfficePaper("Test",{193,-627,83.3},{0,62,0},16.8f,0xf09a63);
    Piece(NAME_None,"Tablet",{269,143,78},{27,22,1.9},0xa35938);
    OfficePaper("Hiring",{268,142,80},{0,7,0},18.8f,Butter);
    for(int i=0;i<3;i++)Piece(NAME_None,"Pebble",{270,137.+5*i,84},{5.1,4.2,5.2},i==0?Coral:i==1?Butter:Sea);
    OfficePaper("Loan",{153,434,79.35},{0,164,0},15.5f,0xcf624c);
    OfficePaper("Pay",{622,64,79.2},{0,8,0},15.5f,0xe8b15b);
    for(int j=0;j<3;++j)Piece(NAME_None,"Disk",{615.+j*2.2,55,80.6+j*.59},{4,4,.65},0xffb85c,Rot::ZeroRotator,nullptr,.24f);
    auto* Screen=Root("Commendation",{379.2,-438,171},{0,0,0});
    Piece(NAME_None,"Frame",{0,0,0},{1.4,127,67},Marine,Rot::ZeroRotator,Screen,.21f);
    for(int j=0;j<2;++j)Piece(NAME_None,"Loaf",{.84,0,(j?28.3:-28.3)},{.6,115,.61},Butter,Rot::ZeroRotator,Screen,.49f);
    Piece(NAME_None,"Disk",{1,0,1.2},{32,32,.5},0xe08b4d,Rot(90,0,0),Screen,.55f);
    Piece(NAME_None,"Disk",{1.7,0,1.2},{25.7,25.7,.5},0x995250,Rot(90,0,0),Screen,.41f);
    for(int i=0;i<2;++i)
    {
        Piece(NAME_None,"Frame",{1.,i?7.:-7.,-14},{.67,7.4,20},Coral,Rot(0,0,i?-17:17),Screen,.56f);
        Piece(NAME_None,"Loaf",{2.6,0,1.2},{.52,13,4.7},Milk,Rot(0,0,i?45:-45),Screen,.7f);
        for(int j=0;j<4;++j)
            Piece(NAME_None,"Leaf",{1.,(i?1:-1)*(25.+4*j),-7.+4*j},{.85,6.9,11.},Butter,Rot(0,0,i?38.:-38.),Screen,.56f);
    }
    OfficePaper("ClockIn",{520,-130.2,127},{90,90,0},20,Marine);
    Piece(NAME_None,"Roll",{508,154,82.5},{9.1,9.1,10.8},0xc1664c);
    Piece(NAME_None,"Disk",{508,154,87.94},{7.9,7.9,.32},0x592d37);
    Piece(NAME_None,"Pulse",{508,158,83},{2.5,8.6,7},0xc77351);
    OfficePaper("PostIt",{508,405,77.51},{0,-5,0},9.7f,0xeca253);
    OfficePaper("Map",{838,163,103},{90,180,0},34.8f,0x388d9a);
    for(int i=0;i<4;i++)
        Piece(NAME_None,"Sheet",{834,160.+i*3.6,94.2+i*4.9},{.34,17.5,1.1},i%2?Coral:Sea,Rot(0,0,-31));
    // Cart. Cleaning trolley cloth, tea thermos and a cradle to keep the robot clear of the surface.
    for(int Side=0;Side<2;Side++)
    {
        Piece(NAME_None,"Tablet",{-306,-334,13.+64*Side},{52,110,5},Side?0x516a73:Marine);
        for(int i=0;i<2;i++)
        {
            Piece(NAME_None,"Roll",{-327.+42*i,-379.+90*Side,46},{3,3,82},Iron);
            Piece(NAME_None,"Disk",{-327.+42*i,-379.+90*Side,6},{12,12,4},Marine,Rot(90,0,0));
        }
    }
    Piece(NAME_None,"Pillow",{-305,-312,80.1},{38,42,3},0x38889b);
    Piece(NAME_None,"Lid",{-286,-315,67},{9,43,28},0x38889b);
    Piece(NAME_None,"Roll",{-307,-341,95},{10,10,32},0xc68153);
    Piece(NAME_None,"Roll",{-307,-341,111},{9,9,4},Marine);
    Piece(NAME_None,"Tablet",{-304,-368,84},{31,18,9},Coral);
    Piece(NAME_None,"Tablet",{-304,-368,89},{32,19,3},Milk);
    Piece(NAME_None,"Sheet",{-304,-368,90.6},{5,19.3,.35},0xd19455);
    Piece(NAME_None,"Roll",{-304,-342,38},{39,40,49},0x67a1aa);
    Piece(NAME_None,"Ring",{-304,-342,63},{41,42,4},Milk);
    Piece(NAME_None,"Roll",{-305,-377,119},{4.3,4.3,117},0xb87e62,Rot(0,0,5));
    Piece(NAME_None,"Loaf",{-305,-383,176},{32,10,9},Iron);
    TeaSet(*this);
    // Separate office clocks. The surface fixture remains a recognizable camera.
    Piece("RedLamp","Egg",{-90,298,260},{6,6,6},0xdd5f3c,Rot::ZeroRotator,nullptr,.74f);
    Piece("WatchHead","Tablet",{752,273,201},{33,21,19},Marine,Rot(-15,180,0));
    Piece(NAME_None,"Roll",{752,273,258},{4,4,108},Iron);
    Piece("WatchLens","Disk",{733,273,196},{16,16,7},0x192031,Rot(73,0,0));
    Piece("WatchLight","Egg",{730,273,195},{3.1,6,7},0xff7048,Rot::ZeroRotator,nullptr,.71f);
}


void AShiftScenery::CreateBuilding(int32 Pass)
{
    if(Pass==0)
    {
        // The return sorter grows around the original file rack, facing the windows.
        MouthRig("Verdict",{222,545,115},Rot(7,90,0),1.04f);
        OfficePaper("InTray",{222,603,114},Rot(-14,-90,0),18.3f,0x469bb4);
        OfficeForms::InstallCollation(*this);
        GlowAt("DeskNerve",{246,602,146},0xffcbb6,97,142);
        // Output sinks under the closed filing cabinet, where the old name disappears.
        MouthRig("Wages",{-126,652,123},Rot(3,-90,0),.85f);
        OfficePaper("Stub",{-121,623,120},Rot(-13,-90,-12),16.4f,Butter);
        for(int i=0;i<6;i++)
        {
            FName Id=K(TEXT("SalaryCoin"),i);
            Piece(Id,"Disk",{-130,-2,0},{8,8,2.3},0xf6b34e,Rot(0,0,68),nullptr,.54f);
        }
    }
    else if(Pass==1)
    {
        // A payroll return line follows the skirting. It leads directly into the printer.
        for(int i=0;i<3;++i)
        {
            uint32 Tone=Pipes[i];
            Flex(K(TEXT("HeadFeed"),i),{{223.+i*8,540,114},{224.+i*8,519,183},{195.+i*15,530,255},
                {189.+i*19,417,297},{134.+i*18,179,293},{80.+i*20,-29,311},{32.+i*20,-180,300},
                {30.+i*19,-244,302},{-63.+i*14,-387,292},{-56.+i*23,-596,220}},4.4f,Tone,.16f,.2f);
            // Diagnostic chambers and plated disks mark the numbered reed valves.
            for(int j=0;j<2;j++)
            {
                bool Rev=j==1;
                V At=Rev?V(-749,351+(1-i)*39,112):V(-9+(i-1)*37,-570,115);
                Rot Facing=Rev?Rot(0,0,0):Rot(4,90,0);
                auto Name=K(TEXT("Reed"),j,i);
                auto* Node=Root(Name,At,Facing);
                Piece(NAME_None,"Ruffle",{-5,0,-1},{33,35,52},Tone,Rot::ZeroRotator,Node,.17f);
                Piece(NAME_None,"Bladder",{0,0,0},{32,33,44},Tone,Rot(25,0,0),Node,.22f);
                Piece(Key(Name,TEXT("Seal")),"Rim",{14,0,0},{7.3,25,21},Light[i],Rot::ZeroRotator,Node,.54f);
                Piece(NAME_None,"Lens",{14,0,0},{4,24,17},Wine,Rot::ZeroRotator,Node,.15f);
                for(int m=0;m<=i;m++)Piece(NAME_None,"Roll",{16.6,5.*m-2.5*i,0},{3.13,2.4,8.6},Milk,Rot::ZeroRotator,Node,.49f);
                for(int m=0;m<3;m++) Piece(NAME_None,"Pulse",{-3.,.0,17.+m*3.8},{3.1,21.-m*2,24.-m*2},m==0?Heel:Tone,Rot(90,0,0),Node,.31f);
                for(int m=0;m<3;m++)Piece(NAME_None,"Pea",{2.,(m-1)*7.,-22.},{17,12,13},Cherry,Rot(55,0,m*11),Node,.21f);
                Piece(Key(Name,TEXT("Post")),"Folio",At,{24,16,2},Milk,Facing,nullptr,.42f);
                OfficeForms::InstallReeds(*this,Node,Name,i);
            }
        }
        GlowAt("PrintGlow",{-35,-510,173},0xffd6c3,95,176);
        GlowAt("CenterGlow",{-654,298,182},0xffd9bc,148,227);
    }
    else if(Pass==2)
    {
        // Articulated shutters: relay and area cameras, then the director's three relays.
        for(int i=0;i<5;i++)
        {
            V Point=Eyelines[i];
            EyeRig(K(TEXT("Bioptic"),i),Point,Angles[i],i<2?1.03f:1.32f);
            V T=Point-Angles[i].Vector()*15;
            Flex(NAME_None,{T,T+V(0,0,44),T+V(19,-9,91),{T.X,T.Y,308}},5.3f,Cherry,.18f,.16f);
        }
        // A pair of small, imperfect stripes visible only below a desk in the robot feed.
        for(int j=0;j<2;j++)
        {
            for(int i=0;i<11;i++)
                Piece(NAME_None,"Sheet",{725.+9*j,504.-i*21,.41},{1.5,16,.18},0xffc969,Rot(0,Wave(i)*3.1,0),nullptr,.93f);
            for(int i=0;i<37;i++)
                Piece(NAME_None,"Sheet",{711.-i*22,279.+10.*j,.41},{16,1.55,.18},0xffc969,Rot(0,Wave(i)*2.5,0),nullptr,.93f);
        }
        Piece(NAME_None,"Ring",{729,283,.41},{28,28,.27},0xffcd76,Rot::ZeroRotator,nullptr,.88f);
    }
    else if(Pass==3)
    {
        // Distinct from the eyes, office chairs grow a woven cuff that shortens on each seal.
        for(int i=0;i<8;i++)
        {
            V Base=Seats[i];
            float Side=(i==1||i==4||i==5||i==7)?-1:1;
            auto* Chair=Root(K(TEXT("Clamp"),i),Base,Rot(0,Side<0?180:0,0));
            for(int m=0;m<2;m++)
            {
                int D=m?1:-1;
                Piece(NAME_None,"Petal",{20,19.*D,66},{22,15,51},0x833856,Rot(-23,0,8*D),Chair,.18f);
                Piece(NAME_None,"Bladder",{17,19.*D,54},{14,13,22},0x9a4158,Rot(22,0,0),Chair,.19f);
            }
            if(i>0)
            {
                Flex(K(TEXT("Quota"),i),{{15,22,75},{22,26,96},{17,0,112},{22,-26,96},{15,-22,75}},2.6f,Coral,.28f,0,0,Chair);
            }

        }
        OfficeForms::InstallSprings(*this);
        Breathing(*this,Seats,true,0);
    }
    else if(Pass==4)
    {
        GlowAt("SeatGlow",{769,469,128},0xffcab3,46,144);
        // Repeated folds in the wall rise and exhale without blocking the walking plane.
        for(int i=0;i<13;i++)
        {
            V At(-146.+Wave(i*1.3f)*2.5,5.+i*43.,169.+Wave(i*.51f)*63);
            // Keep the original tapestry and the director door clear throughout
            // the full breathing cycle, including when restored at a new phase.
            if(At.Y>18&&At.Y<286)continue;
            Piece(K(TEXT("Gill"),i),"Petal",At,{45,62,187.+69*Wave(i*1.3f)},i%3==0?0x855876:0x644562,Rot(-1,0,10),nullptr,.18f);
        }
        for(int i=0;i<11;i++)
        {
            float D=2*UE_PI*i/11.f;
            V At(-767+18*Wave(D*2),449+14*Wave(D),219+53*Wave(D+.43f));
            Piece(K(TEXT("Cortex"),i),"Petal",At,{84,34,82},i%2?Cherry:0xae526b,Rot(0,36.+i*9,i*33),nullptr,.24f);
        }
        // One punch slot for each desk. Keep the board on the rear wall clear of
        // her head. The cable never runs through the work surface or the player lane.
        ActorBody("RegistryDrive",TEXT("Registry"),{-446,476,209},Rot(0,-90,0));
        for(int J=0;J<8;J++)
        {
            float Q=(J+.5f)*UE_TWO_PI/8;
            V Endpoint(-446+79*Wave(Q),468,209+79*FMath::Cos(Q));
            V Rim(-446+92*Wave(Q),461,207+91*FMath::Cos(Q));
            V Start(-88,236.+J*11,302);
            const float X=-210-J*16.;
            auto Side=J>3?-1.:1.;
            V Bend(-446+Side*(122+J*5.),452,265.+J*2);
            Flex(NAME_None,{Start,{X,417.,301.-J*2},Bend,Rim,Endpoint},2.49f, J%2?0x863350:0xb74161,.24f,.21f);
            Piece(NAME_None,"Egg",Rim,{12,11,13},0x8d2e4c,Rot::ZeroRotator,nullptr,.41f);
            Piece(K(TEXT("StaffNode"),J),"Disk",Rim-V(0,5,0),{6.3,6.3,3.7},Light[J%3],Rot(90,-90,0),nullptr,.65f);
        }
        for(int I=0;I<3;I++)
        {
            V Cord0(-519,461,198.+I*13.);
            Flex(NAME_None,{Cord0,{-563.,464,214.+I*19.},{-633.,444.+I*9,185.+I*25.},{-722.,458.,208.+I*15.},{-765.,422.,218.}},
               3.73f, I==2?0x944472:0xaa3454,.32f,.37f);
            Piece(K(TEXT("Splice"),I),"Egg",V::ZeroVector,{10.,10.,10.},Light[I],{},nullptr,.77f);
        }
        GlowAt("RegistryFill",{-387,391,251},0xff987d,98,172);
        Piece("Sinus","Bladder",{-774,421,227},{87,110,118},Heel,Rot(0,0,8),nullptr,.22f);
        for(int i=0;i<3;i++)
        {
            V P=Pins[i];
            Piece(K(TEXT("Link"),i),"Pulse",P,{7,33,34},Rose,Rot(0,-90,0),nullptr,.62f);
            Piece(K(TEXT("Knot"),i),"Pea",P,{21,21,24},Cherry,Rot(0,75,18),nullptr,.45f);
            Flex(K(TEXT("Feeder"),i),{{-762,428,217},{-674.+i*38,459.,244.+i*16},{-443.,449.-i*11,292.-i*15},P+V(i==2?-56:0,0,111),P},3.6f,Cherry,.25f,.28f);
        }
    }
    else if(Pass==5)
    {
        OfficeForms::InstallDeputy(*this);
        // The two hands' index pads landed at (-442,319) and (-425,320).
        // The older board sat under only the left hand. Align the carved keys, and
        // angle them to the authored reach in AN_Office rather than moving the wrists.
        Piece(NAME_None,"Frame",{-434.,318.4,78.45},{50.8,17.9,2.1},0x2c3246,Rot::ZeroRotator,nullptr,.23f);
        for(int Row=0;Row<4;++Row)
        {
            for(int KeyId=0;KeyId<13;++KeyId)
            {
                bool Space=Row==0&&KeyId==6;if(Row==0&&KeyId>3&&KeyId<9&&!Space)continue;
                double Y=312.25+4.1*Row;
                Piece(Row==2&&KeyId==9?FName("ReturnCap"):NAME_None,"Key",{-434.+(KeyId-6)*3.71,Y,79.58+.073*(319-Y)},
                    {Space?18.:3.48,3.88,1.41},Space?0xc47f72:KeyId==12?0xd78c6c:(KeyId+Row)%4?0x6e7e91:0x516579,Rot(0,0,4),nullptr,.26f);
            }
        }
        // Keep the role-specific props at their corresponding locations in both spaces.
        OfficePaper("History",{268,142,80},{0,7,0},18.8f,Butter);
        OfficePaper("SealForm",{617,399,81.5},{0,-8,0},15.4f,Coral);
        Piece(NAME_None,"Pillow",{-305,-312,79.8},{38,42,3},0x38889b);
        Piece(NAME_None,"Tablet",{-306,-334,77},{53,112,5},Iron);
    }
}


void AShiftScenery::Motion(float Dt)
{
    auto& D=*Dir;auto& R=D.R;
    const auto Step=D.Current;
    const auto* Tune=D.Tuning();
    float Time=D.Clock,T=Time*FMath::Max(.03f,Tune->Breathe);
    float Breath=Wave(T*1.18f);
    bool Watched=D.WatchVisible();
    bool Busy=R.SceneAction==13||R.SceneAction==23;
    const float Open=Watched?(D.OpenEye?1.f:D.WatchSoon?.38f:0.f):.92f-.88f*Bell(Frac(T*.168f),.73f,.038f);
    float& Op=Times.FindOrAdd("Aperture");
    Op=FMath::FInterpTo(Op,Open,Dt,FMath::Max(.62f,Tune->EyeSpeed)*6.f);
    float Stim=D.OpenEye?1.65f:D.WatchSoon?.92f:.31f;
    uint32 Glow=D.OpenEye?0xff4138:D.WatchSoon?0xffb548:0x5aa8ab;
    Tint("RedLamp",Glow,Stim);
    Tint("WatchLight",Glow,Stim);
    Pose("WatchHead",V::ZeroVector,Rot(0,Watched?(1-Op)*28:12*Wave(T),0));
    Pose("WatchLens",{0,Watched?(1-Op)*-7:0,0},Rot(0,Watched?(1-Op)*28:0,0));
    Pose("WatchLight",{0,Watched?(1-Op)*-9:0,0});
    if(Step<EShift::Pocket && !D.Split() && !R.Inside)return;
    Breathing(*this,Seats,false,Dt);
    V Player=D.Split()?D.BotPos()+V(0,0,5):D.Here()+V(0,0,64);
    // Sample the existing deformation clips with the same aperture phase as the alert.
    auto Sync=[&](USkeletalMeshComponent* Target,float Frame)
    {
        if(Target && Target->GetSingleNodeInstance())
        {
            auto* A=Target->GetSingleNodeInstance();
            A->SetPlaying(false); A->SetPosition(Frame/30.f,false);
        }
    };
    float Looking=Blend(Player.Y,-180,414);
    Sync(Loom,Op<.97f?25+Op*83:FMath::Lerp(121.f,156.f,Looking)+Wave(T*2.55f)*2.f);
    Sync(Lens,Op<.97f?21+Op*34:FMath::Lerp(71.f,161.f,Looking)+Wave(T*2.15f)*2.f);
    for(int I=0;I<5;++I)
    {
        bool Released=I>=2&&(Step>EShift::Blind||(Step==EShift::Blind&&(R.Bits&(1<<(I-2)))));
        float& Turn=Times.FindOrAdd(K(TEXT("Deflect"),I));
        Turn=FMath::FInterpTo(Turn,Released?1.f:0.f,Dt,5.8f);
        FName Name=K(TEXT("Bioptic"),I);
        Pose(Name,{0,0,2.3*Breath},Rot(0,94*Turn+7*Wave(T*.58f+I)+FMath::Clamp(float((Player-Eyelines[I]).Rotation().Yaw-Angles[I].Yaw),-16.f,16.f),3.6f*Wave(T*.95f)));
        MoveEye(Name,Released?.04f:Op,Player,.9f+.19f*Op);
    }

    int Pick=FMath::RoundToInt(D.LastPress);
    OfficeForms::Collate(*this,Dt,Breath);
    MoveMouth("Wages",.25f+.61f*Bell(Frac(T*.52f),.79f,.17f),Wave(12*T)*.33f);
    Pose("Stub",V(0,Breath*2,Wave(T)*1.9),Rot(Breath*4,0,0));
    for(int i=0;i<6;i++)
    {
        float U=Frac(T*.52f+i/6.f);
        Pose(K(TEXT("SalaryCoin"),i),V(4+9*Wave(U*5),556+65*U,132+8*Wave(5*U)),Rot(360*U,65*U,0),Same(InOut(U,0,.13f,.87f,1)*.9f+.02f));
    }
    // The printer's three contractions return as the final counter-order, reversed.
    for(int j=0;j<2;j++)
    {
        bool Reversed=j==1;
        bool Playing=Busy&&Step==(Reversed?EShift::Reverse:EShift::Duct);
        int Beat=FMath::FloorToInt(R.Phase/.75f);
        bool Listening=Playing&&Beat>=0&&Beat<3+R.Part;
        float Local=Frac(R.Phase/.75f);
        bool CanPlay=(!Reversed&&Step<=EShift::Duct)||(Reversed&&Step>=EShift::Door&&Step<=EShift::Reverse);
        if(Listening&&int(Times.FindRef(K(TEXT("PulseCue"),j)))!=Beat+1)
        {
            D.Sound("Gulp",.55f,ESoundBus::FX,.87f+.22f*(Reversed?2-Beat:Beat));
            Times.Add(K(TEXT("PulseCue"),j),Beat+1);
        }
        if(!Listening)Times.Add(K(TEXT("PulseCue"),j),0);
        for(int i=0;i<3;i++)
        {
            FName Name=K(TEXT("Reed"),j,i);
            bool BeatOn=Listening&&((Reversed?2-Beat:Beat)==i);
            float U=Playing?(BeatOn?InOut(Local,0,.24f,.64f,.99f):!Listening&&Pick==i?D.HitTime/.36f:0.f):
                CanPlay?.21f+.18f*Wave(T*2.3f-i):.04f;
            if(!CanPlay)U=0;
            if(!Reversed)OfficeSet::CopyRoom::Pulse(*this,i,U,T);
            Pose(Name,{0,0,U*4},Rot(0,7*U,0),{1+.24*U,1+.22*U,1+.27*U});
            Tint(Key(Name,TEXT("Seal")),U>.42?Milk:Light[i],U>.42?1.26f:.48f);
            FName Tube=K(TEXT("Feed"),j,i);
            const V Base=Rest[Name].GetLocation();
            V Up=Base+V(0,0,25);
            if(j==0)Flex(Tube,{Up,Up+V(Wave(T+i)*5,-3,17),Up+V(Wave(T-i)*4,-18,49),{-57.+i*23,-596,220}},7.7f,Pipes[i],.18f,.1f+U*.83f,-R.Phase*1.06f-i*.1f);
            else Flex(Tube,{Up,Up+V(3.,8*Breath,24),{-668.+i*9,392.+i*26,215.+15*i},{-731,415,171}},7.95f,Pipes[i],.18f,.1f+.78f*U,R.Phase*1.18f);
            FName Flap0=Key(Name,TEXT("Post"));
            Hide(Flap0,!Playing||U<.031f);
            if(U>.01f)
            {
                Pose(Flap0,j==0?V(0,18+U*20,-4.-6*U):V(17+U*20,0,-2.-6*U),Rot(-16*U,0,U*5),Same(.09+.77*U));
            }
        }
    }
    float SealLoad=FMath::Clamp(float(R.Stamps)*.092f,0.f,1.f)*Tune->Contraction;
    for(int i=0;i<8;i++)
    {
        float U=Step>EShift::Bands?0:SealLoad;
        Pose(K(TEXT("Clamp"),i),V(0,0,1.35*Wave(T*1.04f+i)),Rot(0,0,0),{1,1.19-.16*U,1+.036*Wave(T+i)});
    }
    OfficeForms::Valves(*this,Dt);
    OfficeForms::Springs(*this,Dt,Breath);
    for(int i=0;i<13;i++)Pose(K(TEXT("Gill"),i),V(2.82*Wave(T+i*.55f),0,Breath*2.),Rot(3*Wave(T+i),0,0),{1+.13*Wave(T*1.53f+i),1,1+Breath*.038});
    for(int i=0;i<11;i++)Pose(K(TEXT("Cortex"),i),V(Breath*4.,Wave(T+i)*4.,2*Wave(T*1.37f+i)),Rot(6*Wave(T+i*.3f),0,0),Same(1+.052*Wave(T*1.66f+i*.36f)));
    Pose("Sinus",V::ZeroVector,Rot(0,0,Breath*3),Same(1+.047*Wave(T*2.2f)));
    if(Step>=EShift::Door)
    {
        OfficeForms::Deputy(*this,T);
        const bool LooseEnds=(Step>EShift::Answer)||(Step==EShift::Answer&&!R.Has("Disengaging"));
        const bool Releasing=Step>=EShift::Answer;
        const float Tempo=Step==EShift::Recognition?R.Time:Time;
        Perform("RegistryDrive",Releasing?"Disengage":"Pressure",LooseEnds?4.1f:Releasing?R.Time:Tempo,1,!Releasing);
        for(int J=0;J<8;++J)
        {
            bool Enabled=R.LinkMask&(1<<(J%3));
            float Lift=Enabled?Bell(Frac((Tempo-J*.5f)*.25f),.5f,.146f):0;
            FName Desk0=K(TEXT("StaffNode"),J);
            Pose(Desk0,V(0,-2.4f*Lift,0),Rot::ZeroRotator,Same(.87f+.39f*Lift));
            Tint(Desk0,Enabled?Light[J%3]:0x4f485e,Enabled?.66f:.11f);
        }
        for(int I=0;I<3;I++)
        {
            FName Child=K(TEXT("Splice"),I);
            float Wave0=Frac(Tempo*.5f+.33f*I);
            V Bulb=FMath::Lerp(V(-519,461,198.+I*13.),V(-765.,422.,218.),Wave0);
            Bulb.Z+=(I-1)*15*Wave(UE_PI*Wave0);
            Pose(Child,Bulb,Rot(0,I*41.,0),Same(.83+.37*Wave(UE_PI*Wave0)));
            Hide(Child,Releasing||!(R.LinkMask&(1<<I)));
        }
        // The cable guide is fixed to the building. Its free end follows
        // the same hand in both versions of the performance.
        const bool Normal=Step>EShift::Recognition||(Step==EShift::Recognition&&R.Time>3.04f);
        auto* Puppet=Normal?Finch.Get():Boss.Get();
        auto Bone=[&](FName Name,V RestPos)
        {
            if(!IsValid(Puppet)||Puppet->GetBoneIndex(Name)==INDEX_NONE)return RestPos;
            const V Tip=Puppet->GetSocketLocation(Name)-Mount;
            return V::DistSquared(Tip,RestPos)<3600?Tip:RestPos;
        };
        const V Touches[]={Bone("hand_R",Fingers[0]),Bone("hand_L",Fingers[1]),Bone("upperarm_L",Fingers[2])};
        const V Ends[]={Bone("upperarm_L",{-470,388,96}),Bone("neck",{-448,390,104}),Bone("upperarm_R",{-426,384,96})};
        for(int i=0;i<3;i++)
        {
            bool Opened=Step>EShift::Untie||(Step==EShift::Untie && (R.Bits&(1<<i)));
            float& Out=Times.FindOrAdd(K(TEXT("Reel"),i));
            Out=FMath::FInterpTo(Out,Opened?1.f:0.f,Dt,4.3f);
            float A0=FMath::Fmod(R.Time+1.25f*i,5.f);
            bool Loose=Step==EShift::Untie && R.Has("Cut") && (A0<=2.45f||D.Settings->Assist);
            FName Ring=K(TEXT("Link"),i),Knot=K(TEXT("Knot"),i);
            Tint(Ring,Opened?Sea:Loose?Mint:Milk,Loose?.51f:1.48f);
            V Eyelet=Touches[i];
            if(i<2)
            {
                // Cuff rests against the two measured forearms. Its enamel socket
                // faces the ceiling even when the hand hangs freely from the cable.
                const FName Cuff=K(TEXT("EnamelCuff"),i);
                V Axis=(Bone(i?"forearm_L":"forearm_R",Eyelet+V(0,18,1))-Eyelet).GetSafeNormal();
                if(Axis.IsNearlyZero())Axis=V(0,1,0);
                const Rot Frame=FRotationMatrix::MakeFromXZ(Axis,V::UpVector).Rotator();
                const V Wrist=Eyelet+Axis*2.45;
                const float Release=Blend(Out,.08f,.90f);
                const V Slide=V(0,0,6.4*Release);
                Pose(Cuff,Wrist+Slide,Frame,Same(.86-.76*Release));
                Hide(Cuff,Out>.86f);
                Eyelet=Wrist+Frame.RotateVector(V(.39,0,4.03));
            }
            else Eyelet+=V(-1,-1,1.64);
            V Anchor0=Pins[i],End=FMath::Lerp(Eyelet,Anchor0+V(0,0,-28),Out);
            auto Thread=K(TEXT("Thread"),i);
            Flex(Thread,{Anchor0,FMath::Lerp(Anchor0,End,.23)+V(9*Wave(T+i),3,Loose?-12:(i==2?-8:16)),FMath::Lerp(Anchor0,End,.58)+V(Wave(i+T)*5,2,Loose?-6:(i==2?-9:19)),End},
                i==2?1.46f:1.12f,Pipes[i],.29f,.22f,T*1.2f+i*.23f);
            Hide(Thread,Out>.976f);
            // Draw each released tether up its sheath. No cut pieces hanging overhead.
            const V Socket0(-762,428,217);
            auto Ended=[&](V A){return FMath::Lerp(A,Socket0,double(Out*.996f));};
            auto Feeder=K(TEXT("Feeder"),i);
            if(Out<.975f)
                Flex(Feeder,{Socket0,Ended({-674.+i*38,459.,244.+i*16}),Ended({-443.,449.-i*11,292.-i*15}),Ended(Anchor0+V(i==2?-56:0,0,111)),Ended(Anchor0)},3.6f,Cherry,.3f,.26f,T*.6f);
            Hide(Feeder,Out>=.975f);
            V ShiftUp=(Socket0-Anchor0)*Blend(Out,.53f,.996f);
            Pose(Ring,ShiftUp+V(0,0,2*Wave(T+i)),Rot(0,50*Out,0),Same((1-Out*.78f)*(Loose?1.13f:.95f)));
            Pose(Knot,ShiftUp+V(0,0,-8*Out),Rot(0,Breath*6,0),Same(1-Out*.88f));
            Hide(Ring,Out>=.975f);Hide(Knot,Out>=.975f);
            bool Locked=(R.LinkMask&(1<<i))!=0;
            float& Slack=Times.FindOrAdd(K(TEXT("Pull"),i));
            Slack=FMath::FInterpTo(Slack,Locked?0.f:1.f,Dt,3.6f);
            FName Cord=K(TEXT("Nerve"),i);
            V Reach=FMath::Lerp(Ends[i],V(-766,414,224),Slack);
            Flex(Cord,{{-765,422,218},{-645.,457.,232.+i*15},{-552.-Slack*150,454.+i*6,190.+i*16+Wave(2*T+i)*5},FMath::Lerp(Ends[i]+V(-18.,36.,17.+i*12.),V(-750,419,226),Slack),Reach},3.3f,Cherry,.24f,.44f,T*.67f);
            Hide(Cord,Slack>.97f);
        }
    }
    else
    {
        Perform("RegistryDrive","Pressure",Time,.54f,true);
        for(int I=0;I<3;I++)Hide(K(TEXT("Splice"),I),true);
    }
}
