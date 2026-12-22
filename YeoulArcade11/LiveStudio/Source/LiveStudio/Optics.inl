// Two tabletop games. Each expedition can be replayed from its original seed.
struct FOptics
{
    static constexpr uint32 Snow=0xF0F7F4, Teal=0x6CF1CA, Gold=0xFFCB66, Fade=0xA5C1C8, Red=0xFF987B;
    static constexpr int Cols=7, Rows=5, Cells=Cols*Rows;
    static float X(int K){return 130.f+132.f*(K%Cols);}
    static float Y(int K){return 195.f+132.f*(K/Cols);}
    static int Hover(FDesk& D){
        int I=FMath::FloorToInt((D.X-64)/132),J=FMath::FloorToInt((D.Y-129)/132);
        return I>=0&&I<Cols&&J>=0&&J<Rows?J*Cols+I:-1;
    }
    static int Distance(int A,int B){
        return FMath::Abs(A%Cols-B%Cols)+FMath::Abs(A/Cols-B/Cols);
    }
    static FString Label(int K){return FString::Printf(TEXT("%c%d"),'A'+K%Cols,1+K/Cols);}
    static void Ring(FDesk& D,float A,float B,float Radius,uint32 C,float W=2,float Alpha=1,int N=40){
        float U=A+Radius,V=B;
        for(int I=1;I<=N;++I){
            float T=2.f*PI*I/N,P=A+Radius*FMath::Cos(T),Q=B+Radius*FMath::Sin(T);
            D.Line(U,V,P,Q,C,W,Alpha);
            U=P;V=Q;
        }
    }
    static void Gem(FDesk& D,float A,float B,float R,uint32 C,float Alpha=1){
        D.Poly({{A-R,B},{A,B-R},{A+R,B},{A,B+R}},C,Alpha);
        D.Poly({{A-R,B},{A,B-R},{A,B}},0xffffff,.44f*Alpha);
        D.Poly({{A+R,B},{A,B+R},{A,B}},0x07172C,.38f*Alpha);
    }
    static void Bracket(FDesk& D,float A,float B,float R,uint32 C){
        for(int I:{-1,1})for(int J:{-1,1}){
            D.Line(A+R*I,B+R*J,A+(R-19)*I,B+R*J,C,4);
            D.Line(A+R*I,B+R*J,A+R*I,B+(R-19)*J,C,4);
        }
    }
    static void Grid(FDesk& D,uint32 C){
        for(int I=0;I<Cols;++I)D.Txt(X(I),92,FString::Printf(TEXT("%c"),'A'+I),23,C,.5f);
        for(int I=0;I<Rows;++I)D.Txt(32,Y(I*Cols)-12,FString::FromInt(I+1),23,C,.5f);
        for(int I=0;I<=Cols;++I)for(int J=0;J<=Rows;++J){
            float A=64+I*132,B=129+132*J;
            if(I<Cols)D.Line(A,B,A+132,B,C,1,.26f);
            if(J<Rows)D.Line(A,B,A,B+132,C,1,.26f);
            D.Disc(A,B,2.5f,C,.73f);
        }
    }
    int Round=0,Points=0,Reserve=0;
    float Flash=-5;
    bool Done=false,Next=false;
    FString Note;
    void Scoreboard(FDesk& D,const TCHAR* Mission,const TCHAR* Meter){
        D.Txt(1084,117,FString::Printf(TEXT("%s    %02d / 03"),Mission,Round),27,Teal);
        D.Txt(1560,115,FString::Printf(TEXT("%d 점"),Points),30,Snow,1);
        D.Line(1084,170,1560,170,Fade,1,.45f);
        D.Txt(1084,195,Meter,26,Fade);
        D.Txt(1559,187,FString::FromInt(Reserve),45,Reserve>4?Gold:Red,1);
        int Total=FMath::Max(Reserve,MissionFuel?D.StartFuel:D.TurnBudget);
        float Bar=476.f/Total;
        for(int I=0;I<Total;I++)D.Rect(1084+Bar*I,250,Bar-3,11,I<Reserve?(Reserve>4?Gold:Red):0x31495B);
    }
    bool MissionFuel=true;
    // One continuous journey. Start fuel and skip charges come from the first Blueprint node.
    enum ETide { Sea, Home, Chest, Island, Eddy, Supply, Jewel, Deep };
    int Tile[Cells]={},Boat=-1,From=-1,Port=-1,Skips=0,Gems=0,Misses=0;
    // The deep hold is optional. The main objective always remains feasible without it.
    int Treasure=-1,NetUses=0,Flow[Cells]={};
    bool Salvaged=false,Shield=false,Lens=false,LensOn=false;
    int Calm=15,FirstCatches=0,GoldValue=0;
    bool TradeReady=false;
    int Gift[Cells]={},Streak=0;
    static uint32 GiftTint(int Id){
        const uint32 Ink[]={0x7ADFEE,0x91F1B6,0xDEC0FF,0xFF8BA5};
        return Ink[Id];
    }
    static const TCHAR* GiftName(int Id){
        static const TCHAR* const Titles[]={TEXT("급류 +1"),TEXT("방어 1회"),TEXT("렌즈 1회"),TEXT("+800점")};
        return Titles[Id];
    }
    float SailAt=-10,Span=.22f,HookAt=-5,Arrival=-5,Heading=-PI*.5f;
    float RewardAt=-10;
    int RewardCell=-1;
    FString Reward;
    void Celebrate(FDesk& D,const FString& Value){
        RewardCell=Boat;RewardAt=D.Time;Reward=Value;
    }
    bool Hook=false,Moving=false,Boost=false,Leaping=false;
    int SailCost(int K)const{return Tile[K]==Eddy?3:1;}
    // Time advances with the boat only. Currents remain free in the storm,
    // and jumping buys an extra turn of calm compared to two short moves.
    int Toll(int K)const{return Flow[Boat]==K+1?0:(Shield&&Tile[K]==Eddy?1:SailCost(K))+int(!Calm);}
    float Needle(float Now)const{return .5f-.5f*FMath::Cos((Now-HookAt)*(Misses?1.95f:2.5f+.36f*Round));}
    float Aim(float Now)const{
        // A deeper current carries the golden hold. A miss stabilizes the line.
        if(Misses)return .5f;
        if(Tile[Boat]==Deep)return .5f+.14f*FMath::Sin((Now-HookAt)*1.65f+Boat*.74f);
        return .5f+.055f*((Boat+Round)%5-2);
    }
    bool Reach(int K,bool Leap)const{
        return K>=0&&K<Cells&&Tile[K]!=Island&&Distance(Boat,K)==(Leap?2:1)&&
            (Boat%Cols==K%Cols||Boat/Cols==K/Cols);
    }
    bool FairVoyage(const int* Stops){
        // Keep the same puzzle for a given seed even when the student adds
        // fuel. It must be solvable with the minimum budget of 18 units.
        // Compute the cheapest round trip even without skips or refuelling.
        int Fare[Cells][Cells];
        for(int I=0;I<Cells;I++)for(int J=0;J<Cells;J++)
            Fare[I][J]=I==J?0:Tile[J]!=Island&&Distance(I,J)==1?SailCost(J):99;
        for(int K=0;K<Cells;K++)for(int I=0;I<Cells;I++){
            if(Fare[I][K]>=99)continue;
            for(int J=0;J<Cells;J++)Fare[I][J]=FMath::Min(Fare[I][J],Fare[I][K]+Fare[K][J]);
        }
        // The unordered trip must be feasible. Also check a route via two jewels.
        int Best=99;
        for(int I=0;I<3;I++)for(int J=0;J<3;J++)if(I!=J){
            int A=Stops[I],B=Stops[J],C=Stops[3-I-J];
            Best=FMath::Min(Best,Fare[Port][A]+Fare[A][B]+Fare[B][C]+Fare[C][Port]);
        }
        if(Best<14||Best>18)return false;
        // Include every chest and any two distinct jewels. A straight
        // segment between stops may pick up more than the test requires.
        auto Visit=[&](auto&& Self,int K,int Visited,int Left,int Budget)->bool{
            if(Budget<Fare[K][Port])return false;
            if(!Left)return (Visited&7)==7;
            for(int J=0;J<8;J++)if(!(Visited&(1<<J))){
                int Land=Stops[J];
                if(Self(Self,Land,Visited|(1<<J),Left-1,Budget-Fare[K][Land]))return true;
            }
            return false;
        };
        if(!Visit(Visit,Port,0,5,18))return false;
        // Prefer an actual detour, and never place the optional dive past the
        // base fuel limit. A precise lift on the gold box saves one fuel unit.
        int Merit=-1;
        for(int K=0;K<Cells;++K)if(Tile[K]==Jewel){
            int Cheap=99;
            for(int I=0;I<3;I++)for(int J=0;J<3;J++)if(I!=J){
                int Tour[]={Port,Stops[I],Stops[J],Stops[3-I-J],Port};
                int Base=0;
                for(int Z=0;Z<4;Z++)Base+=Fare[Tour[Z]][Tour[Z+1]];
                for(int Z=0;Z<4;Z++){
                    int U=Tour[Z],V=Tour[Z+1];
                    Cheap=FMath::Min(Cheap,Base-Fare[U][V]+Fare[U][K]+Fare[K][V]);
                }
            }
            int Worth=Cheap*10+Distance(K,Port);
            if(Cheap<=18&&Worth>Merit){Merit=Worth;Treasure=K;}
        }
        return Merit>=0;
    }
    void Chart(FDesk& D){
        Reserve=D.StartFuel;Skips=D.SkipCount;Calm=15+(D.Seed%2);
        FRandomStream Gen(D.Seed);
        int Bag[Cells-1];
        for(int Attempt=0;;Attempt++){
            Port=Gen.RandRange(0,1)?31:3;
            for(int I=0,Ix=0;I<Cells;I++){
                Tile[I]=Sea;if(I!=Port)Bag[Ix++]=I;
            }
            if(Attempt>=128){
                Port=31;Treasure=12;
                Tile[8]=Tile[3]=Tile[26]=Chest;
                Tile[24]=Tile[11]=Island;
                Tile[22]=Tile[2]=Tile[12]=Tile[32]=Tile[15]=Jewel;
                Tile[14]=Tile[19]=Supply;
                Tile[10]=Tile[17]=Tile[29]=Eddy;
                break;
            }
            for(int I=0;I<19;I++)Swap(Bag[I],Bag[Gen.RandRange(I,Cells-2)]);
            if(Distance(Bag[0],Bag[1])<3||Distance(Bag[1],Bag[2])<3||Distance(Bag[0],Bag[2])<3)continue;
            if(Distance(Bag[0],Port)<3||Distance(Bag[1],Port)<3||Distance(Bag[2],Port)<3)continue;
            for(int I=0;I<19;I++)Tile[Bag[I]]=I<3?Chest:I<8?Jewel:I<10?Supply:I<14?Island:Eddy;
            if(FairVoyage(Bag))break;
        }
        Boat=From=Port;Tile[Port]=Home;Heading=Port==31?-PI*.5f:PI*.5f;
        Tile[Treasure]=Deep;
        int Perks[]={0,1,2,3},Count=0;
        for(int I=0;I<Cells;I++)if(Tile[I]==Jewel){
            Swap(Perks[Count],Perks[Gen.RandRange(Count,3)]);
            Gift[I]=Perks[Count++];
        }
        // A wake is consumed on departure. It cannot be farmed by doubling back.
        int Streams=0;
        for(int I=0;I<Cells&&Streams<5;I++){
            int K=(I*13+D.Seed)%Cells;
            if(Tile[K]!=Sea||Distance(K,Port)<2)continue;
            for(int J=0;J<4;J++){
                int Land=NextCell(K,(J+I+D.Seed)%4);
                if(Land<0||Tile[Land]==Island||Tile[Land]==Eddy)continue;
                Flow[K]=Land+1;++Streams;break;
            }
        }
        Note=TEXT("배 옆의 밝은 칸을 눌러 출발해요.");
        if(D.Replay){
            FString Board;
            for(int I=0;I<Cells;I++)Board+=FString::FromInt(Tile[I]);
            UE_LOG(LogTemp,Display,TEXT("TIDE|board=%s|fuel=%d"),*Board,Reserve);
        }
    }
    static void Ship(FDesk& D,float A,float B,float Heading){
        float DX=FMath::Cos(Heading),DY=FMath::Sin(Heading);
        auto P=[&](float U,float V){return FVector2D(A+DX*U-DY*V,B+DY*U+DX*V);};
        auto L=[&](FVector2D U,FVector2D V,uint32 C,float W,float Alpha){
            D.Line(U.X,U.Y,V.X,V.Y,C,W,Alpha);
        };
        D.Poly({P(-30,-14),P(10,-17),P(37,0),P(10,17),P(-30,14)},0x072C41);
        D.Poly({P(-28,-13),P(10,-14),P(32,0),P(10,14),P(-28,13)},0xFFF1C9);
        D.Poly({P(-23,-9),P(11,-10),P(24,0),P(11,10),P(-23,9)},0xBB7337);
        D.Poly({P(-13,-11),P(9,-11),P(9,11),P(-13,11)},0xEA5E32);
        L(P(5,-8),P(5,8),0x203748,5,1);
        L(P(-11,-8),P(-11,8),0xFFF6DF,3,1);
        L(P(-1,0),P(-3,-19),0xFFCF68,3,1);
        D.Disc(A,B,4,Snow);
        for(int I:{-1,1})L(P(-29,I*10),P(-43,I*19),Snow,3,.75f);
    }
    static void Islet(FDesk& D,float A,float B,float S,int K){
        const uint32 Colors[]={0x338E95,0x70B8AC,0xE3CF90,0x68A274};
        for(int I=0;I<4;++I){
            float R=(31-5*I)*S;
            D.Disc(A,B,R,Colors[I]);D.Disc(A+14*S,B-5*S,R*.75f,Colors[I]);
            D.Disc(A-12*S,B+6*S,R*.67f,Colors[I]);
        }
        for(int J=-1;J<=1;J++){
            float P=A+J*10*S,Q=B+((J+K)%2)*7*S;
            D.Disc(P+2*S,Q+3*S,7*S,0x225961);D.Disc(P,Q,7*S,J==0?0xAFCE68:0x348566);
        }
        if(K%3==0){
            D.Rect(A-5,B-20,10,22,Snow);D.Rect(A-5,B-13,10,6,0xF36942);
            D.Rect(A-7,B-23,14,6,Gold);
            D.Poly({{A-10,B-23},{A,B-30},{A+10,B-23}},0xF36942);
        }
    }
    void Ocean(FDesk& D){
        D.Rect(0,84,1600,746,0x0E2331);
        D.Rect(0,84,1040,746,0x0C5067);
        FRandomStream G(int32(uint32(D.Seed)^15347u));
        for(int I=0;I<17;++I){
            float A=G.FRandRange(75,977),B=G.FRandRange(157,754);
            D.Disc(A,B,67,0x148384,.26f);D.Disc(A,B,46,0x258E92,.24f);
        }
        for(int I=0;I<210;++I){
            float A=G.FRandRange(34,986),B=G.FRandRange(111,809),T=I+D.Time*1.45f;
            A+=FMath::Cos(T)*8;
            D.Line(A,B,A+12,B+1,0xA5F5E1,2,.23f+.12f*FMath::Sin(T));
            if(I%3==0)D.Line(A+9,B-5,A+22,B-5,0xA5F5E1,1.5f,.35f);
        }
        Grid(D,0xB6EFE7);
        if(Calm<=3){
            const float Alpha=Calm?.12f:.32f;
            D.Rect(0,84,1040,746,0x101931,Alpha);
            for(int I=0;I<85;++I){
                float X0=FMath::Fmod(I*673.f+170.f*D.Time,1000.f);
                float Y0=FMath::Fmod(I*293.f+480.f*D.Time,704.f)+89;
                D.Line(X0,Y0,X0+10,Y0+28,0xb8dcf5,2,Alpha);
            }
        }
    }
    void Voyage(FDesk& D){
        if(Boat<0)Chart(D);
        if(Next||Done)return;
        if(Moving){
            if(D.Time-SailAt<Span){D.Bed(EFeel::Motor,.36f,Leaping?1.43f:.95f);return;}
            Moving=false;Arrival=D.Time;
            if(Tile[Boat]==Chest||Tile[Boat]==Deep){
                Hook=true;HookAt=D.Time;Misses=0;LensOn=false;
                D.Fx(EFeel::Chime);
                Note=Tile[Boat]==Deep?TEXT("황금함 발견! 도전할까요?"):TEXT("기록함 발견! 줄을 당기세요.");
            }else if(Tile[Boat]==Supply){
                Tile[Boat]=Sea;Reserve+=2;D.Fx(EFeel::Snap);D.Tone(5);
                Celebrate(D,TEXT("연료 +2"));Note=TEXT("주유 완료   ·   연료 +2");
            }else if(Tile[Boat]==Jewel){
                const int Id=Gift[Boat],Value=Id==3?800:250;
                Tile[Boat]=Sea;++Gems;Points+=Value;D.Tone(FMath::Min(7,2+Gems));
                if(Id==0){++Skips;Note=TEXT("급류 충전! 두 칸 뛰기 +1회");}
                if(Id==1){Shield=true;Note=TEXT("다음 소용돌이에서 연료 2 절약!");}
                if(Id==2){Lens=true;Note=TEXT("인양할 때 E로 렌즈를 한 번 쓰세요.");}
                if(Id==3)Note=TEXT("붉은 루비!    +800점");
                Celebrate(D,FString::Printf(TEXT("+%d"),Value));
            }else if(Tile[Boat]==Eddy){
                if(Shield){Shield=false;D.Fx(EFeel::Chime);Note=TEXT("방어 성공! 연료 2 절약");}
                else {D.Fx(EFeel::Bump);Note=TEXT("소용돌이에 휘말렸어요!");}
            }else if(Boat==Port&&Round==3){
                Next=true;Flash=D.Time;
                Points+=400+Reserve*55+Skips*100;
                D.Fx(EFeel::Win);Note=TEXT("무사 귀항! 기록함 3개 확보");
            }else{
                D.Fx(EFeel::Drop,.8f,1.35f);
                Note=Flow[Boat]?TEXT("화살표 쪽 한 칸은 연료가 공짜!"):Round==3?TEXT("등대로 돌아가면 성공!"):FString::Printf(TEXT("%s 도착"),*Label(Boat));
            }
            if(D.Replay)UE_LOG(LogTemp,Display,TEXT("TIDE|arrive=%s|fuel=%d|gems=%d|chests=%d|skips=%d"),*Label(Boat),Reserve,Gems,Round,Skips);
            return;
        }
        if(Hook){
            const bool GoldBox=Tile[Boat]==Deep;
            if(D.Time-HookAt<.08f)return;
            if(Lens&&(D.Hit(EKeys::E)||(D.Press&&D.Over(1084,504,230,66)))){
                Lens=false;LensOn=true;D.Fx(EFeel::Glow);
                Note=TEXT("이 함에만 확대 렌즈 적용!");return;
            }
            if(GoldBox&&(D.Hit(EKeys::F)||(D.Press&&D.Over(1330,504,230,66)))){
                Hook=false;Arrival=D.Time;D.Fx(EFeel::Drop);
                Note=TEXT("황금함은 다시 와서 건질 수 있어요.");
                return;
            }
            if(!(D.Hit(EKeys::SpaceBar)||(D.Press&&D.Over(1084,737,476,73))))return;
            if(GoldBox&&Reserve<2){
                D.Fx(EFeel::Error);Note=TEXT("연료 부족! F로 지나가세요.");return;
            }
            float Error=FMath::Abs(Aim(D.Time)-Needle(D.Time));
            bool Caught=Error<=Net(D);
            if(!Caught&&!Misses){
                ++Misses;HookAt=D.Time;Streak=0;
                Note=TEXT("속도를 늦췄어요. 한 번 더!");
                D.Fx(EFeel::Bump);return;
            }
            if(!Caught&&!GoldBox&&NetUses){
                // Rescue is single-use. Further misses cost fuel.
                Reserve=FMath::Max(0,Reserve-1);
                Misses=2;HookAt=D.Time;Streak=0;
                D.Fx(EFeel::Bump);
                Note=Reserve?TEXT("그물 소진   ·   연료 −1   ·   재도전"):TEXT("연료 소진! 인양 후 항로를 확인해요.");
                if(D.Replay)UE_LOG(LogTemp,Display,TEXT("TIDE|retry|fuel=%d"),Reserve);
                return;
            }
            bool Bull=Error<=.068f;
            Streak=Bull?Streak+1:0;
            int Plus=GoldBox?(Bull?1950:Caught?1450:0):(Bull?950:Caught?700:150);
            if(GoldBox){
                Reserve-=Bull?1:2;
                Salvaged=Caught;
                GoldValue=Plus;
                Note=Bull?TEXT("황금함 정중앙! 연료 −1"):Caught?TEXT("황금함 인양! 연료 −2"):TEXT("황금함을 놓쳤어요. 연료 −2");
            }else{
                if(!Misses)++FirstCatches;
                if(!Caught)++NetUses;
                ++Round;
                Note=Bull?TEXT("정중앙!   +950점"):Caught?TEXT("기록함 인양!   +700점"):TEXT("그물로 구조   ·   +150점");
            }
            if(Streak>1){
                Plus+=200*(Streak-1);
                Note=FString::Printf(TEXT("정중앙 %d연속!    +%d점"),Streak,Plus);
            }
            Points+=Plus;Hook=false;Tile[Boat]=Sea;Arrival=D.Time;
            Celebrate(D,FString::Printf(TEXT("+%d"),Plus));
            D.Fx(Caught?EFeel::Win:EFeel::Bump,.86f);
            if(D.Replay)UE_LOG(LogTemp,Display,TEXT("TIDE|caught=%d|points=%d|fuel=%d|bonus=%d|net=%d|gold=%d"),Round,Points,Reserve,Plus,NetUses,int(Salvaged));
            return;
        }
        bool Safe=false;
        for(int I=0;I<Cells;I++)if(Toll(I)<=Reserve&&(Reach(I,false)||(Skips&&Reach(I,true)))){Safe=true;break;}
        if(Salvaged&&(D.Hit(EKeys::E)||(D.Press&&D.Over(1084,598,476,68)))){
            if(!TradeReady){
                TradeReady=true;D.Fx(EFeel::Latch);
                Note=TEXT("황금함 별과 점수를 포기할까요?");
            }else{
                TradeReady=false;Salvaged=false;Points-=GoldValue;Reserve+=3;
                D.Fx(EFeel::Horn);Celebrate(D,TEXT("연료 +3"));
                Note=TEXT("황금함을 연료 3과 교환했어요.");
            }
            return;
        }
        if(!Safe&&Salvaged){
            if(!TradeReady)Note=TEXT("좌초 위기! E로 황금함을 바꾸세요.");
            return;
        }
        if(!Safe){
            if(D.Time-Arrival>.75f){
                Done=true;D.Challenge(Salvaged,FirstCatches>=2);
                D.Finish(false,Points,FString::Printf(TEXT("항해 연료 부족  ·  기록함 %d개  ·  보석 %d개"),Round,Gems));
            }
            return;
        }
        if(Skips&&(D.Hit(EKeys::F)||(D.Press&&D.Over(1084,738,476,72)))){
            TradeReady=false;Boost=!Boost;D.Fx(EFeel::Latch);
            Note=Boost?TEXT("두 칸 앞에 표시된 곳을 고르세요."):TEXT("한 칸씩 항해합니다.");
            return;
        }
        int K=-1;
        int Dir=-1;
        if(D.Hit(EKeys::Right)||D.Hit(EKeys::D))Dir=0;
        if(D.Hit(EKeys::Down)||D.Hit(EKeys::S))Dir=1;
        if(D.Hit(EKeys::Left)||D.Hit(EKeys::A))Dir=2;
        if(D.Hit(EKeys::Up)||D.Hit(EKeys::W))Dir=3;
        if(Dir>=0){
            K=NextCell(Boat,Dir);
            if(K>=0&&Boost)K=NextCell(K,Dir);
        }else if(D.Press&&Hover(D)>=0)K=Hover(D);
        else return;
        if(!Reach(K,Boost)||Toll(K)>Reserve){
            if(K>=0&&Tile[K]==Island)Note=Skips&&!Boost?TEXT("섬을 피해 가거나 F로 건너세요."):TEXT("섬에 도착할 수는 없어요.");
            else if(Reach(K,Boost)&&Toll(K)>Reserve)Note=TEXT("연료 부족! 다른 항로를 고르세요.");
            else Note=Boost?TEXT("두 칸 앞의 표시를 누르세요."):TEXT("배 옆에 표시된 칸을 누르세요.");
            D.Fx(EFeel::Error,.57f);return;
        }
        TradeReady=false;Leaping=Boost;Boost=false;
        if(Leaping)--Skips;
        const int Cost=Toll(K);
        if(!Cost){D.Tone(5);Flow[Boat]=0;}
        Reserve-=Cost;
        if(Calm>0&&--Calm==0)D.Fx(EFeel::Horn);
        From=Boat;Boat=K;SailAt=D.Time;Moving=true;Span=Leaping?.30f:.21f;
        Heading=FMath::Atan2(Y(Boat)-Y(From),X(Boat)-X(From));
        D.Fx(EFeel::Whoosh,.76f,Leaping?1.46f:.91f);
    }
    float Net(FDesk& D)const{
        return FMath::Clamp((Tile[Boat]==Deep?.13f:.22f-.025f*Round)+.12f*(D.InitialZoom-1)+.06f*Misses+(LensOn?.105f:0.f),.11f,.37f);
    }
    void Map(FDesk& D){
        Voyage(D);
        if(Done)return;
        if(Next&&D.Time-Flash>.9f){
            Done=true;D.Challenge(Salvaged,FirstCatches>=2);
            D.Finish(true,Points,FString::Printf(TEXT("첫 시도 %d회 성공  ·  보석 %d개  ·  남은 연료 %d"),FirstCatches,Gems,Reserve));return;
        }
        Ocean(D);
        const bool Free=!Moving&&!Next&&!Hook;
        int Over=Hover(D);
        for(int I=0;I<Cells;I++){
            float A=X(I),B=Y(I);
            const bool Hot=I==Over&&Free;
            if(Free&&Reach(I,Boost)){
                uint32 Edge=Tile[I]==Eddy?Red:Boost?Gold:Teal;
                D.Rect(A-60,B-60,120,120,Edge,Hot?.29f:.12f);
                Bracket(D,A,B,Hot?55:59,Hot?Snow:Edge);
            }
            if(Tile[I]==Island){Islet(D,A,B,1.26f,I%2+1);continue;}
            if(Tile[I]==Home){
                float C=A-26;
                D.Disc(C,B+11,39,0x73D3CE,.28f);
                D.Disc(C,B+12,31,0xD9C692);
                D.Disc(C,B+12,25,0x74A869);
                D.Rect(C-11,B-30,22,44,Snow);D.Rect(C-11,B-16,22,13,0xEC6244);
                D.Rect(C-16,B-34,32,5,0x143552);D.Rect(C-10,B-46,20,12,Gold);
                D.Poly({{C-17,B-46},{C,B-58},{C+17,B-46}},0xFA7553);
                D.Disc(C,B-39,20+6*FMath::Sin(D.Time*4),Gold,.28f);
                if(Round==3&&I!=Boat)Ring(D,A,B,53+4*FMath::Sin(D.Time*5),Gold,5);
                D.Rect(C-31,B+27,62,30,0x102F3D);
                D.Txt(C,B+30,TEXT("등대"),22,Snow,.5f);
            }
            if(Flow[I]){
                int To=Flow[I]-1;
                float DX=(X(To)-A)/132,DY=(Y(To)-B)/132;
                for(int J=0;J<3;++J){
                    float H=(I==Boat?37:0)+J*12-9+4*FMath::Sin(4*D.Time);
                    for(int Side:{-1,1})
                        D.Line(A+H*DX,B+H*DY,A+(H-10)*DX+12*Side*DY,B+(H-10)*DY-12*Side*DX,Teal,4,.64f+.14f*J);
                }
            }
            if(Tile[I]==Chest||Tile[I]==Deep){
                const bool Rare=Tile[I]==Deep;
                const uint32 Rim=Rare?Gold:0xCCEDFF;
                if(Rare)Ring(D,A,B,47+3*FMath::Sin(5*D.Time),Gold,2,.64f);
                float Q=B+3*FMath::Sin(D.Time*4+I);
                D.Disc(A,Q,41,Rim,.17f);
                Ring(D,A,Q,39+3*FMath::Sin(5*D.Time+I),Rim,3,.8f);
                D.Rect(A-24,Q-5,48,23,0x582E22);D.Rect(A-21,Q-3,42,18,Rare?0xC5793E:0x6687AC);
                D.Rect(A-25,Q-17,50,13,Rim);D.Rect(A-19,Q-15,38,9,Rare?0xE59035:0x94BFDE);
                D.Rect(A-5,Q-7,10,10,Snow);
                if(Rare){
                    D.Rect(A-45,B+27,90,31,0x563824);
                    D.Txt(A,B+30,TEXT("황금함"),23,Gold,.5f);
                }
            }
            if(Tile[I]==Jewel){
                const uint32 Tint=GiftTint(Gift[I]);
                D.Disc(A,B-8,27,Tint,.26f);
                Gem(D,A,B-8+3*FMath::Sin(4*D.Time+I),22,Tint);
                D.Rect(A-53,B+23,106,31,0x102F3D);
                D.Txt(A,B+25,GiftName(Gift[I]),21,Tint,.5f);
                D.Line(A+12,B-18,A+22,B-18,Snow,3);D.Line(A+17,B-23,A+17,B-13,Snow,3);
            }
            if(Tile[I]==Supply){
                D.Rect(A-14,B-33,20,12,Teal);D.Rect(A-9,B-29,10,8,0x124B58);
                D.Rect(A+6,B-28,8,11,Snow);
                D.Rect(A-21,B-21,42,46,0x22484A);D.Rect(A-19,B-19,38,42,Teal);
                D.Txt(A,B-11,TEXT("+2"),26,0x102F3D,.5f);
            }
            if(Tile[I]==Eddy){
                D.Disc(A,B,40,0x7A2238,.38f);
                for(int J=0;J<28;J++){
                    float T=J*.47f+4*D.Time,R=5+1.13f*J;
                    D.Line(A+R*FMath::Cos(T),B+.68f*R*FMath::Sin(T),A+(R+1)*FMath::Cos(T+.49f),B+.68f*(R+1)*FMath::Sin(T+.49f),Red,3);
                }
                D.Txt(A,B+24,FString::Printf(TEXT("−%d"),Toll(I)),24,Shield?Teal:Red,.5f);
            }
            if(Tile[I]==Sea&&!Flow[I]&&I!=Boat&&Free&&Reach(I,Boost))D.Disc(A,B,6,Boost?Gold:Teal);
            if(Free&&Reach(I,Boost)){
                const int Cost=Toll(I);
                const uint32 Color=Cost>Reserve?Red:!Cost?Teal:Calm?Snow:Gold;
                D.Rect(A-58,B-58,39,27,0x102839);
                D.Txt(A-39,B-56,Cost?FString::Printf(TEXT("−%d"),Cost):FString(TEXT("0")),22,Color,.5f);
            }
        }
        float T=Moving?FMath::Clamp((D.Time-SailAt)/Span,0.f,1.f):1.f;
        T=T*T*(3-2*T);
        float U=X(Boat)+(Boat==Port?29:0),V=Y(Boat)-(Hook?42:0);
        float A=X(From)+(From==Port?29:0),B=Y(From);
        float P=A+(U-A)*T,Q=B+(V-B)*T+3*FMath::Sin(4*D.Time);
        if(Moving){
            D.Line(A,B,P,Q,Leaping?Gold:Teal,11,.44f);
            D.Line(A,B,P,Q,Snow,3,.73f);
            if(Leaping){D.Disc(P,Q,24,0x021C24,.39f);Q-=38*FMath::Sin(PI*T);}
        }
        if(Hook)D.Line(U,V,U,V+39,Gold,4);
        Ship(D,P,Q,Heading);
        float Age=D.Time-Arrival;
        if(Age<.46f)Ring(D,U,V,25+90*Age,Teal,4,1-Age/.46f);
        if(RewardCell>=0&&D.Time-RewardAt<.65f){
            float L=(D.Time-RewardAt)/.65f;
            float AX=X(RewardCell),AY=Y(RewardCell);
            for(int J=0;J<8;J++){
                float Phi=J*PI*.25f+L,R=26+45*L;
                Gem(D,AX+R*FMath::Cos(Phi),AY+R*FMath::Sin(Phi),10-5*L,J%2?Teal:Gold,1-L);
            }
            float Top=AY-53-26*L;
            D.Rect(AX-48,Top-3,96,31,0x0D253D,.94f);
            D.Txt(AX,Top,Reward,24,Gold,.5f);
        }
        if(Next)for(int J=0;J<10;J++){
            float Rad=36+59*(D.Time-Flash),Dir=J*PI/5+D.Time;
            Gem(D,U+Rad*FMath::Cos(Dir),V+Rad*FMath::Sin(Dir),10,Gold);
        }
        Scoreboard(D,TEXT("기록함"),TEXT("남은 연료"));
        D.Txt(1084,294,Note,26,Hook||Next||Round==3?Gold:Snow);
        if(Hook){
            float Band=Net(D),Bar=Needle(D.Time),Center=Aim(D.Time);
            D.Txt(1084,369,Tile[Boat]==Deep&&!Misses?TEXT("움직이는 초록을 노리세요!"):TEXT("초록에 맞춰 당기세요."),28,Snow);
            const bool Rare=Tile[Boat]==Deep;
            D.Txt(1084,419,Rare?TEXT("연료 −2   ·   정중앙은 −1"):TEXT("정중앙 +950점   ·   초록 +700점"),24,Gold);
            D.Txt(1084,461,Rare?(Misses?TEXT("한 번 더 놓치면 황금함을 잃어요."):TEXT("인양 성공 시 1,450점 이상")):
                (NetUses?(Misses?TEXT("다시 놓치면 연료 −1, 재도전"):TEXT("그물 없음! 두 번 놓치면 연료 −1")):
                 (Misses?TEXT("또 놓치면 마지막 그물을 써요."):TEXT("두 번 놓치면 그물로 구조해요."))),23,Fade);
            D.Rect(1084,657,476,39,0x324B59);
            D.Rect(1084+476*(Center-Band),657,952*Band,39,Teal);
            D.Rect(1084+476*Center-32,657,64,39,Gold);
            float At=1084+476*Bar;
            D.Rect(At-5,645,10,64,0x092334);D.Rect(At-3,641,6,66,Snow);
            D.Txt(1084,596,Streak?FString::Printf(TEXT("정중앙 %d회 연속   ·   다음 보너스 +%d"),Streak,200*Streak):FString(TEXT("노랑 정중앙을 연속으로 맞히면 추가 점수!")),21,Gold);
            D.Button(1084,737,476,73,Rare?TEXT("Space   황금함 인양"):TEXT("Space   기록함 인양"),FMath::Abs(Center-Bar)<=Band);
            if(Lens)D.Button(1084,504,230,66,TEXT("E   렌즈 쓰기"));
            else if(LensOn)D.Txt(1199,524,TEXT("렌즈 사용 중"),24,Teal,.5f);
            if(Rare)D.Button(1330,504,230,66,TEXT("F   지나가기"));
        }else{
            const uint32 Weather=Calm>3?Teal:Calm?Gold:Red;
            D.Rect(1084,349,476,77,Calm>3?0x183A48:0x55323A);
            D.Txt(1101,364,Calm?FString::Printf(TEXT("폭풍까지 %d회 이동"),Calm):FString(TEXT("폭풍 속 항해")),26,Weather);
            D.Txt(1542,366,Calm?TEXT("이동 연료 1"):TEXT("이동 연료 2"),24,Snow,1);
            for(int I=0;I<15+D.Seed%2;++I)D.Rect(1102+I*27,405,23,7,I<Calm?Weather:0x122536);
            D.Txt(1084,451,Round==3?FString::Printf(TEXT("등대 %s 복귀"),*Label(Port)):FString(TEXT("기록함 3개 모아 귀항")),25,Gold);
            D.Txt(1560,451,FString::Printf(TEXT("첫 시도 성공 %d회"),FirstCatches),23,FirstCatches>=2?Teal:Fade,1);
            Gem(D,1097,523,13,0xB3DDFF);
            D.Txt(1122,511,FString::Printf(TEXT("보석 %d    그물 %d    방어 %d    렌즈 %d"),Gems,1-NetUses,int(Shield),int(Lens)),25,Snow);
            if(Salvaged&&!Next)D.Button(1084,598,476,68,TradeReady?FString::Printf(TEXT("E   교환 확정    −%d점    연료 +3"),GoldValue):FString(TEXT("E   황금함을 연료 3으로 교환")),TradeReady);
            else D.Txt(1084,582,Salvaged?TEXT("황금함 귀항 성공!"):Tile[Treasure]==Deep?TEXT("황금함   ·   연료 −2로 도전 / F 통과"):TEXT("황금함 없음"),24,Gold);
            D.Txt(1084,688,FString::Printf(TEXT("화살표 무료     주유 +2     소용돌이 −%d"),(Shield?1:3)+int(!Calm)),23,Teal);
            if(Skips>0&&!Next)D.Button(1084,738,476,72,Boost?FString(TEXT("F   급류 취소")):FString::Printf(TEXT("F   급류로 두 칸 이동   ·   %d회 남음"),Skips),Boost);
            else D.Txt(1322,758,Next?TEXT("귀항 완료"):TEXT("급류를 모두 썼습니다."),26,Gold,.5f);
        }
        D.Tip=Hook?TEXT("Space   초록에 맞춰 인양       E   렌즈로 이번 함 확대       노랑 정중앙은 추가 점수"):
            TradeReady?TEXT("E   황금함을 연료로 교환       이동하면 교환을 취소합니다."):
            TEXT("방향키 / WASD / 클릭   이동       F   두 칸 뛰기       폭풍이 오면 연료가 1 더 들어요. 화살표는 무료!");
    }

