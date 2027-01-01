#include "ShiftAlbum.h"

namespace Margins
{
namespace
{
constexpr uint32 Chestnut=0x703142, InkBlue=0x254889, Paprika=0xce434a, Chartreuse=0x88b871;
void Lighthouse(Print& B,V P,float Z)
{
    B.Tube(P,P+AtZ(14),16,12,Cotton,6,17);
    B.Tube(P+AtZ(14),P+AtZ(26),12,10,Ruby,2,17);
    B.Tube(P+AtZ(26),P+AtZ(42),10,8,Cotton,6,17);
    B.Tube(P+AtZ(42),P+AtZ(46),14,14,JadeBlue,4,24);
    B.Tube(P+AtZ(46),P+AtZ(59),8,8,Gold,8,12);
    for(int I=0;I<6;I++)
    {
        V At=P+Radial(I*UE_DOUBLE_PI/3.)*9;
        B.Line(At+AtZ(46),At+AtZ(59),1,Iron);
    }
    B.Tube(P+AtZ(59),P+AtZ(68.+Z),14,.31,Paprika,2,17);
}
void Coffee(AShiftScenery& S,Print& B,bool Start,float U,float T)
{
    if(Start)
    {
        B.Tube({0,0,3},{0,0,16},133,153,Honey,2,64);
        B.Tube({0,0,16},{0,0,19},153,150,Biscuit,6,64);
        B.Portrait({0,0,19.13},V(0,150,0),V(150,0,0),0);
        B.Loop({0,0,19.3},146,2,Lagoon,64,2);
        B.Loop({0,0,20.8},131,2,Amber,64,2);
        B.Finish(S);
        B.Tube({},{0,0,9},73,73,Biscuit,2,50);
        B.Tube({0,0,9},{0,0,38},73,97,Paprika,6,64);
        B.Tube({0,0,38},{0,0,91},97,97,Ruby,6,64,false);
        B.Loop({0,0,91},95.6,4.65,Biscuit,64,6);
        B.Tube({0,0,58},{0,0,92.5},92,92,Chestnut,6,64,false);
        B.Tube({0,0,46},{0,0,65},92.1,92.1,0x512338,6,64);
        B.Loop({0,0,65},89,2.56,0xbf6e42,64);
        B.Loop({26,0,65.31},35,.91,0x975541);B.Loop({14,-4,65.35},57,.95,0x975541);
        for(int i=0;i<24;i++)
        {
            double A=i*(2.*UE_DOUBLE_PI)/24;
            V X=About(A,88.,65.2);
            B.Ellipse(X,{6.+(i%4),5.+i%4,3.2},0xc17842,6,10,4);
            B.Ellipse(About(A,96.,67),{9,8,8},i%2?Biscuit:Gold);
        }
        B.Handle({0,93,55},V(0,56,0),AtZ(27),9,Ruby);
        B.Loop({0,0,53},96.4,1.21,Biscuit,64);
        B.Finish(S,"Coffee");
        B.Ellipse({-11,-31,1},{92,66,7},Lagoon);
        B.Ellipse({-8,-37,5},{66,41,5.1},Biscuit);
        Lighthouse(B,{-17,-38,6},0);
        for(int i=0;i<3;i++)
        {
            V P(-15.-12.*i,-6+14.*i,4.);
            B.Tube(P,P+AtZ(21),2,2,Chestnut);
            B.Tube(P+AtZ(13),P+AtZ(41-i*5),8,0,Jade,0,9);
        }
        B.Finish(S,"Island");
        B.Ellipse({},V(18,43,6),Ruby);
        B.Soft({0,-3,6},{18,22,9},3,Biscuit);
        B.Block({0,-4,14},{4,4,9},Coral);
        B.Finish(S,"Ferry");
    }
    float Slide=Blend(U,0,.88f), Land=Blend(U,.39f,1.f);
    S.Pose("Coffee",V(4-12*Slide,249*Slide,21-19*Slide+57*Wave(Slide*UE_PI)),Rot(0,-4+68*Slide,0),Same(1.-Slide*.09f));
    S.Pose("Island",AtZ(19.4),Rot::ZeroRotator,V(1,1,.004+Land));
    S.Pose("Ferry",V(27*Wave(T*.98),66+9*Wave(.9*T),20.+3.6*Land+Land*Wave(T*3.1)),Rot(0,55,-6*Wave(T*1.8)),Same(Land+.003));
    S.Hide("Island",U<.42f);S.Hide("Ferry",U<.42f);
}
void Binding(AShiftScenery& S,Print& B,bool Start,float U)
{
    if(Start)
    {
        B.Soft({0,122,5},{317,247,10},9,JadeBlue);
        for(int i=0;i<7;i++)
            B.Soft({-.82*i,126.-i*.52,11.+3*i},{296,225,3.5},5,i%2?Biscuit:Cotton);
        B.Flat({-4,123,31.14},217,283,2);
        B.Soft({0,0,10},{301,14,20},5,Iron);
        for(int i=0;i<6;i++){
            V H(126-i*50.,0,38);
            B.Local(H,Rot(90,0,0));B.Loop({},15,2.21,Honey,22,4);
        }
        B.Local({});B.Finish(S,"Inside");
        B.Soft({0,120,0},{316,244,8},7,Lagoon,2);
        B.Flat({0,120,4.62},232,306,1);
        B.Panel({31,120,-4.82},V(0,-104,0),V(61,0,0),17);
        B.Panel({-85,120,-4.84},V(0,-92,0),V(46,0,0),16);
        B.Finish(S,"Cover");
        for(int i=0;i<2;i++){
            B.Soft({},V(31,148,3),5,i?0xe24a4e:Honey);
            B.Flat({0,0,1.83},87,26,i?20:19);
            B.Finish(S,K(TEXT("Invoice"),i));
        }
    }
    float Open=Blend(U,.05f,.95f);
    V P(6.,-117+119.*Open,1);
    S.Pose("Inside",P);
    S.Pose("Cover",P+AtZ(37+15*Wave(Open*UE_PI)),Rot(0,0,-168*Open));
    for(int i=0;i<2;i++)
        S.Pose(K(TEXT("Invoice"),i),P+V(-43.-47.*i,144.+95*Blend(U,.45f,.96f),21-i*4.));
}
void Supper(AShiftScenery& S,Print& B,bool Start,float U,float T)
{
    if(Start)
    {
        B.Soft({0,0,6},{277,453,12},39,Chestnut);
        B.Soft({0,0,12},{261,437,3},31,0xc8704f);
        B.Flat({-97,0,13.88},155,60,20);
        for(int i=0;i<2;i++)
        {
            B.Local({5.,(i?1.:-1.)*102.,15});
            B.Tube({},{0,0,11},55,57,InkBlue,2,44);
            B.Tube({0,0,11},{0,0,65},57,96,Cotton,6,64,false);
            B.Tube({0,0,17},{0,0,65},51,90,Biscuit,6,64,false);
            B.Tube({0,0,8},{0,0,17},51,51,Cotton,6,44);
            B.Loop({0,0,65},93,4.71,InkBlue,48,2);
            for(int j=0;j<32;j++)
            {
                V Q=About(UE_TWO_PI*j/32,82.,52);
                B.Ellipse(Q,V(9,8,8),j%2?InkBlue:Lagoon);
            }
            if(i)
            {
                B.Tube({0,0,39},{0,0,49},71,75,0xe97d30,2,52);
                for(int k=0;k<12;k++)
                {
                    V P=About(k*2.4,24+k*2.3,49.+k%3);
                    B.Loop(P,15.+k*.42,1.73,k%2?0xfebb5d:Biscuit,20,6);
                    B.Tube(P,P+AtZ(3.2),6,6,k%3?Chartreuse:Paprika,0,8);
                }
                B.Ellipse({14,23,54},{68,54,9.35},Cotton,6,23);
                B.Ellipse({16,24,60},V(33,32,12),Gold,6);
                for(int j=0;j<6;j++)B.Ellipse({-31.+6*j,-20.-3*j,53.2},{34,14,6},j%2?Lagoon:Jade);
            }
            else
            {
                B.Loop({-9,0,17.4},23,1.7,0xd68232,24);
                B.Ellipse({-18.,32,17.4},V(13,22,2.1),0xd68232);
            }
            B.Local({});
            B.Finish(S);
            B.Tube({0,0,0},AtZ(12),97,94,i?Sea:Honey,2,56);
            B.Portrait(AtZ(12.62),{0,92,0},{92,0,0},3);
            B.Finish(S,K(TEXT("Bowl"),i));
        }
        for(int i=0;i<2;i++)B.Tube({-136,-188.+10*i,18},{119,-224.+10*i,27},3.62,2,0x703641,5);
        B.Finish(S);
        for(int j=0;j<3;j++)
        {
            for(int i=0;i<14;i++){
                auto Bend=[&](double A){return V(Wave(A*4)*7,Wave(A*7)*9,55*A);};
                B.Tube(Bend(i/14.),Bend((i+1)/14.),2.39-i*.16,2.24-i*.16,Cotton,8,6);
            }
            B.Finish(S,K(TEXT("Spiral"),j));
        }
    }
    for(int i=0;i<2;i++)
    {
        float Lift=Blend(U,.34f*i,.65f+.35f*i);
        S.Pose(K(TEXT("Bowl"),i),V(5.+122*Lift,(i?1.:-1.)*(102+71*Lift),85.+82*Wave(Lift*UE_PI)-42*Lift),
            Rot(-51*Lift,19*Lift,0),Same(1.-.42*Lift));
    }
    for(int j=0;j<3;j++)
        S.Pose(K(TEXT("Spiral"),j),V(-23.+17*j,84.+j*21,82),Rot(0,30*T+j*89,0),V(1,1,.004+Blend(U,.74f,1.f)*(.8+.31*Wave(j*1.82+T*2))));
}

void Carbon(AShiftScenery& S,Print& B,bool Start,float U)
{
    if(Start)
    {
        B.Soft({0,0,5},{344,426,10},22,Marine,2);
        B.Soft({0,0,16},{317,370,11},11,Biscuit,0);
        B.Flat({0,0,21.87},357,304,5);
        B.Finish(S);
        B.Soft({},{202,282,2.32},5,0xffce5c);
        B.Flat(AtZ(1.37),279,199,4);
        B.Panel(AtZ(-1.5),V(0,-132,0),V(94,0,0),17);
        B.Finish(S,"YellowLeaf");
        B.Tube({-12,0,0},{8,0,0},2.56,2.56,Honey,4,12);
        B.Ellipse({-12,0,0},V(12,18,18),Ruby,6);B.Finish(S,"PushPin");
    }
    float Turn=Blend(U,.13f,.95f);
    S.Pose("YellowLeaf",V(24+70*Turn,-222*Turn,26+144*Wave(Turn*UE_PI)+8*Turn),
           Rot(0,-6.-5*Turn,-180*Turn),Same(1.-.53*Turn));
    S.Pose("PushPin",V(107+16*Turn,187.*Turn,39+41*Blend(U,0,.15f)-19*Turn),Rot(77,108*Turn,0));
}
void Timetable(AShiftScenery& S,Print& B,bool Start,float U,float T)
{
    // The printed map gets a ticket-sized bus. Every stop actually lies on
    // the line printed on the sheet in the room.
    const double X[]={149,262,490,603,732},Y[]={706,542,542,430,430};
    auto Spot=[&](int i){return V(330.*(.5-Y[i]/1024.),405*(X[i]/1024.-.5),29);};
    if(Start)
    {
        B.Soft({0,0,6},V(348,419,12),16,0x4b3764,2);
        B.Soft({0,0,14},V(336,410,5),6,Cotton);
        B.Flat(AtZ(17.),405,330,6);
        for(int I=0;I<5;++I)
        {
            V P=Spot(I);
            B.Tube(P-AtZ(12),P-AtZ(6),11,11,Ruby,2,24);
            B.Tube(P-AtZ(6),P-AtZ(5),7,7,Cotton,2,24);
        }
        B.Finish(S);
        B.Soft({0,0,19},V(75,34,27),8,Amber);
        B.Soft({1,0,39},V(71,32,19),7,Marine,2);
        B.Soft({0,0,51},V(76,35,7),7,Biscuit);
        B.Soft({-6,0,56},V(32,22,3),4,JadeBlue);B.Flat({-6,0,57.7},22,30,19);
        for(int i:{-1,1})
        {
            for(int j=0;j<3;j++)B.Block({j*16.-22,i*16.,37},{13,2.2,12},Sky);
            B.Tube({37,i*10.,19},{40,i*10.,19},4,4,Gold,8,14);
            for(int j:{-1,1})
            {
                V At(j*21.,i*14.,9.);
                B.Tube(At,At+V(0,i*6.,0),9,9,Ink,0,18);
                B.Tube(At,At+V(0,i*6.9,0),4,4,Cotton,0,12);
            }
        }
        B.Finish(S,"LocalBus");
        Lighthouse(B,{0,0,0},3);B.Finish(S,"SixSeventeen");
        for(int j=0;j<6;j++)
        {
            B.Ellipse({},V(9,8,12),Cotton);B.Ellipse({0,0,9},V(9,9,9),(j%2)?Biscuit:Gold);
            B.Finish(S,K(TEXT("Passenger"),j));
        }
    }
    double Index=FMath::Min(3.99999,double(U)*4.);
    int K0=int(Index);
    double L=Blend(Index-K0,.02f,.92f);
    V P=FMath::Lerp(Spot(K0),Spot(K0+1),L);
    V Delta=Spot(K0+1)-Spot(K0);
    Rot Facing=Delta.Rotation();
    if(K0>0)Facing.Yaw=FMath::Lerp((Spot(K0)-Spot(K0-1)).Rotation().Yaw,Facing.Yaw,double(Blend(Index-K0,0,.48f)));
    S.Pose("LocalBus",P+AtZ(-5.+5*Wave(L*UE_PI)),Facing);
    for(int j=0;j<6;j++)
    {
        int Station=(j+1)%4;
        V Wait=Spot(Station)+V(19.+(j%2)*9,1.-j*4,0);
        float Ride=Blend(Index,Station-.01f,Station+.31f);
        V In=P+Facing.RotateVector(V(-22.+8.*j,9,26));
        S.Pose(K(TEXT("Passenger"),j),FMath::Lerp(Wait,In,Ride)+AtZ(22*Wave(Ride*UE_PI)));
    }
    float Arrive=Blend(U,.76f,1.f);
    S.Pose("SixSeventeen",V(-16,137,18),Rot(0,8*Wave(T),0),V(1,1,.004+Arrive));
}
void Reads(AShiftScenery& S,Print& B,bool Start,float U)
{
    auto Spot=[](int i)
    {
        int X=i/5,Y=i%5;
        return V(57.-54*X,-133.+Y*64,14.);
    };
    if(Start)
    {
        B.Soft({0,0,5},V(341,365,9),9,InkBlue,2);
        B.Soft({0,0,10.5},V(329,354,4),4,Cotton);
        B.Flat(AtZ(12.6),346,320,7);
        B.Finish(S);
        for(int i=0;i<17;i++)
        {
            B.Portrait({},V(0,23.8,0),V(23.8,0,0),18,1.,28);
            B.Finish(S,K(TEXT("ReadSeal"),i));
        }
        B.Tube(AtZ(0),AtZ(6),28,28,Dusk,0,28);
        B.Tube(AtZ(6),AtZ(21),30,26,Paprika,2,32);
        B.Loop(AtZ(16),26.3,2.4,Honey,24,4);
        B.Tube(AtZ(21),AtZ(45),19,9.3,Amber,2,32);
        B.Ellipse(AtZ(51),V(44,44,38),Paprika,6,28,14);
        B.Tube(AtZ(67),AtZ(71),12,12,Gold,4,24);
        B.Finish(S,"Seventeenth");
    }
    float J=U*17.45f;
    int I=FMath::Min(16,int(J));double Link=Blend(J,I,I+.76f);
    float Air=FMath::Abs(Wave((J-I)*UE_PI));
    V Hand=FMath::Lerp(I?Spot(I-1):V(119.,-202.,44.),Spot(I),Link)+AtZ(31*Air);
    for(int i=0;i<17;i++)
    {
        S.Pose(K(TEXT("ReadSeal"),i),Spot(i),Rot(0,9*Wave(i*1.8),0));
        S.Hide(K(TEXT("ReadSeal"),i),J<i+.83f);
    }
    S.Pose("Seventeenth",Hand+V(0,-167,36)*Blend(J,16.98f,17.45f),Rot(0,9*Wave(U*4),-8*Air));
}
void SixMinutes(AShiftScenery& S,Print& B,bool Start,float U,float T)
{
    if(Start)
    {
        B.Soft({0,0,6},{308,486,12},23,0x1f4566,2);
        V P(0,-104,23);
        B.Tube(P-AtZ(10),P+AtZ(5),133,131,Paprika,2,64);
        B.Loop(P+AtZ(5),125,6,Honey,64,4);
        B.Portrait(P+AtZ(6),V(0,120,0),V(120,0,0),9);
        B.Tube(P+AtZ(7),P+AtZ(26),6,6,Iron,4);
        B.Tube(P+AtZ(26),P+AtZ(31),10,10,Ruby,2);
        B.Block(P+V(-29,0,12),V(87,9,6),Marine);
        B.Finish(S);
        B.Soft({43,0,0},V(116,6.6,4),3,Ink);
        B.Finish(S,"JustSix");
        B.Soft({50,0,0},V(129,2,2),1,Ruby);
        B.Ellipse({-12,0,1},V(14,11,3),Ruby);B.Finish(S,"SmallSecond");
        B.Soft({0,0,0},V(251,193,3),3,Cotton);
        B.Flat(AtZ(1.72),185,248,8);
        B.Finish(S,"CardTime");
        B.Soft({-147.,138,45.},{80,205,18},8,0x414264,2);
        B.Soft({-102.,138,51.},V(21,198,26),8,0x1b3652,2);
        for(int i=0;i<22;i++)B.Tube({-102.,37.+9*i,50.},{-102.,44.+9*i,50.},11.5,11.5,i%2?Honey:Paprika,2);
        B.Finish(S);
    }
    S.Pose("JustSix",V(0,-104,41),Rot(0,36*U,0));
    S.Pose("SmallSecond",{0,-104,47},Rot(0,113+6*T+114*U,0));
    S.Pose("CardTime",{U*104.-99,136.,34.3});
}

void Archive(AShiftScenery& S,Print& B,bool Start,float U,bool Pay)
{
    if(Start)
    {
        B.Soft({0,0,7},V(305,347,14),12,Pay?Marine:0x347786);
        B.Soft({-28,0,22},V(247,330,9),9,Pay?Dusk:JadeBlue);
        B.Soft({74,0,16},V(97,339,10),6,Pay?Dusk:JadeBlue);
        B.Finish(S);
        B.Soft({},V(296,306,3),6,Cotton);
        B.Flat(AtZ(1.77),298,287,Pay?14:13);
        B.Finish(S,"Payroll");
        if(Pay)
        {
            B.Soft({},{89,297,3},4,0xfacd65);
            B.Soft({0,66,2},{57,115,2},3,0xffbd4b);
            for(int i=0;i<12;i++)B.Block({0,-122.+8.5*i,2},{45,1.+i%4,1.5},Chestnut);
            B.Finish(S,"Masking");
        }
        else
        {
            B.Soft({},{103,146,4},3,0xffda5a);
            B.Flat(AtZ(2.13),142,100,15);B.Finish(S,"Masking");
        }
        B.Soft({-59,0,63},V(202,333,10),10,Pay?0xb4454e:Lagoon,2);
        for(int I=0;I<5;I++)
            B.Block({-84.+I*14.,-83.,70.},V(5,109.-I*11,3),Biscuit);
        B.Soft({-60.,77,71},V(77,114,4),10,Amber);
        B.Flat({-60.,77,73.4},106,73,21);
        B.Finish(S,"Pocket");
    }
    float Slide=Blend(U,0,.94f);
    S.Pose("Payroll",V(24.+8*Slide,-97*Slide,42.+54*Slide),Rot(5-11*Slide,5-9*Slide,0));
    S.Pose("Pocket",{0,201*Slide,-16.*Slide},Rot(0,11*Slide,0));
    S.Pose("Masking",V(-36.+41*Slide,137*Slide,80+31*Wave(Slide*UE_PI)+14*Slide),
           Rot(0,4.-13.*Slide,0),Same(Pay?1.-Slide*.29:1.34));
}
}
void Objects(AShiftScenery& S,int Kind,bool Start,float Phase,float Clock)
{
    Print B;
    switch(Kind)
    {
        case 0:Coffee(S,B,Start,Phase,Clock);break;
        case 1:Binding(S,B,Start,Phase);break;
        case 2:Supper(S,B,Start,Phase,Clock);break;
        case 3:Carbon(S,B,Start,Phase);break;
        case 4:Timetable(S,B,Start,Phase,Clock);break;
        case 5:Reads(S,B,Start,Phase);break;
        case 6:SixMinutes(S,B,Start,Phase,Clock);break;
        case 7:case 8:Archive(S,B,Start,Phase,Kind==8);break;
        default:break;
    }
}
}
