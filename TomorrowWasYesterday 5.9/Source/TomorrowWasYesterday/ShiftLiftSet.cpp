#include "ShiftJoinery.h"

namespace ShiftTower
{
void Hall::BuildSet()
{
    StartInk(S);
    Backdrop();
    for(int i=0;i<3;++i)
    {
        MakeStation(i);Decorate(i);MakeWatchman(i);
        if(i<2)MakeCar(i);
    }
    SetCrew();BuildCargo();MakeCard();
}

void Hall::MakeStation(int I)
{
    Joinery B;
    const double A=Bounds[I].X,E=Bounds[I].Y,X=(A+E)*.5,W=E-A,H=Top[I];
    const uint32 Rim=I==1?0x665275:I==2?Binding:Ocean;
    const uint32 Paper=I==0?0xf5d9ac:I==1?0xe8d4bf:0xdac7b7;
    B.Local(V(X,0,H));
    // Giant continuous stationery, fed up through two drum pairs.
    B.Round(Zed(-117),{W-12,1728,173},61,Rim,13);
    B.Round(Zed(-43),{W-9,1724,67},32,China,5.8);
    B.Round(Zed(-6.5),{W,1732,13},15,Paper,3.7);
    for(double z:{-19.,-31.,-59.,-72.})
        B.Round(Zed(z),{W-6,1728,2.},17,z<-57.?Umber:0xae8477);
    for(int ix=0;ix<4;ix++)
    {
        double Position=(ix-1.5)*(W/4.);
        for(double side:{-1.,1.})
        {
            B.Round(V(Position,side*837,.72),{W*.239,57,1.3},12,I?Pin:0xecc193);
            B.Block(V(Position,side*773,.46),{W*.24,2.4,1.1},0xc48079);
            for(int j=-4;j<=4;++j)
            {
                V P(Position+W*j*.026,side*836,1.49);
                B.Tube(P,P+Zed(.43),11.6,11.7,Umber,0,10);
                B.Tube(P+Zed(.44),P+Zed(1.3),9.,8.1,Sleeve,0,10);
            }
            const double x=Position+W*.119;
            if(ix!=3)B.Block(V(x,side*589,.51),{2,374,1.13},0xb78974);
        }
        if(ix!=3)for(int r=-6;r<=6;++r)
            B.Block(V(Position+W*.119,58*r,.49),{1.33,32,.84},I?0xa99191:0xd6aa84);
    }
    B.Local(V::ZeroVector);
    for(double sign:{-1.,1.})
    {
        double Y=852.*sign;
        // Keep the centre sight line clear. The only gaps are the two docks.
        B.Handrail({A+10,Y,H},{E-10,Y,H},82,Rim,12);
        B.Block({X,Y,H-137.},{W,47,61},Binding);
        for(int j=0;j<=6;j++)
        {
            double M=A+87+(W-174)*j/6;
            V Axle(M,Y,H-137.);
            B.Tube(Axle,Axle+Side(sign*37.),21,21,Tin,4,16);
            B.Tube(Axle+Side(sign*37),Axle+Side(sign*39),12,12,Sleeve,4,12);
        }
    }
    auto Guard=[&](double x,int Car)
    {
        if(Car<0)
        {
            B.Handrail({x,-852,H},{x,852,H},89,Rim,7);
            return;
        }
        const double y=StopY[Car];
        B.Handrail({x,-852,H},{x,y-325,H},93,Rim,2);
        B.Handrail({x,y+325,H},{x,852,H},93,Rim,2);
        for(double sign:{-1.,1.})
        {
            V P(x,y+sign*325,H);
            B.Round(P+Zed(61),{42,44,122},9,Binding,3);
            B.Round(P+Zed(126),{41,42,23},9,Neon,2.8,5);
        }
    };
    Guard(A+9,I?I-1:-1);Guard(E-9,I<2?I:-1);
    // Fold lines, a faded cancellation mark and a displaced binder clip.
    V Scribe(A+319.,I==0?-488.:I==1?602.:-604.,H+1.2);
    B.Local(Scribe,Rot(0,-11,0));B.Ambient=.905f;
    B.Dial(V::ZeroVector,164.,34,I==2?0xb59598:0xe0b59d,36);
    B.Local(V::ZeroVector);B.Ambient=1;
    B.Finish(S);
    int N=0;
    for(const auto& Case:Bays(I))
    {
        B.Bay(Case,I*17+N+1);
        if(Case.Type==EType::Trolley)B.Finish(S,K(TEXT("MovingBox"),I,N),nullptr,Case.Foot);
        else B.Finish(S,NAME_None,nullptr,Case.Foot);
        ++N;
    }
}

void Hall::Decorate(int I)
{
    Joinery B;
    const V L=WatchPosition[I];
    const V Mast(L.X+119,L.Y,Top[I]-482.);
    // The building is suspended from old brass binder spines, not columns.
    for(double Side0:{-1.,1.})
    {
        V Axis=Mast+Side(Side0*191.);
        B.Chain(Axis,6660.,64.,Binding);
        B.Line(Axis+U(16),Axis+U(16)+Zed(7010.),9,Tin,4);
        for(int j=0;j<3;++j)
        {
            B.Round(Axis+V(0,0,387.*j),{65,112,142},12,Storm,7);
            B.Line(Axis+V(0,0,387.*j),Axis+V(-51,0,387.*j),25,Pin,4);
        }
        B.Cable(Axis+Zed(2041),Axis+V(-113,43,1047),L+V(220,Side0*72,736),L+V(66,Side0*132,131),8.,I==2?Cord:Tin);
    }
    B.Round(L+U(74),{148,555,291},49,Binding,14);
    B.Round(L+U(74),{158,591,174},43,Storm,7);
    B.Round(L+U(39),{73,607,147},18,Umber,3);
    for(double s:{-1.,1.})
    {
        V Hub=L+Side(s*266.)+U(24);
        B.Line(Hub,Hub+Side(s*54.),67,Pin,4);
        B.Line(Hub,Hub+Side(s*58.),49,Binding,4);
        B.Line(Hub,Hub+Side(s*61.),31,Carnation,4);
    }
    // Oversized drums feed the paper floor up out of a distant building.
    for(double sign:{-1.,1.})
    {
        const V A(Bounds[I].X+693,sign*913.,Top[I]-286);
        B.Tube(A,A-Side(494*sign),143,143,Tin,4,36);
        B.Tube(A,A+Side(43*sign),110,110,Sleeve,4,24);
        B.Tube(A,A+Side(57*sign),54,54,Carnation,4,18);
        B.Block(A+V(122.,-196*sign,-3612),{21,379,7031},China);
        B.Block(A+V(138.,-49*sign,-3612),{11,12,7031},Cord);
        B.Block(A+V(106.,-49*sign,-3612),{11,12,7031},Cord);
    }
    B.Finish(S);
}

void Hall::MakeCar(int I)
{
    Joinery B;
    const V P=Cage(I,0);
    const double H=Top[I+1]-Top[I];
    const double Sign=I==0?1.:-1.;
    auto* Platform=S.Root(K(TEXT("Lift"),I),P);
    // A punched ID card becomes a real floor. Both ends are open to the camera.
    B.Round({0,0,-31},{657,656,56},47,Binding,9.8);
    B.Round({0,0,-8},{659,659,15},41,PalePool,5.8);
    B.Round({0,0,-1.5},{637,635,3.},31,PageWhite,.81);
    B.Round({254,0,.79},{112,596,1.42},13,Ocean,.4);
    B.Round({277,0,1.61},{27,84,1.96},9,Binding);
    B.Dial({57,0,1.39},124.,44,China,40);
    for(int j=-21;j<=21;++j)
        B.Block(V(-237,j*12.8,1.4),V(89,(j+22)%3==0?6.2:2.7,2),Ink);
    for(double s:{-1.,1.})
    {
        B.Handrail({-294,319*s,0},{294,319*s,0},98,Sleeve,3);
        B.Round(V(13,323*s,67),{104,51,134},19,Storm,5);
        B.Round(V(13,323*s,109),{109,54,31},7,Sun,3,5);
        B.Chain(V(13,323*s,126),H+3837.,47.,Storm);
        B.Line(V(92,322*s,-87),V(92,322*s,H+2625),6,Carnation,4);
        B.Tube(V(-225,s*211,-33),V(-225,s*211,-71),26,12,Shade,4,16);
    }
    B.Finish(S,NAME_None,Platform);
    // The staff desk counterweight passes eye-to-eye as her badge rises.
    V Other=P+V(169,Sign*1037,H);
    auto* C=S.Root(K(TEXT("Wages"),I),Other);
    B.Round({0,0,-41},{637,780,82},31,Storm,12.);
    B.Round({0,0,-14},{658,803,35},34,China,6);
    B.Station(V(71,0,2),{266,676,178},1);
    B.Stock({-138,242,8},{201,225,99},6,1+I);
    B.Stock({-164,-231,8},{154,262,167},7,3+I);
    for(double s:{-1.,1.})
    {
        B.Chain(V(13,s*369,0),H+4340.,58.,Binding);
        B.Round({0,369.*s,17.},{111,66,80},11,Pin);
        B.Handrail({-297,378*s,0},{297,378*s,0},76,Tin,4);
    }
    B.Finish(S,NAME_None,C);
    S.ActorBody(K(TEXT("Other"),I),I==0?TEXT("Man"):TEXT("Yu"),V(-132,11,6),Rot(0,0,0),C);
    B.Round(V(0,0,0),{32,647,37},8,Cord,4);
    for(int j=-4;j<=4;j++)B.Round(V(-17.,j*66.,0),{5.,25.,29.},2,China);
    B.Finish(S,K(TEXT("Brake"),I),nullptr,V(Bounds[I].Y-10,P.Y,P.Z+81));
    B.Round(V(0,0,0),{62,572,5},3,Neon,1.38,5);
    B.Finish(S,K(TEXT("StepOn"),I),Platform,V(-322,0,2));
    // A pair of opposing cables, one takeup reel.
    for(double s:{-1.,1.})
    {
        V Main=P+V(13.,323.*s,H+1887.),Aux=Other+V(13.,369.*s,1887.);
        B.Line(Main,Aux,18.,Storm,4);
        B.Line(Main-Zed(38),Aux-Zed(38),7.,Pin,4);
        for(V Anchor:{Main,Aux})
        {
            B.Line(Anchor-U(93),Anchor+U(93),82,Binding,4);
            B.Line(Anchor-U(99),Anchor+U(99),48,Tin,4);
        }
    }
    B.Finish(S);
}


void Hall::MakeWatchman(int I)
{
    Joinery B;
    V P=WatchPosition[I];
    // A date stamp with a three-stage warning lamp on the upper casing.
    B.Tube(V(47,0,0),V(-23,0,0),195,193,Sleeve,4,56);
    B.Tube(V(-23,0,0),V(-32,0,0),186,180,0xb07967,4,56);
    B.Tube(V(-32,0,0),V(-47,0,0),172,162,Shade,4,56);
    for(int j=0;j<36;j++)
    {
        double Phase=UE_TWO_PI*j/36;
        V A(-34,181*FMath::Cos(Phase),181*FMath::Sin(Phase));
        B.Line(A,A-U(4),j%3==0?3.6:1.97,Binding,4);
    }
    for(int j=-1;j<=1;j++)
    {
        double Zoff=(j==0)?223.:201.;
        B.Line(V(54,81*j,Zoff),V(-41,81*j,Zoff),33,Binding,4);
        B.Line(V(-41,81*j,Zoff),V(-49,81*j,Zoff),24,Umber,4);
    }
    B.Finish(S,NAME_None,nullptr,P);
    for(int j=0;j<3;j++)
    {
        B.Ellipse(V(0),{19.,39,39},Neon,5,16,9);
        B.Finish(S,K(TEXT("WarnLED"),I,j),nullptr,P+V(-53,81*(j-1),j==1?223.:201.));
    }
    auto* Root=S.Root(K(TEXT("Optic"),I),P);
    B.Ellipse(V(-45,0,0),{156.,309.,281.},0xf9b594,3,36,18);
    B.Ellipse(V(-57,0,0),{138,288,251},0xffedc0,5,32,15);
    for(double sign:{-1.,1.})
    {
        for(int j=0;j<5;++j)
        {
            const double A=(.19+j*.17)*UE_PI;
            const V Spot(-68.,sign*FMath::Cos(A)*146.,FMath::Sin(A)*119.);
            B.Tube(Spot,Spot+V(-47,sign*FMath::Cos(A)*65.,FMath::Sin(A)*51.),10.,3.4,Umber,4,8);
        }
    }
    B.Finish(S,NAME_None,Root);
    B.Ellipse(V(0),{24,157,157},0xda5030,5,32,15);
    B.Ellipse(V(-8,0,0),{21,135,135},0x82273c,3,28,13);
    B.Ellipse(V(-19,0,0),{19,94,94},0x211731,2,31,12);
    B.Ellipse(V(-26,-26,27),{12,37,37},PageWhite,5,15,10);
    B.Ellipse(V(-28,15,-21),{12,13,13},PalePool,5,12,8);
    B.Finish(S,K(TEXT("Observer"),I),Root,V(-119,0,0));
    B.Round(V::ZeroVector,{27,282,15},7,0x9f5d5d,2.3);
    B.Finish(S,K(TEXT("Lid"),I),nullptr,P+V(-56,0,0));
}

void Hall::Operate()
{
    for(int i=0;i<3;i++)
    {
        const bool Here=i==Deck();
        const float Open=Here?i==2&&T.Latch>0?Blend(T.Latch,1.12f,2.32f):Iris():.009f;
        S.Pose(K(TEXT("Optic"),i),V(0),Rot::ZeroRotator,V(.29+.71*Open,1,Open));
        S.Hide(K(TEXT("Optic"),i),Open<.045f);
        S.Hide(K(TEXT("Lid"),i),Open>=.06f);
        const auto Sight=(T.Place+Zed(119.)-WatchPosition[i]).GetSafeNormal();
        S.Pose(K(TEXT("Observer"),i),V(2.6,58.*Sight.Y,46.*Sight.Z),Rot(0,-11.*Sight.Y,0));
        for(int j=0;j<3;j++)
            S.Hide(K(TEXT("WarnLED"),i,j),!Here||BellCount()<=j);
        int N=0;
        for(const auto& Box:Bays(i))
        {
            if(Box.Type==EType::Trolley)S.Pose(K(TEXT("MovingBox"),i,N),Box.At(F.Seconds)-Box.Foot);
            ++N;
        }
        if(i==2)continue;
        const double Fraction=T.Travel[i]>0?1.:Here?Rise(T.Rail):0.;
        const double Z=(Top[i+1]-Top[i])*Fraction;
        S.Pose(K(TEXT("Lift"),i),Zed(Z));
        S.Pose(K(TEXT("Wages"),i),Zed(-Z));
        const double Clear=T.Job[i]<2?0.:Here&&T.Latch>0?Blend(T.Latch,1.14f,2.37f):1.;
        S.Pose(K(TEXT("Brake"),i),Zed(-119.*Clear));
        S.Hide(K(TEXT("StepOn"),i),Clear<.17||!Here||T.Fly);
        S.Perform(K(TEXT("Other"),i),"Port",F.Seconds*.36f);
    }
}
void Hall::SetCrew()
{
    S.ActorBody("Pathfinder",TEXT("Yao"),V::ZeroVector,Rot::ZeroRotator);
    S.ActorBody("Workmate0",TEXT("Man"),TaskSpot[0]+V(1.,112.,0.),Rot(0,-90,0));
    S.ActorBody("Workmate1",TEXT("Yu"),TaskSpot[1]+V(1.,-92.,0.),Rot(0,90,0));
}
void Hall::BuildCargo()
{
    Joinery B;
    for(int i=0;i<3;i++)
    {
        // Receipts pile up along the same normal as the courier's forearms.
        B.Stock(V::ZeroVector,V(29.,39.,11.+3.*i),5,i*2);
        B.Round(V(0,0,12.8+i*3.),{29,41,3.2},2.6,i==0?Sun:i==1?Carnation:Ocean,.52);
        B.Block(V(0,0,14.48+i*3.),{22,24,.18},PageWhite,29);
        B.Clip(V(-1,-21,14.76+i*3.),.19,Storm);
        B.Finish(S,K(TEXT("Obligation"),i));
    }
    // Telephone at the second desk. The cord uncoils away from the handset.
    B.Line({0,-31,0},{0,31,0},9.,Binding,4);
    for(double s:{-1.,1.})
    {
        B.Tube({0,31.*s,0},{-13.,31.*s,0},11,18,Cord,4,18);
        B.Line({-13.,31.*s,0},{-16.,31.*s,0},14,Shade);
    }
    B.Finish(S,"LongDistance",nullptr,TaskSpot[1]+V(88,-144,116));
    V Begin=TaskSpot[1]+V(91,-174,116);
    B.Cable(Begin,Begin+V(0,61,-109),Begin+V(111,116,-129),Begin+V(124,-261,-156),3.4,Umber,26);
    B.Finish(S);
}
void Hall::MakeCard()
{
    Joinery B;
    B.Namecard(V::ZeroVector,143.,2);
    B.Finish(S,"Promotion",nullptr,TaskSpot[2]+V(93,0,146));
    // Folded orange swallow. Its contour, not an extra UI overlay, draws
    // the same arc the player saw above the real office desk.
    B.Triangle({-22,0,-6},{31,0,2},{-6.,0,18},0xfe7443,1,5);
    B.Triangle({-22,0,-6},{12,0,8},{-5.,0,-13},0xd44832,1,3);
    B.Finish(S,"RiseBird");
    for(int i=0;i<2;i++)
    {
        double s=i==0?-1.:1.;
        B.Triangle(V(-15,0,1),V(23,0,3),V(-26,s*40,7),Neon,1,5);
        B.Triangle(V(-15,0,1),V(-26,s*40,7),V(-41,7.*s,-4),Ember,1,3);
        B.Finish(S,K(TEXT("Accent"),i),S.Parts.FindRef("RiseBird"));
    }
}
void Hall::Direct()
{
    const int I=Deck();
    const float Beat=F.Seconds;
    const V Target=Destination()+Zed((Collected()?96.:I<2?211.:279.)+8*Wave(Beat*2.6));
    S.Pose("RiseBird",Target,Rot(6*Wave(Beat*2.6),99.+12.*Wave(Beat*1.74),0),Same(1.27));
    for(int j=0;j<2;j++)
        S.Pose(K(TEXT("Accent"),j),V(0),Rot(0,0,(j==0?-1.:1.)*(17.+28.*Wave(Beat*4.3))));
    S.Hide("RiseBird",FreeToAct()||T.Latch>0||T.Fly||Flat(T.Place,Target)<99.);
    const float Swipe=(I==2)?Blend(T.Latch,0,1.f):0;
    S.Pose("Promotion",V(-23.*Swipe,0,34.*Swipe),Rot(Swipe*20,0,0));
    S.Hide("Promotion",I==2&&T.Latch>1.73f);
    const float Ring=I==1&&!Collected()?InOut(FMath::Fmod(F.Seconds,3.7f),.03f,.16f,.67f,.92f):0;
    S.Pose("LongDistance",V(0,0,4*Ring),Rot(0,0,11.*Ring*Wave(F.Seconds*34.)));
}
void Hall::DrawStaff()
{
    int I=Deck();
    float Beat=F.Seconds;
    const bool Walk=T.Zoom>.29;
    const double Facing=T.Yaw;
    const FName M="Pathfinder";
    Rot Orient(0,Facing,0);
    S.Pose(M,T.Place,Orient);
    const bool Hold=T.Carry>0||T.Latch>0;
    if(Walk)S.Perform(M,Hold?"Port":"Walk",T.Gait);
    else if(T.Latch>0&&T.Carry==0)S.Perform(M,"Offer",T.Latch,1.f,false);
    else S.Perform(M,Hold?"Port":"Breathe",Hold?T.Gait:Beat);
    for(int j=0;j<2;++j)
    {
        const FName Name=j?"Workmate1":"Workmate0";
        if(!T.Job[j])S.Perform(Name,"Port",0);
        else if(j==I&&T.Latch>0&&T.Latch<1.42f)S.Perform(Name,"Offer",1.42f-T.Latch,1.f,false);
        else S.Perform(Name,"Breathe",Beat+.5f*j);
    }
    double Stack=0.;
    for(int j=0;j<3;++j)
    {
        bool Has=T.Job[j]!=0;
        S.Hide(K(TEXT("Obligation"),j),j==2&&!Has);
        V Source=TaskSpot[j]+V(0,j==0?79:j==1?-55:0,106);
        float Latch=(I==j&&T.Latch>0)?Blend(T.Latch,.28f,.928f):1.f;
        float Reach=Has?Latch:0;
        V Taken=T.Place+Orient.RotateVector(V(37,0,104.+Stack+1.8*Wave(T.Gait*11.79)));
        V At=FMath::Lerp(Source,Taken,double(Reach))+Zed(27.*FMath::Sin(UE_PI*Reach));
        S.Pose(K(TEXT("Obligation"),j),At,Rot(0,FMath::Lerp(j==0?-90.:90.,Facing,double(Reach)),0));
        Stack+=14.74+3.*j;
    }
}
}