    // Reversible optical circuits. Split the lights en route to the center.
    static constexpr uint32 Sun=0xFFB94E, Aqua=0x50DEFF, Violet=0xD9A6FF;
    int Mirror[Cells]={}, Solution[Cells]={}, Order[Cells]={}, Elbows=0, Half=0;
    int Entry[2]={},EntryDir[2]={},Target=0;
    // Codes 1..3 and 4..6 are separate triplets. A turn propagates just
    // one link. Turning an end changes two mirrors, the middle changes all three.
    int Chain[Cells]={},ChainNode[7]={},UndoCell=-1;
    bool Needed[Cells]={},UndoSpent=false;
    static bool Linked(int A,int B){
        return A&&B&&(A-1)/3==(B-1)/3&&FMath::Abs(A-B)<=1;
    }
    void Flip(int K){
        Needed[K]=!Needed[K];
        for(int J=0;J<Elbows;J++){
            int Other=Order[J];
            if(Other==K||Linked(Chain[K],Chain[Other]))Mirror[Other]=3-Mirror[Other];
        }
    }
    uint32 GearInk(int Code)const{return Code>3?0x8EF1A4:Violet;}
    int Turned=-1,PreviousMask=0,Used=0;
    float TurnAt=-2,LightAt=-2;
    bool UseHint=false,Assisted=false;
    bool Prism[Cells]={};
    int SideTarget=-1,Wants=0;
    // In room two we teach the chain first. The prism and its one extra
    // steering mirror pop out only after the player lights the main receiver.
    int HiddenPrism=-1,HiddenSide=-1,HiddenColor=0,HiddenMirror=-1,HiddenAngle=0;
    float RevealAt=-10;
    bool MixOffer=false;
    struct FBeam{
        // One pass per (cell, incoming direction). Each of the two prisms
        // can create four branches, each requiring a start and an exit.
        static constexpr int Capacity=Cells*4+20;
        float PX[Capacity]={},PY[Capacity]={};
        int N=0;
        bool Hit=false,Side=false,Start[Capacity]={};
        void Add(float A,float B,bool New=false){PX[N]=A;PY[N]=B;Start[N++]=New;}
    };
    static int NextCell(int K,int Dir){
        if(Dir==0)return K%Cols<6 ? K+1:-1;
        if(Dir==2)return K%Cols>0 ? K-1:-1;
        if(Dir==1)return K<Cells-Cols ? K+Cols:-1;
        return K>=Cols ? K-Cols:-1;
    }
    void Trace(int I,FBeam& B)const{
        int K=Entry[I],Dir=EntryDir[I];
        bool Visited[Cells][4]={};
        int Fork[8],HeadingAt[8],Count=0;
        B.Add(Dir==0?25:1027,Y(K));
        for(;;){
            while(!Visited[K][Dir]){
                Visited[K][Dir]=true;
                if(K==Target||K==SideTarget){
                    B.Add(X(K),Y(K));
                    if(K==Target)B.Hit=true;else B.Side=true;
                    break;
                }
                if(Mirror[K]){
                    B.Add(X(K),Y(K));
                    if(Prism[K]){
                        const int Straight=NextCell(K,Dir);
                        if(Straight>=0){Fork[Count]=K;HeadingAt[Count++]=Dir;}
                    }
                    Dir^=Mirror[K]==1?3:1;
                }
                int NewK=NextCell(K,Dir);
                if(NewK<0){
                    B.Add(X(K)+(Dir==0?64:Dir==2?-64:0),Y(K)+(Dir==1?64:Dir==3?-64:0));break;
                }
                K=NewK;
            }
            if(!Count)break;
            --Count;Dir=HeadingAt[Count];K=Fork[Count];
            B.Add(X(K),Y(K),true);K=NextCell(K,Dir);
        }
    }
    void Circuit(FDesk& D){
        MissionFuel=false;
        if(!Round)Reserve=D.TurnBudget;
        ++Round;Next=false;Turned=-1;TurnAt=LightAt=-2;Used=0;Elbows=0;
        PreviousMask=0;UseHint=false;UndoCell=-1;UndoSpent=false;
        HiddenPrism=SideTarget=-1;Wants=0;RevealAt=-10;MixOffer=false;
        for(int I=0;I<Cells;I++){Mirror[I]=Solution[I]=Chain[I]=0;Needed[I]=Prism[I]=false;}
        FRandomStream Gen(int32(uint32(D.Seed)^uint32(Round)*0xBC7927CDu));
        bool FlipX=Gen.RandRange(0,1)!=0,FlipY=Gen.RandRange(0,1)!=0;
        auto Place=[&](int K){return (FlipY?4-K/Cols:K/Cols)*Cols+(FlipX?6-K%Cols:K%Cols);};
        // Each row lists the length of the left route followed by its elbows
        // and the right route's elbows. optics_case.py checks every orientation,
        // including the alternate solutions through the side crystal.
        static constexpr int Layouts[][11]={
            {1,24,5,19},
            {1,31,1,15},
            {1,10,29,15},
            {1,3,32,18},
            {2,2,16,32,25,27,20},
            {2,28,14,0,7,12,19},
            {2,29,15,30,23,25,18},
            {2,12,19,6,27,23,16},
            {3,33,26,24,18,11,10},
            {3,0,7,10,12,33,31},
            {3,8,22,24,33,5,3},
            {3,5,26,24,28,7,10},
            {4,29,8,9,16,27,34,33,12,11,18},
            {4,6,27,26,19,32,25,22,29,28,14},
            {4,31,24,21,14,2,9,13,27,26,19},
            {4,29,8,9,16,27,34,33,12,11,18},
            {5,6,13,12,26,24,29,22,21,7,10},
            {5,29,15,16,2,3,27,34,30,23,24},
            {5,0,28,30,2,3,13,20,18,32,31},
            {5,9,2,5,12,10,28,14,15,22,24}
        };
        // Prism cells, receiver, then two steering mirrors with their angles.
        static constexpr int Forks[][7]={
            {16,-1,31,30,2,-1,0},
            {-1,12,34,-1,0,13,2},
            {15,-1,13,8,1,-1,0},
            {-1,6,32,-1,0,4,1},
            {33,-1,13,34,1,-1,0},
            {-1,12,25,-1,0,11,1},
            {24,-1,6,27,1,-1,0},
            {-1,10,20,-1,0,13,2},
            {29,18,23,30,1,25,1},
            {19,32,9,12,2,30,2},
            {14,2,8,7,1,1,1},
            {8,12,3,1,1,5,2},
            {13,10,18,20,1,11,2},
            {15,27,11,8,1,25,2},
            {3,20,26,5,2,27,1},
            {12,24,18,19,1,25,1}
        };
        int Layout=Round==1?Gen.RandRange(0,3):Round==2?Gen.RandRange(4,11):Gen.RandRange(12,19);
        static constexpr int Openers[][4]={
            {1,3,8,15},{1,10,32,18},{1,24,30,16},{1,31,12,19}
        };
        const int* Pattern=(Round==1&&D.Seed%2)?Openers[Layout]:Layouts[Layout];
        Elbows=Round==1?3:Round==2?6:10;
        Half=Pattern[0];
        Target=Place(17);
        for(int I=0;I<Elbows;++I)Order[I]=Place(Pattern[I+1]);
        for(int Id=0;Id<2;++Id){
            int Start=Id?Half:0,Stop=Id?Elbows:Half;
            int Dir=EntryDir[Id]=(bool(Id)!=FlipX)?2:0;
            Entry[Id]=Order[Start]/Cols*Cols+(Dir==0?0:6);
            for(int J=Start;J<Stop;J++){
                int K=Order[J],To=J==Stop-1?Target:Order[J+1];
                int Out=(K%Cols==To%Cols)?(To>K?1:3):(To>K?0:2);
                Mirror[K]=Solution[K]=(Dir^Out)==3?1:2;
                Dir=Out;
            }
        }
        if(Round>=2){
            const int* Parts=Forks[Layout-4];
            SideTarget=Place(Parts[2]);
            Wants=0;
            for(int Id=0;Id<2;Id++)if(Parts[Id]>=0){
                Prism[Place(Parts[Id])]=true;
                Wants|=1<<Id;
                int K=Place(Parts[3+Id*2]),Angle=Parts[4+Id*2];
                Order[Elbows++]=K;
                Mirror[K]=Solution[K]=(FlipX!=FlipY)?3-Angle:Angle;
            }
        }
        auto Connect=[&](int Code,int I,int J,int K){
            int Nodes[]={Order[I],Order[J],Order[K]};
            // Vary which optical path holds the centre gear. Permuting
            // nodes does not change the invertible three-mirror action.
            if(Round==3)Swap(Nodes[1],Nodes[(D.Seed/Code)%3]);
            if(Gen.RandRange(0,1))Swap(Nodes[0],Nodes[2]);
            for(int L=0;L<3;L++){Chain[Nodes[L]]=Code+L;ChainNode[Code+L]=Nodes[L];}
        };
        // Each chain deliberately straddles the two light paths. Scramble by
        // applying reversible player actions. The parity records exact hints,
        // including turns on a mirror whose own angle is already correct.
        if(Round==2)Connect(1,0,Half,Half+1);
        if(Round==3){
            Connect(1,0,Half,Half+2);
            Connect(4,Half+1,1,3);
        }
        for(int I=0;I<Elbows;++I)if(!Chain[Order[I]]&&!(D.StartOverlap&&Round==1&&I<Half))Flip(Order[I]);
        if(Round>=2){
            Flip(ChainNode[2]);
            Flip(ChainNode[Gen.RandRange(0,1)?1:3]);
        }
        if(Round==3){
            Flip(ChainNode[4]);
            Flip(ChainNode[6]);
            // Leave a four-turn margin on the shortest winning route.
        }
        if(Round==2){
            for(int K=0;K<Cells;K++)if(Prism[K]){HiddenPrism=K;Prism[K]=false;}
            HiddenMirror=Order[Elbows-1];HiddenAngle=Mirror[HiddenMirror];
            Mirror[HiddenMirror]=0;HiddenSide=SideTarget;HiddenColor=Wants;
            SideTarget=-1;Wants=0;
        }
        if(D.Replay){
            FString Required;
            for(int I=0;I<Elbows;I++){
                int K=Order[I];
                if(Needed[K])Required+=FString::Printf(TEXT(" %s(%.0f,%.0f)"),*Label(K),X(K),Y(K));
            }
            UE_LOG(LogTemp,Display,TEXT("BEAM|round=%d|turns=%d|solve=%s"),Round,Reserve,*Required);
        }
    }
    static void Ray(FDesk& D,const FBeam& B,uint32 Color){
        for(int J=1;J<B.N;J++){
            if(B.Start[J])continue;
            float A=B.PX[J-1],V=B.PY[J-1],U=B.PX[J],W=B.PY[J];
            D.Line(A,V,U,W,Color,32,.09f);
            D.Line(A,V,U,W,Color,15,.22f);
            D.Line(A,V,U,W,Color,7,.98f);
            D.Line(A,V,U,W,0xFFFEF6,2,.8f);
            float Length=FMath::Max(FMath::Abs(A-U),FMath::Abs(W-V));
            for(float S=FMath::Fmod(D.Time*155.f,89.f);S<Length;S+=89){
                float P=A+(U-A)*S/Length,Q=V+(W-V)*S/Length;
                D.Disc(P,Q,11,Color,.27f);D.Disc(P,Q,4.5f,0xFFFFFF);
            }
            if(J!=B.N-1)D.Disc(U,W,19,Color,.22f);
            else if(!B.Hit){
                D.Disc(U,W,12,Color,.35f);D.Disc(U,W,5,Color);
            }
        }
        float Q=B.PX[0],V=B.PY[0],S=Q<500?1.f:-1.f;
        D.Rect(Q-10,V-40,20,80,Color);
        D.Rect(Q-6,V-29,12,58,0x112535);
        D.Poly({{Q,V-13},{Q+17*S,V},{Q,V+13}},Snow);
    }
    void Light(FDesk& D){
        if(!Round)Circuit(D);
        if(Next&&D.Time-Flash>=(Round==3?1.55f:1.05f)){
            if(Round==3||Reserve<=0){
                D.Challenge(!Assisted,Reserve>=4||(Round==3&&PreviousMask==15));
                if(!Done)D.Finish(Round==3,Points,FString::Printf(TEXT("방 %d개 통과  ·  남은 회전 %d회%s"),Round,Reserve,
                    Round==3&&PreviousMask==15?TEXT("  ·  두 색 혼합 +500"):TEXT("")));
                Done=true;return;
            }
            Circuit(D);
        }
        int Hot=Hover(D);
        bool Ask=!MixOffer&&(D.Hit(EKeys::F)||(D.Press&&D.Over(1084,738,476,72)));
        bool Bank=MixOffer&&(D.Hit(EKeys::SpaceBar)||(D.Press&&D.Over(1084,738,476,72)));
        int Select=-1;
        if(!Next&&Reserve>0){
            if(Ask&&Reserve>=D.HintCost){
                for(int I=0;I<Elbows;++I){
                    int K=Order[I];
                    if(Needed[K]&&Mirror[K]){Select=K;break;}
                }
            }else if(!Ask&&D.Press&&Hot>=0&&Mirror[Hot])Select=Hot;
        }
        bool Undo=!Next&&!MixOffer&&!UndoSpent&&UndoCell>=0&&(D.Hit(EKeys::Z)||(D.Press&&D.Over(1084,655,476,63)));
        // Bank the single-colour clear. A bonus attempt can never destroy it.
        if(MixOffer&&Select>=0){
            Flip(Select);
            FBeam A,B;
            Trace(0,A);Trace(1,B);
            Flip(Select);
            if(!A.Hit||!A.Side||!B.Hit||!B.Side){
                Bank=true;Select=-1;D.Fx(EFeel::Drop);
            }
        }
        if(Undo){
            Turned=UndoCell;TurnAt=D.Time;Flip(Turned);UndoSpent=true;
            // Only manual turns set UndoCell, so Z always refunds exactly one.
            UseHint=false;++Reserve;--Used;D.Fx(EFeel::Whoosh,.82f,.8f);
        }else if(Select>=0){
            UseHint=Ask;Assisted=Assisted||Ask;const int Cost=Ask?D.HintCost:1;
            Reserve-=Cost;Used+=Cost;TurnAt=D.Time;Turned=Select;
            UndoCell=Ask?-1:Select;
            Flip(Select);
            if(Chain[Select])D.Fx(EFeel::Latch,.86f,Chain[Select]>3?1.22f:.98f);
            else D.Fx(EFeel::Snap,.82f,Mirror[Select]==1?1.19f:1.f);
        }
        FBeam Rays[2];
        Trace(0,Rays[0]);Trace(1,Rays[1]);
        if(HiddenPrism>=0&&Rays[0].Hit&&Rays[1].Hit){
            Prism[HiddenPrism]=true;Mirror[HiddenMirror]=HiddenAngle;
            HiddenPrism=-1;SideTarget=HiddenSide;Wants=HiddenColor;
            RevealAt=D.Time;UndoCell=-1;
            D.Fx(EFeel::Glow);
            for(int I=0;I<2;I++){Rays[I]=FBeam{};Trace(I,Rays[I]);}
        }
        int MainMask=int(Rays[0].Hit)+2*int(Rays[1].Hit);
        int SideMask=int(Rays[0].Side)+2*int(Rays[1].Side);
        int Mask=MainMask|(SideMask<<2);
        bool LitSide=!Wants||(SideMask&Wants)!=0;
        bool DoubleLight=Round==3&&SideMask==3;
        if(Mask!=PreviousMask){
            LightAt=D.Time;
            if(Mask&&!(MainMask==3&&LitSide))D.Fx(EFeel::Chime,.8f,SideMask?1.36f:Mask==1?.89f:1.17f);
            else if(!Mask)D.Fx(EFeel::Drop,.54f,.75f);
            PreviousMask=Mask;
        }
        if(MainMask==3&&LitSide&&!Next&&Round==3&&!DoubleLight&&Reserve>0&&!Bank){
            if(!MixOffer)D.Fx(EFeel::Chime,.8f,1.3f);
            MixOffer=true;
        }else if(MainMask==3&&LitSide&&!Next){
            MixOffer=false;
            Next=true;Flash=D.Time;
            Points+=FMath::Max(150,650+Round*200-Used*48)+(Round==3?Reserve*70:0)+(DoubleLight?500:0);
            D.Fx(EFeel::Win,.88f);
        }
        if(D.Replay&&(Select>=0||D.Snapshot))UE_LOG(LogTemp,Display,TEXT("BEAM|round=%d|mask=%d|turns=%d|score=%d"),Round,Mask,Reserve,Points);
        if(!Next&&Reserve==0&&D.Time-TurnAt>((UndoCell>=0&&!UndoSpent)?2.5f:.68f)){
            D.Challenge(!Assisted,false);
            if(!Done)D.Finish(false,Points,FString::Printf(TEXT("회전 소진  ·  방 %d개 통과"),Round-1));
            Done=true;return;
        }
        if(D.Time-TurnAt<.28f)D.Bed(EFeel::Glow,.23f,Mask?.99f:.71f);
        D.Rect(0,84,1600,746,0x101E32);
        D.Rect(0,84,1049,746,0x0A1024);
        for(int I=0;I<Cells;I++){
            float A=X(I),B=Y(I);
            D.Rect(A-62,B-62,124,124,(I%2==0)?0x101D33:0x112039);
            for(int U:{-1,1})for(int V:{-1,1})D.Disc(A+U*47,B+V*47,2,Fade,.29f);
            if(Mirror[I]){
                bool Pair=Chain[I]!=0;
                uint32 Edge=Pair?GearInk(Chain[I]):0x557491;
                D.Disc(A,B+5,52,0x080F1E);
                D.Disc(A,B,51,0x213550);
                Ring(D,A,B,50,Edge,3);
                Ring(D,A,B,42,Edge,1,.69f);
                for(int K=0;K<8;K++){
                    float T=K*.25f*PI,U=FMath::Cos(T),V=FMath::Sin(T);
                    D.Line(A+42*U,B+42*V,A+48*U,B+48*V,Edge,3);
                }
                if(I==Hot&&!Next)Bracket(D,A,B,55,Snow);
                else if(Hot>=0&&Linked(Chain[Hot],Chain[I])&&!Next)Bracket(D,A,B,55,Edge);
            }
        }
        Grid(D,0x6388A5);
        Ray(D,Rays[0],Sun);Ray(D,Rays[1],Aqua);
        for(int I=0;I<Cells;++I){
            if(!Mirror[I])continue;
            bool Pair=Chain[I]!=0;
            float A=X(I),B=Y(I),Sign=Mirror[I]==1?-1.f:1.f;
            bool Rotate=I==Turned||(Turned>=0&&Linked(Chain[I],Chain[Turned]));
            float K=Rotate?FMath::Clamp((D.Time-TurnAt)/.14f,0.f,1.f):1.f;
            float T=Sign*PI*(.25f-.5f*FMath::Square(1-K));
            float U=FMath::Cos(T)*42,V=FMath::Sin(T)*42;
            D.Line(A-U,B-V+3,A+U,B+V+3,0x070E20,17);
            D.Line(A-U,B-V,A+U,B+V,Pair?GearInk(Chain[I]):0x83B7CD,13);
            D.Line(A-U,B-V-2,A+U,B+V-2,Snow,5);
            for(int J:{-1,1}){
                D.Disc(A+J*U,B+J*V,8,Pair?GearInk(Chain[I]):Snow);
                D.Disc(A+J*U,B+J*V,4,0x31415E);
            }
            if(Prism[I]){
                D.Poly({{A,B-27},{A+25,B+18},{A-25,B+18}},0x10263F,.91f);
                D.Line(A-25,B+18,A,B-27,Sun,5);
                D.Line(A+25,B+18,A,B-27,Aqua,5);
                D.Line(A-25,B+18,A+25,B+18,Violet,5);
                D.Line(A-U*.34f,B-V*.34f,A+U*.34f,B+V*.34f,Snow,5);
            }
            if(Pair){
                const uint32 Tint=GearInk(Chain[I]);
                D.Disc(A+32,B-34,19,Tint);
                D.Txt(A+32,B-48,FString::FromInt(1+(Chain[I]-1)%3),27,0x091626,.5f);
            }
            if(Rotate&&D.Time-TurnAt<.42f){
                float L=(D.Time-TurnAt)/.42f;
                Ring(D,A,B,44+18*L,UseHint?Gold:Teal,4,1-L);
            }
        }
        if(Wants){
            float A=X(SideTarget),B=Y(SideTarget);
            if(Round==2&&D.Time-RevealAt<3.f){
                float Phase=FMath::Fmod(D.Time-RevealAt,1.f);
                Ring(D,X(HiddenMirror),Y(HiddenMirror),50+23*Phase,Teal,4,1-Phase);
                Ring(D,A,B,44+23*Phase,Teal,4,1-Phase);
            }
            uint32 Tint=SideMask==3?Violet:SideMask==1?Sun:SideMask==2?Aqua:0x7286A5;
            D.Disc(A,B,38,0x192845);
            Ring(D,A,B,36,Wants==1?Sun:Wants==2?Aqua:Snow,3);
            Gem(D,A,B,LitSide?24+3*FMath::Sin(6*D.Time):17,Tint);
            if(LitSide)Ring(D,A,B,43+3*FMath::Sin(D.Time*4),Tint,3);
            if(D.Time-LightAt<.46f&&SideMask)Ring(D,A,B,44+100*(D.Time-LightAt),Tint,4,1-(D.Time-LightAt)/.46f);
        }
        float CX=X(Target),CY=Y(Target);
        uint32 Now=MainMask==3?Violet:MainMask==2?Aqua:MainMask==1?Sun:0x6E7CA2;
        D.Disc(CX,CY,53,0x152036);
        Ring(D,CX,CY,51,Now,3);
        D.Disc(CX,CY,44+4*FMath::Sin(4*D.Time),Now,.24f);
        Gem(D,CX,CY,34+4*FMath::Sin(3*D.Time),Now);
        if(D.Time-LightAt<.55f){
            float F=(D.Time-LightAt)/.55f;
            Ring(D,CX,CY,44+102*F,Now,5,1-F);
        }
        if(Next)for(int J=0;J<12;J++){
            float T=J*PI/6+.3f*D.Time,F=FMath::Min(1.f,D.Time-Flash),R=50+207*F;
            Gem(D,CX+R*FMath::Cos(T),CY+R*FMath::Sin(T),13-9*F,J%2?Teal:Violet,1-F);
        }
        Scoreboard(D,TEXT("현재 방"),TEXT("남은 회전"));
        D.Txt(1084,280,Next?(DoubleLight?TEXT("두 곳 모두 혼합!   +500점"):TEXT("모두 점등!")):MixOffer?TEXT("통과!   혼합 보너스에 도전할까요?"):Round==2&&Wants?TEXT("이제 작은 보석도 밝혀 보세요."):TEXT("두 빛을 가운데 보석으로"),26,Next||MixOffer?Teal:Snow);
        if(Wants){
            D.Txt(1084,320,Round==2?TEXT("삼각 프리즘은 직진과 반사를 동시에!"):TEXT("작은 보석에 두 색을 모으면 +500점과 별"),22,Fade);
        }else if(Round==2)D.Txt(1084,320,TEXT("거울에 커서를 두면 함께 돌 칸이 보여요."),22,Fade);
        for(int I=0;I<2;++I){
            float V=376+I*54;
            uint32 C=I?Aqua:Sun;
            D.Rect(1084,V-9,476,49,Rays[I].Hit?C:0x1B3148,.96f);
            D.Disc(1121,V+19,15,0x0C1C35);
            Gem(D,1121,V+19,11,C);
            uint32 Ink=Rays[I].Hit?0x0E1E32:Snow;
            D.Txt(1150,V+5,I?TEXT("푸른빛"):TEXT("호박빛"),26,Ink);
            D.Txt(1537,V+5,Rays[I].Hit?TEXT("연결"):TEXT("미연결"),25,Ink,1);
        }
        const int HoverCode=Hot>=0?Chain[Hot]:0;
        if(Round>=2){
            if(Wants){
                D.Txt(1084,481,FString::Printf(TEXT("%s 작은 보석   %s"),*Label(SideTarget),Wants==1?TEXT("호박빛"):Wants==2?TEXT("푸른빛"):TEXT("한 색 이상")),23,Wants==1?Sun:Wants==2?Aqua:Snow);
                D.Txt(1558,481,LitSide?(DoubleLight?TEXT("두 색"):TEXT("연결")):TEXT("미연결"),23,LitSide?Teal:Fade,1);
            }else D.Txt(1084,481,TEXT("두 빛을 모으면 프리즘이 열려요."),23,Gold);
            D.Txt(1084,528,HoverCode?TEXT("함께 도는 거울"):TEXT("같은 색끼리 연동"),23,Snow);
            for(int I=1;I<=3;I++){
                float A=1348.f+I*57;
                const uint32 Tint=HoverCode?GearInk(HoverCode):Violet;
                const bool Lit=!HoverCode||FMath::Abs((HoverCode-1)%3+1-I)<=1;
                if(I!=1)D.Line(A-42,542,A-15,542,Tint,4);
                D.Disc(A,542,20,Lit?Tint:0x394F67);
                D.Txt(A,529,FString::FromInt(I),25,0x091626,.5f);
            }
            D.Txt(1084,574,TEXT("1·3은 옆의 2도, 2는 셋 다 회전"),24,Snow);
        }else{
            D.Txt(1084,516,TEXT("빛이 닿은 거울을 눌러 돌려 보세요."),23,Snow);
            D.Txt(1084,563,TEXT("회전 기회는 세 방에서 함께 씁니다."),23,Fade);
        }
        if(MixOffer)D.Txt(1084,668,TEXT("거울 하나 선택   ·   실패해도 통과 유지"),23,Gold);
        else if(!Next&&!UndoSpent&&UndoCell>=0)D.Button(1084,655,476,63,TEXT("Z   한 수 되돌리기   ·   방마다 한 번"),Reserve==0);
        else D.Txt(1084,668,FString::Printf(TEXT("이 방에서 회전 %d회    ·    통과 %d / 3"),Used,Round-(Next?0:1)),24,Teal);
        if(MixOffer)D.Button(1084,738,476,72,TEXT("Space   현재 점수로 마치기"),true);
        else if(!Next&&Reserve>=D.HintCost){
            D.Button(1084,738,476,72,FString::Printf(TEXT("F   거울 하나 자동 조정    −%d회"),D.HintCost));
        }else D.Txt(1084,710,Next?(Round==3?TEXT("모든 보석 점등 완료"):TEXT("다음 방 준비 중")):(Reserve>0?TEXT("남은 회전은 직접 사용하세요."):TEXT("남은 회전이 부족합니다.")),26,Gold);
        D.Tip=MixOffer?TEXT("거울 한 번으로 작은 보석에 두 색 모으기   ·   성공하면 회전 1회를 쓰고 혼합 별을 받아요."):
            FString::Printf(TEXT("클릭 또는 방향키 + Enter   회전      Z   한 수 되돌리기      F   자동 조정 −%d회      회전 4회 이상 남기거나 두 곳 혼합 시 별"),D.HintCost);
    }
};
