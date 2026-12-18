// Interactive exhibits 05 and 06. All distances, timing and rain depths for
// the textbook presets follow Works/{dispatch,garden}/project.py.
// No picture sequence: the clock, route, geometry and water state drive the scene.
struct FPlans
{
    // Exhibit 05. Index 0 is the depot, 1=P, 2=S, 3=M.
    int32 Stop[4] = {0,0,0,0}, Chosen=0;
    int32 At[4]={}, Ready[4]={}, Depart[6]={}, Arrive[6]={};
    int32 Extra=0, Phase=0, Previous=-1, BestCount=0, BestPeople=0, LastStop=0;
    float Clock=0, Rejected=0, Celebrate=-10;
    bool Drawing=false, Rushing=false, FirstRoute=true;

    static FString Stamp(int32 T)
    {
        return FString::Printf(TEXT("%02d:%02d"),9+T/60,T%60);
    }
    static float F01(float V) { return FMath::Clamp(V,0.f,1.f); }
    void Ribbons(FDesk& D) const
    {
        // Short finish animation stays clear of the control panel.
        const float Age=D.Time-Celebrate;
        if(Age<0||Age>2.1f) return;
        constexpr uint32 Confetti[]={0xFFE168,0xF47A55,0x3777DE,0xFFFFFF,0x09AA78};
        for(int32 I=0;I<58;I++)
        {
            float X=25+(I*97)%984+FMath::Sin(I+4*Age)*14;
            float Y=98+Age*(135+(I*157)%178);
            float Drift=FMath::Cos(7*Age+I);
            D.Line(X,Y,X+Drift*7,Y+6,Confetti[I%5],4,F01(2.1f-Age));
        }
    }
    static int32 Drive(int32 A,int32 B)
    {
        static constexpr int32 Minutes[4][4]={
            {0,12,10,18},{12,0,18,0},{10,18,0,10},{18,0,10,0}
        };
        return Minutes[A][B];
    }
    static void Tree(FDesk& D,float X,float Y,float Z,int32 Kind)
    {
        D.Line(X,Y,X+Z*.47f,Y+Z*.13f,0x356C58,Z*.38f,.26f);
        D.Rect(X-Z*.063f,Y-Z*.53f,Z*.126f,Z*.54f,0x6C5344);
        if(Kind%4==0)
        {
            D.Poly({{X-Z*.41f,Y-Z*.23f},{X,Y-Z*1.43f},{X+Z*.41f,Y-Z*.23f}},0x23645D);
            D.Poly({{X-Z*.41f,Y-Z*.23f},{X,Y-Z*1.43f},{X,Y-Z*.23f}},0x399475);
        }
        else
        {
            D.Disc(X,Y-Z*.67f,Z*.49f,Kind%4==1?0xCB763D:0x28795A);
            D.Disc(X-Z*.07f,Y-Z*.75f,Z*.44f,Kind%4==1?0xF6BE59:0x58AA68);
            D.Disc(X-Z*.18f,Y-Z*.88f,Z*.20f,Kind%4==1?0xFFD688:0x85C474);
        }
    }
    static void House(FDesk& D,float X,float Y,float S,uint32 Roof,int32 Floors)
    {
        // Sunlit wall, side street and folded roof.
        float H=(.41f*Floors+.16f)*S, Top=Y-H, Side=X+.6f*S;
        D.Poly({{X-S*.8f,Y},{X+S*.68f,Y},{X+S*1.26f,Y-.33f*S},{X-S*.26f,Y-.33f*S}},0x527765,.45f);
        D.Rect(X-S*.75f,Top,S*1.35f,H,0xFFF3D9);
        D.Poly({{Side,Y},{Side+.36f*S,Y-.24f*S},{Side+.36f*S,Top-.24f*S},{Side,Top}},0xCEAD93);
        D.Poly({{Side,Top},{Side+.36f*S,Top-.24f*S},{Side+.18f*S,Top-.54f*S}},0xDDBFA1);
        for(int32 J=0;J<Floors;J++)
        {
            float Row=Y-(.38f+.41f*J)*S;
            for(int32 I=0;I<4;I++)
            {
                float Left=X+(-.63f+.30f*I)*S;
                D.Rect(Left,Row,S*.16f,S*.22f,0x315063);
                D.Rect(Left,Row,S*.16f,S*.06f,0x82AFBA);
            }
            D.Rect(Side+.12f*S,Row-.11f*S,S*.12f,S*.2f,0x615F61);
        }
        D.Poly({{X-.82f*S,Top+.03f*S},{X+.63f*S,Top+.03f*S},{X+.79f*S,Top-.57f*S},{X-.65f*S,Top-.57f*S}},Roof);
        D.Line(X-.66f*S,Top-.57f*S,X+.79f*S,Top-.57f*S,0xF9E4BA,2);
        D.Rect(X-.42f*S,Top-.73f*S,S*.17f,S*.35f,0x975C43);
        D.Rect(X-.46f*S,Top-.74f*S,S*.25f,S*.07f,0xFFC787);
    }
    void City(FDesk& D) const
    {
        D.Rect(0,84,1056,746,0x77BFBC);
        for(int32 I=0;I<85;I++)
        {
            float X=FMath::Fmod(61.f*I+FMath::Fmod(D.Time,1800.f)*6,1022.f),Y=98.f+(I*37)%725;
            D.Line(X,Y,X+12+I%17,Y,0xC8E8CF,2,.57f);
        }
        auto Island=[&D](float Shift,uint32 C)
        {
            D.Poly({{0,123+Shift},{676,99+Shift},{935,190+Shift},{1056,314+Shift},{1056,549+Shift},
                    {790,764+Shift},{343,788+Shift},{0,600+Shift}},C);
        };
        Island(11,0x568D89); Island(6,0xF6DFB2); Island(0,0xAFD59B);
        D.Poly({{0,125},{208,118},{328,277},{266,376},{0,335}},0x8CC088);
        D.Poly({{642,301},{785,221},{1042,313},{989,380},{743,370}},0x95C282);
        D.Poly({{36,479},{235,482},{390,643},{261,706},{82,621}},0x94C381);
        D.Poly({{832,489},{1042,472},{1007,583},{800,702},{702,613}},0x92BF86);
        // Boulevard blocks, row houses, orchards.
        for(int32 I=0;I<4;I++)
        {
            D.Line(42+I*73,154,144+I*73,302,0xECDCB1,7);
            D.Line(10,195+I*46,335,176+I*33,0xECDCB1,7);
        }
        D.Line(642,130,988,347,0xF2E2C1,8);
        D.Line(960,351,1018,394,0xF2E2C1,8);
        D.Line(660,736,1021,495,0xF2E2C1,9);
        D.Line(215,544,370,742,0xF2E2C1,8);
        D.Line(188,616,259,552,0xF2E2C1,6);
        constexpr uint32 Colors[]={0xCD6548,0x3C6E79,0xC08346,0x557581};
        for(int32 J=0;J<3;J++)
        {
            for(int32 I=0;I<3;I++)
            {
                House(D,109+I*74+J*28,186+J*46-I*5,22,Colors[(I+J)%4],1+(I+J)%2);
            }
        }
        for(int32 I=0;I<5;I++)
        {
            House(D,674+I*60,202+I*38,25,Colors[I%4],1+I%2);
            House(D,739+I*56,668-I*37,26,Colors[(I+1)%4],2-I%2);
        }
        for(int32 I=0;I<16;I++)
        {
            Tree(D,28+(I*59)%210,288+I*5,22+(I*13)%15,I);
            Tree(D,141+(I*59)%115,534+I*6,24+(I*13)%14,I+2);
            Tree(D,631+(I*43)%239,242+I*8,19+(I*13)%12,I+1);
            Tree(D,794+(I*59)%93,628+I*4,15+(I*7)%14,I+3);
        }
        for(int32 I=0;I<8;I++)
        {
            Tree(D,439+I*35,372+I%2*10,22+I%4*5,I*3);
            Tree(D,396+I*27,516+I%3*15,23+I%3*5,I);
        }
        // Ferry terminal and a sailing boat.
        D.Line(159,657,101,745,0x916A52,21);
        D.Line(159,657,101,745,0xD9A975,15);
        for(int32 I=0;I<8;I++) D.Line(150-7*I,660+11*I,165-7*I,670+11*I,0x997054,2);
        float Hull=854+FMath::Sin(D.Time*.28f)*56.f;
        float Y=777+FMath::Sin(D.Time*1.6f)*3.f;
        D.Line(Hull-25,Y+9,Hull+28,Y+9,0xE1F3DE,3);
        D.Poly({{Hull-26,Y},{Hull+27,Y},{Hull+18,Y+8},{Hull-14,Y+8}},0x1A5067);
        D.Line(Hull,Y,Hull,Y-47,0x2F545F,2);
        D.Poly({{Hull-3,Y-43},{Hull-24,Y-4},{Hull-3,Y-4}},0xFFF6D7);
        D.Poly({{Hull+3,Y-36},{Hull+22,Y-4},{Hull+3,Y-4}},0xDB6342);
    }
    void Dispatch(FDesk& D)
    {
        if(FirstRoute){ Extra=D.ExtraMinute?1:0; FirstRoute=false; }
        constexpr float X[]={177,467,851,545},Y[]={430,236,430,665};
        constexpr int32 Open[]={0,12,20,26},Deadline[]={0,25,42,34},Seats[]={0,16,8,24};
        const int32 Setup[]={0,4,3+Extra,5};
        const TCHAR* Names[]={TEXT("창고"),TEXT("인쇄소"),TEXT("서가"),TEXT("광장")};
        const TCHAR* Tags[]={TEXT("D"),TEXT("P"),TEXT("S"),TEXT("M")};
        constexpr uint32 Navy=0x112838, Mint=0x66E4C7, Snow=0xFAF7EE, Pale=0xADC6D1, Gold=0xFFD274;
        D.Rect(1056,84,544,746,Navy);
        const bool Edit=Phase!=1;
        const bool Toggle=Edit&&D.Button(1088,624,225,58,FString::Printf(TEXT("T   서가 설치 %d분"),3+Extra),Extra!=0);
        const bool Clear=Edit&&D.Button(1324,624,244,58,TEXT("경로 지우기"));
        const bool Start=D.Button(1088,697,480,68,Phase==1?(Rushing?TEXT("Space   보통 속도"):TEXT("Space   빠르게 보기")):
            (Phase==2?TEXT("Space   같은 경로 재출발"):TEXT("Space   배달 출발")),Chosen==2);
        if(Edit)
        {
            if(Rejected>0) Rejected=FMath::Max(0.f,Rejected-D.Dt);
            if(Toggle||D.Hit(EKeys::T)){Extra=1-Extra;Clock=0;Phase=0;D.Tone(4);}
            int32 Hover=-1;
            for(int32 I=0;I<4;I++)
            {
                if(FMath::Square(D.X-X[I])+FMath::Square(D.Y-Y[I])<50*50 ||
                    (FMath::Abs(D.X-X[I])<86 && D.Y>Y[I]+47 && D.Y<Y[I]+92)) Hover=I;
            }
            if(D.Press) Drawing=Hover>=0;
            if(Clear||(D.Press&&Hover==0)){Chosen=0;Phase=0;Clock=0;Rejected=0;D.Tone(1);}
            int32 Pick=Drawing&&(D.Down||D.Press||D.Release)?Hover:-1;
            if(D.Hit(EKeys::One)) Pick=1;
            if(D.Hit(EKeys::Two)) Pick=2;
            if(D.Hit(EKeys::Three)) Pick=3;
            if(Pick>0)
            {
                if(Chosen==2&&(D.Press||!Drawing)) Chosen=0;
                if(Chosen==0)
                {
                    Stop[1]=Pick; Chosen=1; Phase=0; Clock=0; Rejected=0; D.Tone(2);
                }
                else if(Chosen==1&&Stop[1]!=Pick)
                {
                    if(Stop[1]+Pick==4)
                    {
                        if(Rejected<=0)
                        {
                            UE_LOG(LogTemp,Display,TEXT("LIVE|dispatch|rejected=4"));
                            D.Tone(0);
                        }
                        Rejected=2;
                    }
                    else
                    {
                        Stop[2]=Pick;Stop[3]=6-Pick-Stop[1];Chosen=2;Rejected=0;D.Tone(5);
                        UE_LOG(LogTemp,Display,TEXT("LIVE|dispatch|route=%s%s"),Tags[Stop[1]],Tags[Stop[2]]);
                    }
                }
            }
            if(D.Release||!D.Down) Drawing=false;
        }
        int32 Order[6]={0,Stop[1],Stop[2],0,Stop[3],0};
        if(D.Hit(EKeys::SpaceBar)||Start)
        {
            if(Phase==1) Rushing=!Rushing;
            else if(Chosen==2)
            {
                int32 T=5;
                for(int32 I=1;I<=5;I++)
                {
                    int32 N=Order[I];
                    Depart[I]=T;
                    T+=Drive(Order[I-1],N);
                    Arrive[I]=T;
                    if(N>0)
                    {
                        At[N]=T;
                        T=FMath::Max(T,Open[N])+Setup[N];
                        Ready[N]=T;
                    }
                    if(I==3) T+=4;
                }
                Clock=0;Phase=1;LastStop=0;Rushing=false;D.Tone(3);
            }
            else {Rejected=-1;D.Tone(0);}
        }
        float TX=X[0],TY=Y[0],Facing=1.f;
        int32 People=0, Groups=0;
        FString Status=TEXT("첫 운행에서 들를 두 곳을 골라요.");
        if(Rejected<0) Status=TEXT("출발 전 두 곳을 먼저 골라주세요.");
        else if(Rejected>0) Status=TEXT("4칸은 실리지 않아요. 서가를 골라요.");
        else if(Chosen==1) Status=TEXT("다음 목적지까지 경로를 이으세요.");
        else if(Chosen==2) Status=FString::Printf(TEXT("두 번째 운행은 %s에 갑니다."),Names[Stop[3]]);
        if(Phase!=0)
        {
            Clock=FMath::Min(Clock+D.Dt*(Rushing?35.f:8.f),float(Arrive[5]));
            for(int32 I=1;I<=3;I++) if(Ready[I]<=Clock&&Ready[I]<=Deadline[I]){People+=Seats[I];Groups++;}
            Status=TEXT("첫 운행 준비 · 창고에서 3칸 적재 중");
            for(int32 I=1;I<=5;I++)
            {
                int32 N=Order[I],A=Order[I-1];
                if(Clock<Depart[I]) break;
                const float F=F01((Clock-Depart[I])/(Arrive[I]-Depart[I]));
                TX=FMath::Lerp(X[A],X[N],F);TY=FMath::Lerp(Y[A],Y[N],F);
                Facing=X[N]>X[A]?1.f:-1.f;
                if(Clock<Arrive[I]) Status=FString::Printf(TEXT("%s에서 %s까지 이동 중"),Names[A],Names[N]);
                else
                {
                    if(I>LastStop){D.Tone(N==0?2:5); LastStop=I;}
                    if(!N) Status=TEXT("창고 복귀 · 같은 차에 2칸 적재 중");
                    else Status=FString::Printf(TEXT("%s   %s"),Names[N],Clock<Open[N]?TEXT("담당자 도착 대기"):TEXT("전시 설치 중"));
                }
            }
            if(Clock>=Arrive[5])
            {
                if(Phase==1)
                {
                    UE_LOG(LogTemp,Display,TEXT("LIVE|dispatch|seats=%d|groups=%d|finish=%d"),People,Groups,Arrive[5]);
                    Previous=People;
                    BestPeople=FMath::Max(BestPeople,People);BestCount=FMath::Max(BestCount,Groups);
                    Phase=2; D.Tone(People==24?7:3);
                    if(People==24&&(Extra||Groups==2)) Celebrate=D.Time;
                }
                if(Groups==2) Status=TEXT("두 단체 모두 정시! 24명을 만났어요.");
                else if(Extra&&People==24) Status=TEXT("시간이 늘어도 24명을 만났어요!");
                else Status=TEXT("첫 운행 순서를 바꾸고 다시 도전해요.");
            }
        }
        City(D);
        int32 A1[]={0,0,0,1,2},A2[]={1,2,3,2,3};
        for(int32 I=0;I<5;I++)
        {
            int32 A=A1[I],B=A2[I];
            D.Line(X[A],Y[A],X[B],Y[B],0xEFF1CF,42);
            D.Line(X[A],Y[A],X[B],Y[B],0x607D80,32);
            for(int32 J=1;J<16;J++)
            {
                const float T=J/16.f;
                D.Line(FMath::Lerp(X[A],X[B],T),FMath::Lerp(Y[A],Y[B],T),
                    FMath::Lerp(X[A],X[B],T+.025f),FMath::Lerp(Y[A],Y[B],T+.025f),0xE8F3DE,2.5f);
            }
        }
        auto Trace=[&D](float AX,float AY,float BX,float BY,uint32 C)
        {
            D.Line(AX,AY,BX,BY,0x1C4953,16);D.Line(AX,AY,BX,BY,C,10);
            for(float T:{.25f,.75f})
            {
                float M=FMath::Lerp(AX,BX,T), N=FMath::Lerp(AY,BY,T);
                const float Len=FMath::Max(1.f,FMath::Sqrt((BX-AX)*(BX-AX)+(BY-AY)*(BY-AY)));
                float U=(BX-AX)/Len,V=(BY-AY)/Len;
                D.Poly({{M+12*U,N+12*V},{M-6*U+9*V,N-6*V-9*U},{M-6*U-9*V,N-6*V+9*U}},C);
            }
        };
        if(Drawing&&Chosen<2&&D.X<1050&&D.Y>100&&D.Y<805)
            D.Line(X[Stop[Chosen]],Y[Stop[Chosen]],D.X,D.Y,0xE96234,5);
        for(int32 I=1;I<=Chosen;I++)
            Trace(X[Order[I-1]],Y[Order[I-1]],X[Order[I]],Y[Order[I]],0xFFB94C);
        if(Phase==1&&Clock>=Depart[4]) Trace(X[0],Y[0],X[Stop[3]],Y[Stop[3]],Mint);
        for(int32 I=0;I<5;I++)
        {
            int32 A=A1[I],B=A2[I]; float M=(X[A]+X[B])*.5f, N=(Y[A]+Y[B])*.5f;
            D.Rect(M-34,N-16,68,32,0xFFF7D9);
            D.Txt(M,N-13,FString::Printf(TEXT("%d분"),Drive(A,B)),21,Navy,.5f);
        }
        for(int32 I=0;I<=3;I++)
        {
            float U=X[I],V=Y[I];
            bool First=Chosen>=1&&Stop[1]==I,Second=Chosen==2&&Stop[2]==I;
            bool Selected=First||Second, Active=Phase!=1&&FMath::Square(D.X-U)+FMath::Square(D.Y-V)<2500;
            D.Disc(U,V+6,46,0x375955,.47f);
            D.Disc(U,V,Active?52:46,Selected?Gold:Snow);
            D.Disc(U,V,39,Selected?0x975021:Navy);
            D.Txt(U,V-27,Tags[I],42,Snow,.5f);
            D.Rect(U-87,V+50,174,38,Navy);
            D.Txt(U,V+54,I==0?FString(TEXT("창고  ·  3칸")):
                FString::Printf(TEXT("%s  ·  %d칸"),Names[I],I==2?1:2),22,Snow,.5f);
            if(Selected)
            {
                D.Disc(U+35,V-32,19,Gold);
                D.Txt(U+35,V-46,First?TEXT("1"):TEXT("2"),22,Navy,.5f);
            }
        }
        // Moving service truck, cargo and white cab.
        if(Phase==1)
        {
            D.Rect(1072,608,508,82,Navy);
            D.Txt(1088,618,Clock<Arrive[3]?TEXT("첫 운행   ·   두 전시장 순회"):TEXT("두 번째 운행   ·   한 곳 방문"),22,Pale);
            D.Rect(1088,660,480,7,0x395363);
            D.Rect(1088,660,480*Clock/Arrive[5],7,Mint);
            D.Disc(TX,TY,37,Navy,.84f);
            D.Rect(TX+(Facing>0?-26: -7),TY-17,33,26,Gold);
            D.Rect(TX+(Facing>0?7:-27),TY-10,20,19,Snow);
            D.Rect(TX+(Facing>0?13:-24),TY-7,11,8,0x258792);
            for(float W:{-16.f,16.f})
            {
                D.Disc(TX+W,TY+10,7,0x102231);
                D.Disc(TX+W,TY+10,3,Snow);
            }
            D.Line(TX-22*Facing,TY-10,TX+2*Facing,TY-10,Snow,4);
        }
        if(Phase==2) Ribbons(D);
        D.Rect(24,106,184,42,Navy);
        D.Txt(116,113,TEXT("D    /    배차 지도"),21,Mint,.5f);
        D.Rect(24,758,336,48,Navy);
        D.Txt(42,768,Extra?TEXT("목표   설치 4분에도 24명"):TEXT("목표   정시 2단체  ·  24명"),22,Snow);
        D.Txt(1088,111,Phase==2?TEXT("운행 완료"):Phase==1?TEXT("운행 중"):TEXT("출발 준비"),26,Mint);
        D.Txt(1566,98,Stamp(int32(Clock)),46,Snow,1);
        D.Txt(1088,170,Status,24,Rejected>0?Gold:Snow);
        D.Line(1088,215,1568,215,0x3F5661);
        for(int32 I=1;I<=3;I++)
        {
            float Row=235+(I-1)*83;
            bool Done=Phase!=0&&Clock>=Ready[I];
            D.Txt(1088,Row,FString::Printf(TEXT("%s   %s"),Tags[I],Names[I]),25,Snow);
            D.Txt(1088,Row+34,FString::Printf(TEXT("%s 시작   ·   %d명"),*Stamp(Deadline[I]),Seats[I]),20,Pale);
            if(Done)
            {
                int32 Late=Ready[I]-Deadline[I];
                D.Txt(1566,Row,FString::Printf(TEXT("%s 설치"),*Stamp(Ready[I])),24,Snow,1);
                D.Txt(1566,Row+33,Late>0?FString::Printf(TEXT("%d분 지연"),Late):FString(TEXT("정시 설치")),20,Late>0?Gold:Mint,1);
            }
            else D.Txt(1566,Row+14,FString::Printf(TEXT("설치 %d분"),Setup[I]),22,Pale,1);
        }
        D.Line(1088,484,1568,484,0x3F5661);
        D.Txt(1088,505,FString::Printf(TEXT("%d명   /   %d단체"),People,Groups),34,Mint);
        if(Chosen==2)
            D.Txt(1568,511,FString::Printf(TEXT("D → %s → %s → D"),Tags[Stop[1]],Tags[Stop[2]]),24,Snow,1);
        D.Txt(1088,563,Previous<0?TEXT("창고 적재 시간은 2분에 칸 수를 더해요."):
            FString::Printf(TEXT("최다 관객 %d명    ·    최다 정시 %d단체"),BestPeople,BestCount),21,Pale);
        D.Txt(1088,783,Phase==1?TEXT("운행 중에는 경로와 설치 시간을 유지합니다."):TEXT("지도에서 새 경로를 그리면 다시 준비합니다."),20,Pale);
        D.Tip=TEXT("목적지 두 곳을 클릭하거나 경로를 그리세요.   1 인쇄소   2 서가   3 광장   T 설치 시간   Space 출발");
    }

