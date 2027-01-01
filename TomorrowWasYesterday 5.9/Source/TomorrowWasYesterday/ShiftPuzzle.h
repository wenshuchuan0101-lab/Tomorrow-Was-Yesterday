#pragma once
#include "CoreMinimal.h"
#include "ShiftState.h"

namespace ShiftPuzzle
{
    // North, east, south, west on the correspondence desk. The source and
    // every required destination belong to the same numbered original.
    struct FLayout
    {
        int32 W=0,H=0,In=0,Out=0;
        TArray<int32> Mask;
        TArray<int32> Sinks;
        TArray<int32> Routes;
        TArray<int32> Rivets;
        int32 Neighbour(int32 I,int32 D)const
        {
            if(D==0)return I>=W?I-W:-1;
            if(D==1)return I%W<W-1?I+1:-1;
            if(D==2)return I/W<H-1?I+W:-1;
            return I%W>0?I-1:-1;
        }
        void Path(std::initializer_list<int32> Seq)
        {
            int32 Prev=-1;
            for(int32 V:Seq)
            {
                check(Mask.IsValidIndex(V));
                if(Prev>=0)for(int D=0;D<4;++D)if(Neighbour(Prev,D)==V){Mask[Prev]|=1<<D;Mask[V]|=1<<((D+2)%4);break;}
                Prev=V;
            }
        }
        FLayout(int32 Ch)
        {
            W=Ch<=0?3:Ch<3?4:5;
            H=Ch==0?2:Ch==1?3:4;
            Mask.SetNumZeroed(W*H);
            if(Ch==0){In=3;Out=2;Path({3,4,1,2});Rivets={3};}
            if(Ch==1){In=4;Out=7;Path({4,0,1,5,9,10,6,7});Rivets={0,6};}
            if(Ch==2){In=8;Out=3;Path({8,12,13,9,5,1,2,3});Path({5,6,10,14,15});Sinks={15};Rivets={8,13,3};}
            if(Ch==3){In=10;Out=14;Path({10,5,6,11,16,17,18,13,8,9,14});Path({6,1,2,3,4});Sinks={4};Rivets={5,17,9};}
            if(Ch>=4){In=5;Out=9;Path({5,0,1,6,11,12,7,2,3,8,9});Path({11,10,15,16,17,18,19,14});Path({7,8});Sinks={14};Rivets={0,16,12,3,19};}
            Mask[In]|=8;Mask[Out]|=2;for(int S:Sinks)Mask[S]|=2;
            for(int i=0;i<Mask.Num();++i)if(Mask[i])Routes.Add(i);
        }
        int32 Piece(int32 Index,const TArray<int32>& Values)const
        {
            int Rotation=Values.IsValidIndex(Index)?Values[Index]%4:0;
            int A=Mask[Index];return ((A<<Rotation)|(A>>(4-Rotation)))&15;
        }
        TSet<int32> Trace(const TArray<int32>& Values)const
        {
            TSet<int32> Visited;
            if(!(Piece(In,Values)&8))return Visited;
            TArray<int32> Stack={In};
            while(Stack.Num())
            {
                int I=Stack.Pop(EAllowShrinking::No);
                if(Visited.Contains(I))continue;
                Visited.Add(I);
                for(int D=0;D<4;D++)
                {
                    if(!(Piece(I,Values)&(1<<D)))continue;
                    auto Next=Neighbour(I,D);
                    if(Next>=0 && (Piece(Next,Values)&(1<<((D+2)%4))))Stack.Add(Next);
                }
            }
            return Visited;
        }
        bool Solved(const TArray<int32>& Values)const
        {
            auto Lit=Trace(Values);
            for(int To:Sinks)if(!Lit.Contains(To)||!(Piece(To,Values)&2))return false;
            if(!Lit.Contains(Out)||!(Piece(Out,Values)&2))return false;
            for(int i:Routes)
            {
                if(!Lit.Contains(i))return false;
                int PieceMask=Piece(i,Values);
                for(int D=0;D<4;++D)
                {
                    if(!(PieceMask&(1<<D)))continue;
                    int N=Neighbour(i,D);
                    if(N<0)
                    {
                        if(!((i==In&&D==3)||((i==Out||Sinks.Contains(i))&&D==1)))return false;
                    }
                    else if(!(Piece(N,Values)&(1<<((D+2)%4))))return false;
                }
            }
            return true;
        }
        FVector At(int Index)const
        {
            float Step=H<3?137.f:H==3?112.f:85.f;
            return FVector(((H-1)*.5f-Index/W)*Step,((Index%W)-(W-1)*.5f)*Step,0);
        }
    };
    inline int32 Total(EShift Game)
    {
        return Game==EShift::EchoPaper?5:Game==EShift::EchoSalary?4:Game==EShift::EchoBorrow?5:5;
    }
    inline int Conduit(int P,int Index)
    {
        static constexpr int Beats[][6]={{0,2,1,0,1,2},{1,0,2,2,0,1},{2,1,0,1,2,0},{1,2,0,2,1,0}};
        return Beats[FMath::Clamp(P,0,3)][FMath::Clamp(Index,0,5)];
    }
    // Applicant: dye 0..2, number of stones, night owl, care shift.
    struct FCandidate {int32 Dye,Stack;bool Night,Family;};
    inline FCandidate Applicant(int Part,int I)
    {
        static constexpr FCandidate List[]={
            {0,1,false,true},{1,2,true,false},{2,3,true,true},{1,1,false,false},
            {2,2,false,false},{0,3,true,false},{2,1,true,false},{0,2,true,true},
            {1,3,false,true},{0,1,true,false},{2,3,false,false},{1,2,false,true}};
        return List[(I*5+Part*7)%12];
    }
    inline int32 People(int Part){return Part==0?4:Part==1?6:8;}
    inline bool Accept(int Part,int I)
    {
        auto A=Applicant(Part,I);
        if(Part==0)return A.Dye==1;
        if(Part==1)return A.Stack>=2;
        if(Part==2)return A.Stack>=2&&A.Dye!=0;
        if(Part==3)return A.Night&&!A.Family;
        return A.Family;
    }
    inline FVector Seat(int I,int N)
    {
        int Per=N/2;
        return FVector(I<Per?94:-82,float((I%Per)-(Per-1)*.5f)*129.f,34);
    }
    // Each desk can pass work along an actual employer's routing chart.
    // A move takes a top file; a personal break is represented by a green tile.
    struct FHours
    {
        int32 Cap;
        TArray<int32> Init,Goal;
        TArray<FIntPoint> Pairs;
        explicit FHours(int P)
        {
            if(P==0){Cap=4;Init={4,1,2};Goal={2,2,3};Pairs={{0,1},{0,2},{1,2}};}
            if(P==1){Cap=4;Init={4,0,4,0};Goal={2,2,2,2};Pairs={{0,1},{1,2},{2,3}};}
            if(P==2){Cap=5;Init={4,3,1,2};Goal={2,1,3,4};Pairs={{0,1},{1,2},{2,3}};}
            if(P==3){Cap=5;Init={1,3,4,1,2};Goal={2,1,1,2,5};Pairs={{0,1},{1,2},{1,3},{3,4}};}
            if(P>=4){Cap=8;Init={3,2,4,1,1};Goal={1,1,1,1,7};Pairs={{0,1},{0,2},{1,3},{2,3},{3,4}};}
        }
        bool Joined(int A,int B)const{return Pairs.Contains(FIntPoint(A,B))||Pairs.Contains(FIntPoint(B,A));}
        FVector At(int I)const
        {
            if(Init.Num()==3)return FVector(I==0?93:-88,I==0?0:I==1?-143:143,0);
            if(Init.Num()==4)return FVector(I<2?75:-85,I==1||I==2?147:-147,0);
            static const FVector Points[]={{94,-210,0},{104,-50,0},{-92,-159,0},{-87,61,0},{97,195,0}};
            return Points[FMath::Clamp(I,0,4)];
        }
    };
    // A payslip comes in a bundle. Negative entries are overtime; the
    // player can move a mouth between lanes or deliberately let a bundle pass.
    inline int32 Wage(int Part,int Beat,int Lane)
    {
        const int N=(Part*23+Beat*11+Beat/3)%9;
        const int Main=(N+Beat/4)%3;
        if(Part>=2&&(Beat==2||Beat==8||Beat==13))return Lane==Main?0:-1;
        if(Part==3&&Beat%5==1)return Lane==(Main+1)%3?2:Lane==Main?-2:0;
        if(Lane==Main)return Part>=1&&Beat%3==1?2:1;
        if(Part==0)return 0;
        if(Lane==(Main+1)%3)return -1;
        return Part>=2&&Beat%4==2?-2:0;
    }
    inline int32 WageBeats(int P){return 5+P*3;}
    inline float BeatTime(int P,bool Assist){return (3.8f-P*.48f)*(Assist?1.65f:1.f);}
    inline int32 WageGoal(int P){return P==0?3:P==1?6:P==2?7:10;}
}
