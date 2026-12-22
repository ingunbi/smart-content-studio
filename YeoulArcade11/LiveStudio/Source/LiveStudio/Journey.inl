    // Pathfinding is invoked only on a new outing, a flight or an explicit
    // request for help. Walkable space is the same for paws and the player.
    static bool Cross11(FVector A,FVector B,float Gap=39){
        A.Z=B.Z=0;const FVector U=B-A;const double Inverse=1./FMath::Max(1.,U.SizeSquared());
        for(const auto& G:Woods10()){
            const FVector V=G.Root()-A;
            if((V-U*FMath::Clamp((V|U)*Inverse,0.,1.)).SizeSquared()<FMath::Square(G.R+Gap))return true;
        }
        return false;
    }
    static TArray<FVector> Route11(FVector Start,FVector End){
        Start.Z=End.Z=0;
        if(!Cross11(Start,End,36))return {Start,End};
        constexpr int W=81,H=50,Total=W*H;
        auto Spot=[](int I){return FVector(-5300.+(I%W)*100,-2450.+(I/W)*100,0);};
        TArray<int> Parent,Queue; Parent.Init(-2,Total);Queue.Reserve(Total);
        const int X=FMath::RoundToInt((Start.X+5300)*.01),Y=FMath::RoundToInt((Start.Y+2450)*.01);
        for(int J=-2;J<=2;J++)for(int I=-2;I<=2;I++){
            if(X+I<0||X+I>=W||Y+J<0||Y+J>=H)continue;
            const int Node=(Y+J)*W+X+I;
            if(!Cross11(Start,Spot(Node),35)){Parent[Node]=-1;Queue.Add(Node);}
        }
        int Last=-1;
        for(int N=0;N<Queue.Num();N++){
            const int I=Queue[N];const auto From=Spot(I);
            if((From-End).SizeSquared()<250000&&!Cross11(From,End,35)){Last=I;break;}
            for(int K:{1,-1,W,-W,W+1,W-1,-W+1,-W-1}){
                int J=I+K;if(J<0||J>=Total||Parent[J]!=-2||FMath::Abs(J%W-I%W)>1)continue;
                if(Cross11(From,Spot(J),52))continue;
                Queue.Add(J);Parent[J]=I;
            }
        }
        TArray<FVector> Path={End},Result={Start};
        for(int K=Last;K>=0;K=Parent[K])Path.Add(Spot(K));
        for(int K=Path.Num()-1;K>=0;){
            int Next=0;while(Next<K&&Cross11(Result.Last(),Path[Next],36))++Next;
            Result.Add(Path[Next]);K=Next-1;
        }
        return Result;
    }
    FVector Fur11{},Reeds11{},Help11{};
    bool FurRead11=false,ReedRead11=false,HasHelp11=false;
    int Channel11=0,Order11=1,Found11=0,Images11=0,Pick11=0;
    float WaterAngle11=0,LastMotion11=0,HelpAt11=0,WildClock11=0,Still11=0,Breath11=0,NextLeap11=0,Response11=0;
    int Act11=0,LastAct11=0,Sequence11=0;
    bool Commission11=false,Expert11=false;
    FVector StartAct11{},StartFlight11{};
    TArray<FVector> RunPath11;
    TArray<FPrint10> Prints11;
    FPrint10 Peak11;
    float FlightLength11=0,FlightTime11=0;
    static const TCHAR* Moment11(int Act){
        switch(Act){
            case 1:return TEXT("물 마시기");
            case 2:return TEXT("나비 사냥");
            case 3:return TEXT("낮잠");
            case 4:return TEXT("나무 뒤 엿보기");
            case 5:return TEXT("솔방울 도약");
            default:return TEXT("숲속 산책");
        }
    }
    static int Scene11(const FPrint10& V){
        if(V.Action==2)return V.Jump>.24f?2:0;
        if(V.Action==5)return V.Jump>.32f?5:0;
        return V.Phase>.23f&&V.Phase<.81f?V.Action:0;
    }
    static FVector Tree11(int Site){
        return Glade10(Site)+FVector(-109,129,0);
    }
    void AddTrack11(FVector To){
        const auto Parts=Route11(Track10.Last(),To);
        for(int K=1;K<Parts.Num();++K){
            const auto A=Track10.Last();
            int Count11=FMath::Max(1,FMath::CeilToInt(FVector::Dist2D(A,Parts[K])/730.));
            for(int J=1;J<=Count11;J++)Track10.Add(FMath::Lerp(A,Parts[K],double(J)/Count11));
        }
    }
    void BeginTrail11(FDesk& D){
        Order11=1+D.Seed/3%4;
        Channel11=D.Seed/17%3-1;
        const double Bend=Channel11*1490.;
        Track10={Hiker};
        Fur11=FVector(-3915,Bend,0);
        if(Channel11){
            Track10.Add(FVector(-4600,Channel11*665.,0));
            AddTrack11(FVector(-4430,Channel11*1140.,0));
            Heading10=Turn10=Channel11*34;
        }else Track10.Add(FVector(-4380,0,0));
        AddTrack11(Fur11);AddTrack11(FVector(-3170,Bend,0));
        const int Wing=Site10==1?(D.Seed%2?1:-1):Site10-1;
        Reeds11=FVector(-2400,Wing*(Channel11==Wing?1470.:430.),0);
        AddTrack11(Reeds11);
        if(Site10==1){AddTrack11(FVector(-560,Wing*493.,0));AddTrack11(FVector(594,0,0));}
        else if(Channel11==Wing)AddTrack11(FVector(-560,Wing*1530.,0));
        else AddTrack11(FVector(-912,Wing*498.,0));
        AddTrack11(Fox10);Frame10.Yaw=Heading10;
        UE_LOG(LogTemp,Display,TEXT("TRAIL11|journey|contract=%d|bridge=%d|site=%d|points=%d"),Order11,Channel11,Site10,Track10.Num());
    }
    // Follow the most recent prints; a lost hiker gets a reachable turn around
    // an obstacle. The visible cue never points through a wall at the animal.
    void FindHelp11(FDesk& D){
        int I=FMath::Clamp(Tracks10,1,Track10.Num()-1);
        while(I+1<Track10.Num()&&FVector::Dist2D(Hiker,Track10[I])<195)++I;
        if(FVector::Dist2D(Hiker,Track10[I])>1120||I==Track10.Num()-1){
            for(int J=Track10.Num()-1;J>I;--J)
                if(FVector::Dist2D(Hiker,Track10[J])<850&&!Cross11(Hiker,Track10[J],32)){I=J;break;}
        }
        FVector Target=Track10[I];
        const auto Path=Route11(Hiker,Target);
        Help11=Path[1];
        if(FVector::Dist2D(Help11,Hiker)>770)Help11=Hiker+(Help11-Hiker).GetSafeNormal2D()*715;
        HasHelp11=I<Track10.Num()-1||Path.Num()>2||FVector::Dist2D(Hiker,Target)>1350;
        HelpAt11=D.Time+.65f;
    }
    static bool Occluded11(FVector A,FVector B){
        if(Block10(A,B))return true;
        A.Z=B.Z=0;const FVector R=B-A;
        for(int I=0;I<3;++I){
            const auto T=Tree11(I)-A;
            if((T-R*FMath::Clamp((T|R)/FMath::Max(1.,R.SizeSquared()),0.,1.)).SizeSquared()<22.*22.)return true;
        }
        return false;
    }
    static FVector Stand11(FVector Where){
        Where=Clamp10(Where,38);
        for(int I=0;I<3;I++){
            const auto T=Tree11(I);
            if((T-Where).SizeSquared2D()<54.*54.)Where=T+(Where-T).GetSafeNormal2D()*54;
        }
        return Where;
    }
    void Clues11(FDesk& D){
        const bool FurNear=!FurRead11&&FVector::Dist2D(Hiker,Fur11)<235;
        const bool ReedNear=!ReedRead11&&FVector::Dist2D(Hiker,Reeds11)<247;
        if(FurNear||ReedNear){
            if(FurNear)FurRead11=true;else ReedRead11=true;
            ++Found11;D.Tone(FurNear?3:6);Call10(D,1,.6f);Listen10=0;
            const auto Delta=FMath::FindDeltaAngleDegrees(Heading10,float((Reeds11-Hiker).Rotation().Yaw));
            Say(FurNear?FString::Printf(TEXT("붉은 털 발견!   개울 건너 %s 수풀이 흔들려요."),FMath::Abs(Delta)<15?TEXT("정면"):Delta<0?TEXT("왼쪽"):TEXT("오른쪽")):
                FString::Printf(TEXT("수풀에 새 발자국!   %s 쪽으로 이어져요."),Area10(Site10)),Sun,3.2f);
        }
    }
    void DrawClues11(FDesk& D,const FPrint10& V){
        if(!FurRead11&&FVector::Dist2D(V.Eye,Fur11)<1300){
            const auto P=Fur11+FVector(0,45,0);
            D.Box(P+FVector(0,0,25),{8,9,60},0x683D27,0,0,23);
            D.Box(P+FVector(0,0,43),{8,7,39},0x7B5032,0,0,-40);
            for(int I=-2;I<=2;I++)D.Box(P+FVector(0,I*6,56+I*3),{6,7,32},I==2?0xFFF2C1:0xFF812B,I*8,13*FMath::Cos(V.T*4),I*19);
        }
        if(!ReedRead11&&FVector::Dist2D(V.Eye,Reeds11)<2520){
            for(int I=-4;I<=4;I++){
                const float Wave=FMath::Sin(V.T*9+I*.4);
                const auto P=Reeds11+FVector(I*11,55+I*4,0);
                D.Box(P+FVector(0,0,31),{18,11,79},I%2?0x64A73D:0xB1C942,I*28,Wave*15+I*10,18);
                D.Box(P+FVector(Wave*19,0,87+13*Wave),{13,9,3},I%2?0xFFD961:0xEB8822,I*15+V.T*58,Wave*42);
            }
        }
    }
    void Flee11(FDesk& D){
        int From=Site10,Choice=-1;double Value=-1.;
        for(int I=0;I<3;I++)if(I!=From){
            auto End=Glade10(I);double Metric=FVector::Dist2D(Hiker,End)+(Block10(Hiker,End)?5000.:0.);
            if(Metric>Value){Value=Metric;Choice=I;}
        }
        Site10=Choice;++Spooks10;Panic10=0;Local10=0;JumpTime10=99;Way10=false;Saw10=false;
        Tap10=0;Alert10=false;Act11=0;Still11=0;Peak11=FPrint10{};NextLeap11=0;
        Fox10.Z=0;EscapeTo10=Glade10(Site10);
        Track10={Fox10};
        // The animal crosses behind cover before settling at the new water hole.
        if(Site10!=1&&From!=1)AddTrack11(FVector(1360,(From-1)*468.,0));
        AddTrack11(EscapeTo10);RunPath11=Track10;FlightLength11=0;
        for(int I=1;I<RunPath11.Num();I++)FlightLength11+=FVector::Dist2D(RunPath11[I-1],RunPath11[I]);
        FlightTime11=FMath::Max(3.6f,FlightLength11/600.f);Return10=FlightTime11;
        Tracks10=1;HasHelp11=false;Listen10=0;CallPin10=0;FurRead11=ReedRead11=true;
        Call10(D,0,.72f,1.24f);Call10(D,1,.75f);Lens10(D,0);
        Say(TEXT("여우가 놀라 달아났어요!   지나간 자리에 새 발자국이 남아요."),Sun,3.2f);
        UE_LOG(LogTemp,Display,TEXT("TRAIL11|flight|from=%d|to=%d|length=%.0f|seconds=%.2f"),From,Site10,FlightLength11,FlightTime11);
    }
    void Run11(FDesk& D,FPrint10& V,float Dt10){
        Return10=FMath::Max(0.f,Return10-Dt10);
        float Left=(1-Return10/FlightTime11)*FlightLength11;
        for(int I=1;I<RunPath11.Num();I++){
            FVector A=RunPath11[I-1],B=RunPath11[I];float Dist=FVector::Dist2D(A,B);
            if(Left<=Dist||I==RunPath11.Num()-1){
                Fox10=FMath::Lerp(A,B,FMath::Clamp(Left/FMath::Max(.1f,Dist),0.f,1.f));
                V.Dir=(B-A).Rotation().Yaw;break;
            }
            Left-=Dist;
        }
        V.Run=1;V.Walk=1;Fox10.Z=FMath::Abs(FMath::Sin(V.T*14))*9;V.Feet=Fox10;V.Site=Site10;
        if(Return10<=0){Fox10=EscapeTo10;LeapTo10=Fox10;NextCall10=D.Time+.8f;}
    }