    // Exhibit 06. Rows are 1 m squares, west two columns are the collector.
    // Freehand extension: interpolate the two textbook storage capacities by
    // planted area; one budget point buys up to 10 extra planted squares.
    bool Planted[100]={}, WetPaving=false, Front=false, Initial=false, Center=false;
    int32 Design=0, Trial=0, LastTrial=-1, LastOverflow=-1, Step=0, Overflow=0, Flow=0, Soil=0, Stock=0;
    bool Stroke=false, Ink=false;
    int32 LastTile=-1;
    float Seconds=0, Shade=0, Birth[100]={}, FlowDraw=0;
    static int32 Capacity(int32 Area)
    {
        if(Area<=10) return 18*Area;
        return 180+(220*(Area-10)+7)/15;
    }
    static int32 Cost(int32 Area,bool Paved)
    {
        return (Paved?3:1)+(Area>0?1+(Area+9)/10:0);
    }
    void Preset(bool Middle)
    {
        Center=Middle;
        Design=Middle?1:0;
        for(int32 J=0;J<10;J++)
            for(int32 I=0;I<10;I++)
            {
                Planted[J*10+I]=(Middle?(I>=3&&I<=7):I>=8)&&J>=2&&J<=6;
                Birth[J*10+I]=-5;
            }
        Initial=true;
    }
    void Dry()
    {
        Trial=0;Step=0;Overflow=0;Flow=0;Soil=0;Stock=0;Seconds=0;FlowDraw=0;Stroke=false;
    }
    void TickWater(int32 Rain,int32 Max)
    {
        // The old stock is released before this interval's rain enters.
        int32 Released=FMath::Min(Stock,60);
        int32 Absorbed=FMath::Min(Rain,WetPaving?90:0);
        int32 Captured=FMath::Min(Max-Stock+Released,Rain-Absorbed);
        int32 Spill=Rain-Absorbed-Captured;
        Stock+=Captured-Released;
        Overflow+=Spill;Flow+=Spill+Released;Soil+=Absorbed;
    }
    static void Diamond(FDesk& D,float X,float Y,float W,float H,uint32 Color,float Alpha=1)
    {
        D.Poly({{X-W,Y},{X,Y-H},{X+W,Y},{X,Y+H}},Color,Alpha);
    }
    static void Cloud(FDesk& D,float X,float Y,float S,uint32 C)
    {
        D.Disc(X-39*S,Y,22*S,C);D.Disc(X-7*S,Y-13*S,35*S,C);
        D.Disc(X+27*S,Y-4*S,26*S,C);D.Disc(X+48*S,Y+5*S,17*S,C);
        D.Rect(X-39*S,Y,87*S,22*S,C);
    }
    static void Shrub(FDesk& D,float X,float Y,float Scale,int32 K)
    {
        // Several species share the same one-cell water model.
        float Lean=FMath::Sin(2.1f*D.Time+K)*Scale*2;
        auto Floret=[&](float FX,float FY,uint32 C)
        {
            D.Disc(FX,FY,4*Scale,C);D.Disc(FX,FY,1.6f*Scale,0xFCB94B);
        };
        if((K%7)==0)
        {
            D.Line(X,Y+1,X+Lean,Y-28*Scale,0x61492E,4*Scale);
            D.Disc(X+Lean,Y-30*Scale,19*Scale,0x17655E);
            D.Disc(X+Lean-4*Scale,Y-35*Scale,16*Scale,0x31995F);
            D.Disc(X+Lean-8*Scale,Y-41*Scale,8*Scale,0x77BF61);
            D.Disc(X+Lean+4*Scale,Y-43*Scale,5*Scale,0x62B55D);
        }
        else if((K%5)==0)
        {
            for(int32 I=-1;I<=1;I++)
            {
                float U=X+I*8*Scale,V=Y-(25-(I*I)*7)*Scale;
                D.Line(U,Y,U+Lean,V,0x226D55,2*Scale);
                D.Poly({{U,Y-5*Scale},{U-8*Scale,Y-18*Scale},{U+Lean,Y-10*Scale}},0x80C64D);
                D.Line(U+Lean,V,U+Lean,V-8*Scale,0xAA5B39,4*Scale);
            }
        }
        else
        {
            for(int32 I=-1;I<=1;I++)
            {
                float U=X+11*I*Scale+Lean,V=Y-(14-7*I*I)*Scale;
                D.Disc(U,V,11*Scale,0x197760);
                D.Disc(U-1*Scale,V-3*Scale,9*Scale,K%3==0?0x7DBE3B:0x46B76A);
                if((K+I)%2==0) Floret(U-3*Scale,V-6*Scale,K%2==0?0xFAEEDA:0xFF8872);
            }
        }
    }
    void Garden(FDesk& D)
    {
        constexpr uint32 Navy=0x112838, Mint=0x66E4C7, Snow=0xFAF7EE, Pale=0xB9D2D9, Gold=0xFFD274;
        constexpr float CX=520, Top=242, W=43,H=21;
        constexpr int32 Pattern[2][4]={{3,3,3,3},{7,4,1,0}};
        if(!Initial){Preset(false); Front=D.StormFront;}
        D.Rect(1056,84,544,746,Navy);
        const bool Layout=Trial!=1&&D.Button(1088,530,224,57,TEXT("B   배치 전환"));
        const bool Pave=Trial!=1&&D.Button(1324,530,244,57,WetPaving?TEXT("P   투수 포장"):TEXT("P   일반 포장"),WetPaving);
        const bool Storm=Trial!=1&&D.Button(1088,598,224,57,Front?TEXT("T   앞집중 비"):TEXT("T   고른 비"),Front);
        const bool Empty=Trial!=1&&D.Button(1324,598,244,57,TEXT("모두 뽑기"));
        const bool Test=D.Button(1088,670,480,67,Trial==1?TEXT("Space   시험 중단"):TEXT("Space   비 내리기"),Trial!=1);
        float Xf=((D.Y-Top)/H+(D.X-CX)/W)*.5f,Yf=((D.Y-Top)/H-(D.X-CX)/W)*.5f;
        int32 I0=FMath::FloorToInt(Xf),J0=FMath::FloorToInt(Yf);
        int32 Tile=I0>=0&&I0<10&&J0>=0&&J0<10?J0*10+I0:-1;
        if(Trial!=1)
        {
            if(Layout||D.Hit(EKeys::B)){Dry();Preset(!Center);D.Tone(2);}
            if(Pave||D.Hit(EKeys::P)||(D.Press&&Tile>=0&&I0<2)){Dry();WetPaving=!WetPaving;D.Tone(3);}
            if(Storm||D.Hit(EKeys::T)){Dry();Front=!Front;D.Tone(4);}
            if(Empty){Dry();Design=2;for(bool& Plant:Planted) Plant=false;D.Tone(1);}
            if(D.Press&&Tile>=0&&I0>=2)
            {
                Dry(); Stroke=true; Ink=!Planted[Tile]; LastTile=-1; Design=2;
            }
            if(Stroke&&Tile>=0&&I0>=2&&Tile!=LastTile)
            {
                // Interpolate a fast brush stroke so no squares are skipped.
                int32 A=LastTile<0?I0:LastTile%10, B=LastTile<0?J0:LastTile/10;
                int32 N=FMath::Max(1,FMath::Max(FMath::Abs(A-I0),FMath::Abs(B-J0)));
                for(int32 K=1;K<=N;K++)
                {
                    int32 Z=10*FMath::RoundToInt(B+(J0-B)*float(K)/N)+FMath::RoundToInt(A+(I0-A)*float(K)/N);
                    if(Planted[Z]!=Ink){Planted[Z]=Ink;Birth[Z]=D.Time;}
                }
                LastTile=Tile; D.Tone(Ink?2+(I0+J0)%5:1);
            }
            if(D.Release||!D.Down) Stroke=false;
        }
        int32 Area=0;
        for(bool Plant:Planted) if(Plant) Area++;
        int32 Budget=Cost(Area,WetPaving),MaxLitres=Capacity(Area);
        // Front-loaded rain peaks before the first drain can release any water.
        const int32 Target=Front?680:500;
        if(Test||D.Hit(EKeys::SpaceBar))
        {
            bool Start=Trial!=1; Dry();
            if(Start)
            {
                UE_LOG(LogTemp,Display,TEXT("LIVE|garden|area=%d|capacity=%d|paved=%d|front=%d"),
                    Area,MaxLitres,int32(WetPaving),int32(Front));
                Trial=1;D.Tone(5);
            }
            else D.Tone(1);
        }
        if(Trial==1)
        {
            Seconds=FMath::Min(Seconds+D.Dt,12.f);
            while(Step<4&&Seconds>=(Step+1)*3.f)
            {
                TickWater(Pattern[Front?1:0][Step]*100,MaxLitres); Step++;
                D.Tone(2+Step);
            }
            if(Step==4)
            {
                UE_LOG(LogTemp,Display,TEXT("LIVE|garden|spill=%d|out=%d|stock=%d"),Overflow,Flow,Stock);
                Trial=2;LastOverflow=LastTrial;LastTrial=Overflow;
                if(Budget<=5&&Area<=20&&Overflow<=Target) Celebrate=D.Time;
            }
        }
        if(Trial==1)
        {
            D.Rect(1072,521,508,140,Navy);
            for(int32 I=0;I<4;I++)
            {
                float X=1088+122*I, Height=Pattern[Front?1:0][I]*11.f+2;
                D.Rect(X,607-Height,110,Height,I==Step?Mint:I<Step?0x598E9C:0x385467);
                D.Txt(X+55,617,FString::Printf(TEXT("%d분"),(I+1)*5),20,I==Step?Mint:Pale,.5f);
            }
        }
        int32 Depth=Trial==1?Pattern[Front?1:0][Step]:0;
        Shade=FMath::FInterpTo(Shade,Depth>0?1.f:0.f,D.Dt,3.5f);
        FlowDraw=FMath::FInterpTo(FlowDraw,float(Overflow),D.Dt,2.4f);
        // Weather rolls over an axonometric cutaway of the 100 m² plaza.
        D.Rect(0,84,1056,746,0xC3E6E0);
        D.Disc(826,220,70,0xE9F1D2);D.Disc(826,220,51,0xFFE197);
        D.Poly({{0,261},{134,199},{317,227},{486,427},{0,457}},0xA6D5BE);
        D.Poly({{460,441},{708,262},{979,196},{1056,235},{1056,471}},0xAED6C2);
        D.Poly({{0,318},{194,285},{364,331},{451,453},{0,456}},0x93C9AC);
        D.Poly({{527,435},{817,299},{1056,319},{1056,448}},0x93C9AC);
        D.Rect(0,407,1056,423,0xA8D6B7);
        for(int32 I=0;I<16;I++)
        {
            Tree(D,25+I*15,350+I%4*9,21+(I*7)%20,I%2?4:2);
            Tree(D,811+I*14,366+I%5*7,20+(I*13)%21,I%2?4:2);
        }
        for(int32 I=0;I<72;I++)
        {
            float L=8+(I*281)%1020,B=465+(I*41)%345;
            D.Line(L,B,L+3,B-7,0x70B990,2);
            D.Line(L+3,B,L+10,B-3,0x70B990,2);
        }
        D.Rect(0,84,1056,746,0x254A69,.44f*Shade);
        Cloud(D,329+FMath::Sin(D.Time*.31f)*34,184,.86f,Depth?0x8FAFB9:0xF5F8E7);
        Cloud(D,662+FMath::Sin(D.Time*.23f)*46,212,1.15f,Depth?0x96B6C3:0xF5F8E7);
        Cloud(D,880+FMath::Sin(D.Time*.25f)*32,249,.7f,Depth?0x7C99A9:0xF1F5DD);
        Diamond(D,CX+17,Top+10*H+68,10*W+14,10*H+6,0x1B6058,.24f);
        for(int32 I=0;I<2;I++)
        {
            const float Edge=CX+(I?10*W:-10*W);
            for(int32 Layer=0;Layer<3;Layer++)
            {
                uint32 Tones[][2]={{0xB49D6B,0x8B6B51},{0xAD8460,0x865740},{0x725343,0x503E37}};
                float A=Top+10*H+20*Layer,B=Top+20*H+20*Layer;
                D.Poly({{Edge,A},{CX,B},{CX,B+20},{Edge,A+20}},Tones[Layer][I]);
            }
        }
        Diamond(D,CX,Top+10*H,10*W,10*H,0x7D988C);
        for(int32 Row=0;Row<=18;Row++)
        {
            for(int32 I=0;I<10;I++)
            {
                int32 J=Row-I;
                if(J<0||J>=10) continue;
                int32 N=J*10+I;
                float U=CX+(I-J)*W,V=Top+(I+J+1)*H;
                bool Hover=N==Tile&&Trial!=1;
                uint32 Ground=I<2?(WetPaving?0x79ABBA:0xB2C4BA):Planted[N]?0x8CBD66:((I+J)%2?0xF0DFB8:0xE9D6AA);
                Diamond(D,U,V,W-1,H-.75f,Ground);
                if(I<2)
                {
                    if(WetPaving)
                    {
                        for(int32 K=-1;K<=1;K++) D.Disc(U+13*K,V+5*K,2.8f,0x386675);
                    }
                    else D.Line(U-13,V-6,U+13,V+6,0x899C90,2.5f);
                }
                if(Shade>.01f) Diamond(D,U,V,W-1,H-.75f,0x314E6C,Shade*.16f);
                if(Hover)
                {
                    Diamond(D,U,V,W,H,0x104F48);Diamond(D,U,V,W-6,H-3,0xFFED9D);
                }
                // A visual cue for cumulative overflow, not a terrain-depth model.
                const float Gate=(9-I)*50+(9-J)*39+((N*17)%11)*6;
                float Flood=F01((FlowDraw-Gate)/75.f);
                if(Flood>0)
                {
                    Diamond(D,U,V,W,H,0x168DC3,.70f*Flood);
                    const float Wave=7*FMath::Sin(D.Time*2+N);
                    D.Line(U+Wave-10,V,U+Wave+7,V,0xDBFEFA,2,Flood);
                    D.Line(U+Wave-5,V+6,U+Wave+1,V+6,0xDBFEFA,2,Flood);
                }
                if(Planted[N])
                {
                    if(Stock>0) Diamond(D,U,V,W-3,H-2,0x249C9D,.52f*Stock/FMath::Max(1,MaxLitres));
                    Shrub(D,U,V+4,.15f+.85f*F01((D.Time-Birth[N])*4),N*3+J+1);
                }
                else if(Hover&&I>=2) Shrub(D,U,V+3,.65f,5);
            }
        }
        for(int32 I=0;I<Depth*40;I++)
        {
            float Y=FMath::Fmod(I*71+Seconds*(355+I%5*44),501.f)+167;
            float X=FMath::Fmod(I*349+1056-Y*.18f,1028.f)+13;
            D.Line(X,Y,X-3,Y+16,0xE3FAFF,2,.86f);
        }
        bool Pass=Budget<=5&&Area<=20&&Overflow<=Target;
        if(Trial==2) Ribbons(D);
        D.Rect(24,107,315,48,Navy);
        D.Txt(44,117,Design==2?TEXT("자유 설계   /   한 칸 1 m²"):Design==1?TEXT("중앙 정원   /   25 m²"):TEXT("동쪽 띠정원   /   10 m²"),22,Snow);
        D.Rect(24,704,346,53,Navy);
        D.Txt(44,716,FString::Printf(TEXT("정원 %d m²   ·   용량 %d L"),Area,MaxLitres),23,Snow);
        D.Rect(678,704,354,53,Navy);
        D.Txt(855,716,Trial?TEXT("파란 면은 누적 넘침량 연출"):TEXT("왼쪽 두 줄은 포장 전용"),22,Snow,.5f);
        D.Rect(24,766,1008,48,Navy);
        D.Txt(44,776,Trial==1?FString::Printf(TEXT("강우 시험   ·   %d~%d분   /   이번 비 %d mm   /   수치는 5분마다 갱신"),Step*5,Step*5+5,Depth):
            (Trial==2&&Pass?FString::Printf(TEXT("목표 달성!   행사 공간을 지키며 넘침을 %d L 이하로 줄였어요."),Target):
            FString::Printf(TEXT("목표     예산 5점 이하     /     여백 80 m² 이상     /     넘침 %d L 이하"),Target)),22,Mint);
        D.Txt(1088,109,Trial==1?TEXT("강우 시험 중"):Trial==2?TEXT("20분 결과"):TEXT("광장 설계"),31,Snow);
        D.Txt(1568,115,FString::Printf(TEXT("%d분   /   20분"),int32(Seconds*5.f/3.f)),23,Mint,1);
        D.Txt(1088,173,FString::Printf(TEXT("예산   %d점"),Budget),25,Budget<=5?Mint:Gold);
        D.Txt(1568,173,FString::Printf(TEXT("여백   %d m²"),100-Area),25,Area<=20?Mint:Gold,1);
        D.Line(1088,221,1568,221,0x3F5661);
        D.Txt(1088,244,TEXT("누적 넘침"),24,Pale);
        D.Txt(1568,230,FString::Printf(TEXT("%d L"),Overflow),42,Overflow>Target?Gold:Mint,1);
        D.Rect(1088,298,480,9,0x3F5661);
        if(Overflow>0) D.Rect(1088,298,480*F01(FlowDraw/1200.f),9,Overflow>Target?Gold:Mint);
        D.Rect(1086+Target*.4f,293,4,20,Snow);
        D.Txt(1088,330,FString::Printf(TEXT("총유출 %d L    ·    저장 %d L"),Flow,Stock),23,Snow);
        D.Txt(1088,370,FString::Printf(TEXT("침투 %d L    ·    방류 %d L"),Soil,Flow-Overflow),22,Pale);
        D.Line(1088,414,1568,414,0x3F5661);
        D.Txt(1088,434,Front?TEXT("5분마다   7   /   4   /   1   /   0 mm"):TEXT("5분마다   3   /   3   /   3   /   3 mm"),22,Pale);
        int32 Baseline=Trial==2?LastOverflow:LastTrial;
        D.Txt(1088,475,Baseline>=0?FString::Printf(TEXT("직전 시험 넘침   %d L"),Baseline):
            FString(TEXT("두 강우 모두 총 12 mm   ·   1,200 L")),21,Mint);
        D.Txt(1088,765,Trial==1?TEXT("시험을 중단하면 다시 편집할 수 있어요."):
            (Design==2?TEXT("자유 설계는 면적으로 용량을 계산해요."):TEXT("빈칸을 누르면 심고 다시 누르면 뽑아요.")),21,Pale);
        D.Tip=TEXT("드래그로 심기와 지우기   B 정원 배치   P 포장   T 강우 변경   Space 시작과 중단");
    }
};
