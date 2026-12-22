    // The valley is a height field. Each face carries volume proportional
    // to the difference in water surfaces, limited by the upstream volume.
    // All faces read the same snapshot before the next state is committed.
    struct FSoil09
    {
        float Alt=0,Water=0,Depth=0,FlowX=0,FlowY=0,Changed=-10;
        int Job=0;
        bool Rock=false;
    };
    struct FUndo09
    {
        int Cell=0,Job=0;
    };
    FSoil09 Land09[91];
    TArray<FUndo09> Past09;
    int Order09[3]={},Work09=0,Tool09=1,Step09=0,LastTile09=-1;
    float Flood09[3]={},Damage09[3]={-8,-8,-8},Run09=0,Sea09=0,Rain09=0;
    float Delta09=0,TipAt09=-10,Out09[2]={},Ping09=-10,Preview09[3]={};
    int Jam09=-1,Restored09=-1;
    float Clear09=-9;
    bool Announced09=false,Settled09=false;
    bool Seed09=false,Live09=false,Fast09=false,Painting09=false;
    FString Alert09;
    static float X09(int X){return 248.f+92.f*X;}
    static float Y09(int Y){return 249.f+74.f*Y;}
    static int Stream09(int K){return 3+3*K;}
    static int Lane09(int X){return (X==3||X==6||X==9)?X/3-1:-1;}
    static const TCHAR* Bank09(int I){return I==0?TEXT("왼쪽"):I==1?TEXT("가운데"):TEXT("오른쪽");}
    static bool Plot09(int N){return N>=13&&N<78&&N%13>0&&N%13<12;}
    int Wave09()const{return Step09<150?0:Step09<300?1:2;}
    int Limit09(const FDesk& D)const{return D.ExtraWork+(Wave09()==0?6:Wave09()==1?8:9);}
    int Safe09()const{return int(Flood09[0]<8)+int(Flood09[1]<8)+int(Flood09[2]<8);}
    float DikeRise09=0;
    float Bed09(int N)const
    {
        const FSoil09& P=Land09[N];
        if(N==Jam09&&Step09>=210)return P.Alt+1.18f;
        if(P.Job==1)return 2.f+(6-N/13)*.42f-FMath::Abs(N%13-6)*.24f;
        return P.Alt+(P.Job==2?DikeRise09:0.f);
    }
    void Layout09(FDesk& D)
    {
        DikeRise09=D.DikeHeight;
        FRandomStream Rng(D.Seed);
        int First=Rng.RandRange(0,2),Side=Rng.RandRange(0,1);
        Order09[0]=First;Order09[1]=(First+1+Side)%3;Order09[2]=(First+2-Side)%3;
        for(int I=0;I<91;I++){
            const int X=I%13,Y=I/13;
            float Noise=.035f*Rng.RandRange(0,4);
            Land09[I].Alt=(X==0||X==12)?1.f+(6-Y)*.36f:
                4.f+(6-Y)*.47f-FMath::Abs(X-6)*.09f+(Lane09(X)>=0?-.38f:Noise);
        }
        // One outcrop per terrace. A straight trench is never the only option.
        int Ridges[]={1,4,7,10,Side?7:4};
        for(int J=4;J>0;--J)Swap(Ridges[J],Ridges[Rng.RandRange(0,J)]);
        for(int Y=1;Y<=5;Y++){
            int N=13*Y+Ridges[Y-1]+Rng.RandRange(0,1);
            Land09[N].Rock=true;Land09[N].Alt+=2.9f;
        }
        Seed09=true;
        UE_LOG(LogTemp,Display,TEXT("ARCADE|valley|bank=%d,%d,%d"),Order09[0],Order09[1],Order09[2]);
    }
    void Water09(bool Early)
    {
        float Change[91]={};
        for(int I=0;I<3;++I){
            // Each storm boosts a different tributary. The Blueprint shifts
            // half of the later rainfall forward without changing total volume.
            float Feed=.042f;
            if(Live09){
                const float Amount[3][3]={{.071f,0,0},{.025f,.085f,0},{.040f,.040f,.090f}};
                Feed=Step09>=450?0:Amount[Wave09()][I];
                if(Early)Feed*=Step09%150<75?1.5f:.5f;
                Rain09+=Feed;
            }
            Land09[Stream09(Order09[I])].Water+=Feed;
        }
        for(int I=0;I<91;++I){
            auto& A=Land09[I];
            A.FlowX=A.FlowY=0;
            float H=A.Water;
            if(H<.00005f)continue;
            int X=I%13;
            if(X==0||X==12){
                Change[I]-=H;Out09[X==0?0:1]+=H;
                if(Live09)Sea09+=H;
                continue;
            }
            int Neigh[4]={I-1,I+1,I-13,I+13};
            float Flow[4]={};
            float Head=H+Bed09(I),Want=0;
            for(int K=0;K<4;K++){
                int J=Neigh[K];
                if(J<0||J>=91)continue;
                Flow[K]=FMath::Max(0.f,(Head-Bed09(J)-Land09[J].Water)*.215f);
                Want+=Flow[K];
            }
            if(Want>0){
                float Factor=FMath::Min(1.f,.33f*H/Want);
                for(int K=0;K<4;K++)if(Flow[K]>0){
                    Flow[K]*=Factor;Change[Neigh[K]]+=Flow[K];Change[I]-=Flow[K];
                }
                A.FlowX=Flow[1]-Flow[0];A.FlowY=Flow[3]-Flow[2];
            }
        }
        for(int I=0;I<91;++I)Land09[I].Water=FMath::Max(0.f,Land09[I].Water+Change[I]);
        for(int K=0;K<3;K++){
            auto& P=Land09[78+Stream09(K)];
            float Intake=FMath::Min(.105f,P.Water*.56f);
            P.Water-=Intake;
            Preview09[K]=Intake;
            if(Live09)Flood09[K]=FMath::Min(8.f,Flood09[K]+FMath::Max(0.f,Intake-.010f));
        }
        if(Live09)++Step09;
    }
    void Garden(FDesk& D)
    {
        constexpr uint32 Night=0x0F2938,Snow=0xFFFADE,Gold=0xFFDF69,Mint=0x68E8CA,Sky=0x70D8FF,Red=0xFF9168;
        if(!Seed09){
            Layout09(D);
            for(int I=0;I<58;++I)Water09(false);
            for(auto& A:Land09)A.Depth=A.Water;
            Out09[0]=Out09[1]=0;
        }
        const int HX=FMath::FloorToInt((D.X-202)/92.f),HY=FMath::FloorToInt((D.Y-212)/74.f);
        const int Hover=HX>0&&HX<12&&HY>0&&HY<6?HX+HY*13:-1;
        const float BtnX[]={119,400,669,898,1112};
        const float BtnW[]={264,252,212,197,369};
        auto OverButton=[&](int I){return D.Over(BtnX[I],789,BtnW[I],87);};
        auto Choose=[&](int I){return D.Press&&OverButton(I);};
        auto Say=[&](const FString& S){Alert09=S;TipAt09=D.Time;};
        static const FKey Pick09[]={EKeys::One,EKeys::Two,EKeys::Three};
        for(int I=0;I<3;++I)if(D.Hit(Pick09[I])||Choose(I)){
            Tool09=I+1;D.Fx(EFeel::Snap,.82f,1+.10f*I);TipAt09=-10;
        }
        auto Edit=[&](int N,int NewJob,bool Undo){
            if(!Plot09(N))return false;
            auto& P=Land09[N];
            if(P.Rock){Say(TEXT("바위는 깎을 수 없어요. 옆으로 돌아가세요."));return false;}
            if(N==Jam09&&!Undo&&Step09>=210){
                Restored09=N;Jam09=-1;Clear09=D.Time;P.Changed=D.Time;
                D.Fx(EFeel::Whoosh,.95f,1.10f);D.Fx(EFeel::Chime,.86f,1.34f);
                Say(TEXT("통나무를 치웠어요!   물길이 다시 열립니다.   +150점"));
                UE_LOG(LogTemp,Display,TEXT("ARCADE|logclear|cell=%d|work=%d"),N,Work09);
                return false;
            }
            if(NewJob==P.Job)return true;
            int Cost=int(NewJob!=0)-int(P.Job!=0);
            if(Work09+Cost>Limit09(D)){
                Say(TEXT("남은 공사 칸이 없어요. 3 복원으로 한 칸을 돌려받으세요."));
                D.Fx(EFeel::Bump,.42f,.82f);return false;
            }
            if(!Undo){
                if(Past09.Num()>=128)Past09.RemoveAt(0);
                Past09.Add(FUndo09{N,P.Job});
            }
            if(N==Jam09&&NewJob!=1){Jam09=-1;Announced09=false;}
            Work09+=Cost;P.Job=NewJob;P.Changed=D.Time;TipAt09=-10;
            D.Fx(NewJob==1?EFeel::Plant:NewJob==2?EFeel::Stamp:EFeel::Paper,.87f,.92f+.06f*(Work09%7));
            return true;
        };
        if(D.Hit(EKeys::Z)||Choose(3)){
            if(!Past09.IsEmpty()){
                auto Undo=Past09.Last();
                if(Edit(Undo.Cell,Undo.Job,true))Past09.Pop();
            }else Say(TEXT("취소할 공사가 없어요."));
        }
        if(D.Press){
            const int StartX=D.StrokeStart09?FMath::FloorToInt((D.Stroke09.X-202)/92.0):HX;
            const int StartY=D.StrokeStart09?FMath::FloorToInt((D.Stroke09.Y-212)/74.0):HY;
            Painting09=StartX>=1&&StartX<=11&&StartY>=1&&StartY<=5;
            LastTile09=Painting09?StartX+13*StartY:-1;
            if(Painting09){
                if(!Edit(LastTile09,Tool09==3?0:Tool09,false))Painting09=false;
            }else if(D.Y>=168&&D.Y<729)Say(TEXT("산과 집 사이의 물줄기나 잔디 칸에서 시작하세요."));
        }
        if(Painting09&&(D.Press||D.Down||D.Release)){
            // On fast strokes include the last coast cell even when releasing at sea.
            const int EndX=FMath::Clamp(HX,1,11),EndY=FMath::Clamp(HY,1,5);
            int X=LastTile09%13,Y=LastTile09/13;
            while(X!=EndX||Y!=EndY){
                if(FMath::Abs(EndX-X)>=FMath::Abs(EndY-Y)&&X!=EndX)X+=EndX>X?1:-1;
                else if(Y!=EndY)Y+=EndY>Y?1:-1;
                if(!Edit(X+13*Y,Tool09==3?0:Tool09,false)){Painting09=false;break;}
                LastTile09=X+13*Y;
            }
        }
        if(!D.Down||Hover<0){Painting09=false;LastTile09=-1;}
        if(D.Hit(EKeys::SpaceBar)||Choose(4)){
            if(!Live09){
                Live09=true;Delta09=0;Rain09=.4f;TipAt09=-10;
                for(auto& A:Land09)A.Water=A.Depth=A.FlowX=A.FlowY=0;
                for(int I=0;I<3;I++){Damage09[I]=-8;Preview09[I]=0;}
                Land09[Stream09(Order09[0])].Water=.4f;
                D.Fx(EFeel::Whoosh,.91f,.8f);
            }else{Fast09=!Fast09;D.Fx(EFeel::Snap,.8f,Fast09?1.38f:.83f);}
        }
        const float Rate=Live09?(Fast09?2.f:1.f):2.8f;
        Delta09+=D.Dt*Rate;Run09+=D.Dt*Rate;
        int OldWave=Wave09(),OldSafe=Safe09(),Then=Step09;
        float Before=Sea09;
        Out09[0]=Out09[1]=0;
        while(Delta09>=.10f&&Step09<520&&Safe09()>=2){
            // A log from the second storm wedges into an actual cut.
            // Temporarily raise that bed, leaving its water free to spill.
            if(Live09&&!Settled09&&Step09>=190&&Step09<295){
                if(Jam09<0){
                    int MinDist=100;
                    for(int J=14;J<77;++J)if(Land09[J].Job==1){
                        int Dist=7*FMath::Abs(J%13-Stream09(Order09[1]))+J/13;
                        if(Dist<MinDist){Jam09=J;MinDist=Dist;}
                    }
                }
                if(Jam09>=0&&!Announced09){
                    D.Fx(EFeel::Horn,.49f,1.3f);Announced09=true;
                }
                if(Jam09>=0&&Step09>=209){
                    Settled09=true;D.Fx(EFeel::Stamp,.93f,.89f);
                    UE_LOG(LogTemp,Display,TEXT("ARCADE|logjam|cell=%d|work=%d"),Jam09,Work09);
                }
            }
            Delta09-=.10f;Water09(D.StormFront);
            for(int I=0;I<3;I++)if(Preview09[I]>.016f)Damage09[I]=D.Time;
        }
        bool Rest=Step09>=450;
        if(OldWave!=Wave09()){
            D.Fx(EFeel::Chime,.76f);Say(FString::Printf(TEXT("공사 %d칸 추가!   이번에는 %s 산에서 큰비가 와요."),Wave09()==1?2:1,Bank09(Order09[Wave09()])));
        }
        if(Then<450&&Rest)Say(TEXT("비가 그쳤어요. 남은 물을 바다로 빼세요."));
        if(OldSafe!=Safe09()){
            D.Fx(EFeel::Bump,1.09f,.71f);Say(TEXT("집 한 채가 잠겼어요. 다른 두 집은 꼭 지켜야 해요!"));
        }
        if(Live09&&!Rest)D.Bed(EFeel::Rain,.32f+.1f*Wave09(),1.f+.065f*Wave09());
        if(Sea09>Before){
            if(FMath::FloorToInt(Sea09/4)>FMath::FloorToInt(Before/4)||(Before<.08f&&Sea09>=.08f)){
                D.Tone(2+FMath::FloorToInt(Sea09/4)%5);Ping09=D.Time;
            }
        }

        for(auto& P:Land09)P.Depth=FMath::Lerp(P.Depth,P.Water,F01(9*D.Dt));
        int Percent=FMath::Clamp(FMath::RoundToInt(100*Sea09/FMath::Max(.01f,Rain09)),0,100);
        if(D.Snapshot)UE_LOG(LogTemp,Display,TEXT("ARCADE|flood|step=%d|work=%d|safe=%d|sea=%d|damage=%.2f,%.2f,%.2f|live=%d"),Step09,Work09,Safe09(),Percent,Flood09[0],Flood09[1],Flood09[2],int(Live09));

        // The two bays have open coastlines. White moving crests on the
        // actual faces of the simulation make both turns and backflow visible.
        const float Pulse=.5f+.5f*FMath::Sin(5.8f*D.Time);
        const int TopBank=Order09[Wave09()];
        D.Rect(0,84,1600,816,Night);
        D.Rect(0,159,1600,570,0x237DA0);
        D.Rect(0,159,1600,110,0x76BCC7);
        D.Rect(0,266,1600,10,0xA5DBD4);
        D.Disc(1362,218,39,0xFFE3A0);
        for(int S:{-1,1}){
            const float X=800+S*534;
            for(int Q=0;Q<9;++Q){
                float V=279+51*Q;
                D.Disc(X,V,65,0x48B4BA);
                D.Disc(X-S*9,V,54,0x92D9C4);
                D.Disc(X-S*26,V,51,0xF4D78D);
            }
        }
        for(int I=0;I<162;++I){
            float X=(I%2?1328:3)+FMath::Fmod(9+I*47+D.Time*(16+3*(I%7)),251.f);
            float Y=279+(I*89)%439;
            D.Line(X,Y,X+7+(I%5)*4,Y,0xABEAED,2,.38f+.16f*FMath::Sin(D.Time+I));
        }
        auto Sail=[&](float X,float Y,int S){
            Y+=FMath::Sin(D.Time*1.5f+S)*2;
            D.Line(X-37,Y+8,X+48,Y+8,0xA1E5DD,3);
            D.Poly({{X-30*S,Y},{X+33*S,Y},{X+19*S,Y+10},{X-21*S,Y+10}},0x173B52);
            D.Line(X,Y,X,Y-53,Snow,3);
            D.Poly({{X-5*S,Y-48},{X-5*S,Y-6},{X-32*S,Y-6}},0xFFF2CC);
            D.Poly({{X+4*S,Y-38},{X+4*S,Y-6},{X+23*S,Y-6}},0xF5884E);
        };
        Sail(112+15*FMath::Sin(D.Time*.31f),638,1);
        Sail(1484+13*FMath::Sin(D.Time*.27f),355,-1);
        // A rocky mountain range and three independent headwaters.
        D.Rect(294,243,1012,486,0x69A75B);
        for(int I=0;I<13;++I){
            float X=X09(I),Y=189+(I*29)%35,H=286-Y;
            D.Poly({{X-113,286},{X,Y},{X+98,286}},I%2?0x397064:0x407976);
            D.Poly({{X,Y},{X+98,286},{X+40,286}},0x235764);
            D.Poly({{X-26,Y+H*.23f},{X,Y},{X+24,Y+H*.23f},{X+4,Y+11}},0xD0EADE);
        }
        for(int I=0;I<48;++I){
            float X=270+23*I;
            Tree(D,X,283-(I*19)%14,23+I%4*5,I%4?0:2);
        }
        for(int I=0;I<3;++I){
            float X=X09(Stream09(I));
            D.Disc(X,260,42,0x255061);
            D.Disc(X,257,33,0x203747);
            D.Rect(X-30,254,60,32,0x675E40);
        }
        for(int Y=1;Y<=5;++Y)for(int X=1;X<=11;++X){
            int N=13*Y+X;const auto& P=Land09[N];
            float U=X09(X),V=Y09(Y);
            bool Track=Lane09(X)>=0;
            bool Field=!Track&&((N%5<2&&Y>=3)||(N%7==0&&Y>1));
            uint32 Mat=Field?0xD5C465:Y<=2?((X+Y)%2?0x96C662:0xA2CC6D):((X+Y)%2?0xAFD775:0xBDDA7D);
            D.Rect(U-46,V-37,92,74,0x558749);
            D.Rect(U-45,V-36,90,69,Mat);
            D.Rect(U-45,V-36,90,4,0xFFFAB3,.40f);
            D.Rect(U+40,V-33,5,65,0x558749,.32f);
            if(Track){
                D.Rect(U-34,V-37,68,74,0xCDAB66);
                D.Rect(U-29,V-37,58,74,0xE7C57E);
                D.Disc(U-18,V+17,5,0xC7A967);D.Disc(U+19,V-24,4,0xF3D696);
                for(int A:{-1,1})D.Line(U+11*A,V-5,U,V+4,0xB48F53,4);
            }else if(Field){
                for(int Q=0;Q<6;++Q){
                    float T=U-36+Q*13;
                    D.Line(T,V-25,T,V+25,0xAE873F,7);
                    D.Line(T+2,V-25,T+2,V+23,0xF2D571,4);
                    for(int J=0;J<4;++J)D.Line(T,V-20+J*12,T+4,V-24+J*12,0x7F9B39,3);
                }
            }else{
                for(int Q=0;Q<8;++Q){
                    float T=U-36+(17*Q+N*9)%69,F=V-26+(33*Q+N*11)%53;
                    D.Line(T,F,T+6,F,0x719C40,3,.68f);
                    if(Q==0||Q==5)D.Disc(T+1,F-2,3,0xFFF2C3);
                }
            }
            if(P.Rock){
                D.Poly({{U-35,V+16},{U-22,V-22},{U+9,V-31},{U+33,V-5},{U+36,V+22},{U-5,V+25}},0x44535B);
                D.Poly({{U-35,V+16},{U-22,V-22},{U+9,V-31},{U+19,V-8},{U+5,V+12}},0x83929A);
                D.Poly({{U-22,V-22},{U+9,V-31},{U+19,V-8},{U-7,V-12}},0xB2BCC2);
                D.Disc(U-24,V+17,10,0x6C8289);D.Disc(U-26,V+14,7,0x9EACAD);
            }else if(P.Job==2){
                D.Rect(U-42,V-19,84,46,0x6E482D);
                D.Rect(U-42,V-29,84,36,0x9D6033);
                for(int R=0;R<3;++R)for(int K=0;K<3;++K){
                    float T=U-41+K*27,F=V-28+R*13;
                    D.Rect(T,F,25,11,R==2?0xDB8C47:0xF6BC67);
                    D.Rect(T+1,F+1,23,3,0xFFE7A7);
                }
                for(float A:{-1.f,1.f}){
                    D.Line(U+22*A,V+22,U+22*A,V-3,0x764326,8);
                    D.Line(U+22*A,V-1,U+22*A,V-6,0xFFE2AC,8);
                }
            }else if(P.Job==0&&!Track&&!Field){
                if(N%4!=1)Tree(D,U-15,V+22,26+N%8,N%5?0:1);
                if(N%4<=1)Tree(D,U+16,V+15,29,N%5?3:0);
            }
        }
        // Dry trenches retain dark visible banks even after rain stops.
        for(int Pass=0;Pass<2;++Pass)for(int I=14;I<77;++I)if(Land09[I].Job==1){
            int X=I%13,Y=I/13;
            float U=X09(X),V=Y09(Y);
            uint32 Ink=Pass?0x906943:0x65432E;
            float R=Pass?22.f:28.f;
            D.Disc(U,V,R,Ink);
            for(int K:{-1,1,-13,13}){
                int J=I+K;
                if(Land09[J].Job==1||J%13==0||J%13==12||(!Land09[J].Job&&K==-13&&Lane09(X)>=0))
                    D.Line(U,V,X09(J%13),Y09(J/13),Ink,R*2);
            }
            if(Pass){
                D.Line(U-10,V-16,U+10,V-16,0xBF9761,3);
                D.Disc(U+12,V+9,3,0xCC9F71);
            }
        }
        // Surface fill joins adjacent wet cells at the lower of their
        // rendered widths. Shallow runoff becomes a deep cobalt pool.
        auto Radius=[&](int I){
            float Z=Land09[I].Depth;
            return Z<.005f?0.f:7+26.f*F01(FMath::Sqrt(Z*.88f));
        };
        for(int Pass=0;Pass<2;++Pass)for(int I=0;I<91;++I){
            const auto& P=Land09[I];float Rad=Radius(I);
            if(Rad<=0)continue;
            int X=I%13,Y=I/13;
            float U=X09(X),V=Y09(Y);
            uint32 Color=Pass?(P.Depth>.56f?0x105ABA:P.Depth>.19f?0x0E8DD3:0x42BFE7):0x185C7B;
            float R=Rad+(Pass?0:3);
            if(X>0&&X<12){
                D.Disc(U,V,R,Color);
                if(P.Depth>.95f)D.Rect(U-39,V-30,78,60,Color,.93f);
            }
            for(int K:{1,13}){
                if((K==1&&X==12)||(K==13&&Y==6))continue;
                int J=I+K;
                float Next=Radius(J);
                if(Next<=0)continue;
                if(FMath::Max(P.Water+Bed09(I),Land09[J].Water+Bed09(J))<FMath::Max(Bed09(I),Bed09(J)))continue;
                float W=FMath::Min(Rad,Next)+(Pass?0:3);
                D.Line(U,V,X09(J%13),Y09(J/13),Color,W*2);
            }
        }
        for(int I=0;I<91;++I){
            const auto& P=Land09[I];float R=Radius(I);
            if(R<=0)continue;
            int X=I%13,Y=I/13;
            float U=X09(X),V=Y09(Y);
            if(X==0||X==12){
                float T=FMath::Fmod(D.Time*2.f+Y*.21f,1.f);
                Ring(D,U+(X==0?-1:1)*15*T,V,5+25*T,3+16*T,Snow,4,1-T);
                continue;
            }
            float A=FMath::Abs(P.FlowX),B=FMath::Abs(P.FlowY);
            for(int Q=0;Q<2;++Q){
                if((Q==0?A:B)<.002f)continue;
                int DX=Q?0:P.FlowX<0?-1:1,DY=Q?(P.FlowY<0?-1:1):0;
                float T=FMath::Fmod(Run09*1.37f+I*.19f,1.f);
                float X1=U+DX*92*T,Y1=V+DY*74*T;
                for(int S:{-1,1})D.Line(X1-DX*10+DY*6*S,Y1-DY*10+DX*6*S,X1,Y1,0xD6FDFF,3.5f);
                D.Disc(U+DX*25,V+DY*25,2.7f,0xD1F8FA,.84f);
            }
            float Z=R*.6f*FMath::Sin(I+Run09*2.35f);
            D.Line(U-6,V+Z,U+5,V+Z,0x9FECFA,2.6f,.79f);
            if(P.Depth>.43f)D.Line(U+3,V-13,U+18,V-13,0xEDFDFD,2.4f,.74f);
        }

        if(Live09&&!Rest){
            for(int I=0;I<85+Wave09()*22;++I){
                float V=211+FMath::Fmod(I*71+Run09*(324+I%5*41),462.f);
                float U=FMath::Fmod(I*139+1640-V*.18f,1550.f)+15;
                D.Line(U,V,U-4,V+15,0xEEFFFF,2,.49f);
            }
        }
        for(int I=0;I<3;++I){
            float U=X09(Stream09(Order09[I]));
            bool Leading=!Rest&&I==Wave09();
            D.Rect(U-78,171,156,43,Leading?Gold:Night);
            D.Txt(U,180,Leading&&Live09?TEXT("폭우"):FString::Printf(TEXT("%d차 비"),I+1),23,Leading?Night:Snow,.5f);
            if(Leading)D.Poly({{U-13,212},{U+13,212},{U,224}},Gold);
        }
        for(int X=1;X<12;++X){
            float U=X09(X);
            if(Lane09(X)<0){
                for(int T=0;T<3;T++)Tree(D,U-29+T*32,716-(X*3+T*19)%14,31+(X*T*7)%17,(X+T)%4);
                continue;
            }
            int I=Lane09(X);
            bool Lost=Flood09[I]>=8,Threat=D.Time-Damage09[I]<.5f;
            if(Threat&&!Lost)D.Disc(U,691,42+6*Pulse,Live09?0xF3462A:Gold,.73f);
            House(D,U-3,708,52,Lost?0x755647:I==0?0xD15136:I==1?0x274C8B:0xCF7237,1);
            if(Lost){
                D.Rect(U-51,681,102,40,0x147ABA,.87f);
                D.Txt(U,686,TEXT("침수"),23,Snow,.5f);
            }else{
                D.Rect(U-52,711,104,15,Night);
                D.Rect(U-49,714,98*(1-Flood09[I]/8),9,Flood09[I]>4?Red:Mint);
                if(Threat){
                    D.Rect(U-48,629,96,34,Live09?0xA43826:0x694C29);
                    D.Txt(U,635,Live09?TEXT("침수 중"):TEXT("위험"),21,Snow,.5f);
                }
            }
        }
        for(int S:{-1,1}){
            float U=800+S*697;
            D.Rect(U-84,439,168,61,Night,.91f);
            D.Txt(U-S*22,453,TEXT("바다"),29,Sky,.5f);
            D.Line(U+18*S,470,U+68*S,470,Mint,5);
            for(int K:{-1,1})D.Line(U+52*S,470+K*13,U+69*S,470,Mint,5);
        }
        // Hover uses the very same geometry as a stroke. Altitude is terrain
        // height; depth is the actual current water column above that terrain.
        if(Hover>=0){
            auto& P=Land09[Hover];
            float U=X09(HX),V=Y09(HY);
            uint32 C=P.Rock?Red:Tool09==1?Sky:Tool09==2?Gold:Mint;
            for(int S:{-1,1}){
                D.Line(U-44,V+34*S,U+44,V+34*S,Night,8);
                D.Line(U+43*S,V-35,U+43*S,V+35,Night,8);
            }
            for(int S:{-1,1}){
                D.Line(U-44,V+34*S,U+44,V+34*S,C,4);
                D.Line(U+43*S,V-35,U+43*S,V+35,C,4);
            }
            float TX=HX<6?1459.f:141.f;
            D.Rect(TX-116,519,232,118,Night,.94f);
            D.Txt(TX,531,P.Rock?TEXT("바위"):P.Job==1?TEXT("물길"):P.Job==2?TEXT("둑"):TEXT("자연 지형"),24,Snow,.5f);
            D.Txt(TX,567,FString::Printf(TEXT("높이   %.1f"),Bed09(Hover)),21,Gold,.5f);
            D.Txt(TX,599,FString::Printf(TEXT("수심   %.2f"),P.Water),21,Sky,.5f);
        }
        for(int I=14;I<77;++I){
            float T=F01((D.Time-Land09[I].Changed)/.42f);
            if(T>=1)continue;
            float U=X09(I%13),V=Y09(I/13);
            Ring(D,U,V+8,17+37*T,8+19*T,Snow,5,1-T);
            for(int Q=-3;Q<=3;++Q)D.Disc(U+Q*12*T,V-163*T*(1-T)+Q*Q*2,5-2*T,Q%2?Gold:0xA9693F,1-T);
        }
        if(Jam09>=0||D.Time-Clear09<.72f){
            const bool Blocked=Jam09>=0;
            const int N=Blocked?Jam09:Restored09;
            const float X=X09(N%13),Y=Y09(N/13);
            if(Blocked){
                bool Stuck=Step09>=210;
                float Shift=Stuck?0:FMath::Clamp((210-Step09)/20.f,0.f,1.f)*76;
                Ring(D,X,Y,38+7*Pulse,31+6*Pulse,Night,10,.88f);
                Ring(D,X,Y,38+7*Pulse,31+6*Pulse,Stuck?Gold:Snow,5,.91f);
                float A=Y-Shift;
                D.Line(X-27,A-15,X+24,A+14,0x462D26,28);
                D.Line(X-27,A-16,X+24,A+13,0x995635,21);
                D.Line(X-27,A-21,X+22,A+7,0xD9995E,4);
                D.Line(X+2,A,X+16,A-17,0x5F382B,8);
                D.Disc(X+24,A+14,14,0x4F3024);
                D.Disc(X+24,A+14,10,0xF6BF78);
                D.Disc(X+24,A+14,5,0xB57944);
                if(Stuck){
                    D.Disc(X+28,Y-22,18,Night);
                    D.Txt(X+28,Y-36,TEXT("!"),27,Gold,.5f);
                }
            }else{
                float A=F01((D.Time-Clear09)/.72f);
                Ring(D,X,Y,25+74*A,11+46*A,Sky,8,1-A);
                for(int K=-5;K<=5;++K)
                    D.Disc(X+K*17*A,Y-220*A*(1-A)+K*K*A,10-6*A,K%2?Snow:Sky,1-A);
                D.Rect(X-57,Y-50-29*A,114,45,Night);
                D.Txt(X,Y-42-29*A,TEXT("+150"),27,Gold,.5f);
            }
        }
        // The status strip leaves the entire playfield visible.
        D.Rect(0,84,1600,75,Night);
        FString ClockLabel=Rest?FString(TEXT("잔물")):FString::Printf(TEXT("%d차 폭우"),Wave09()+1);
        D.Txt(39,104,Live09?FString::Printf(TEXT("%s   %d초"),*ClockLabel,(520-Step09+9)/10):FString(TEXT("시험 방류   ·   피해 없음")),29,Live09?Snow:Gold);
        D.Rect(40,143,342,7,0x365363);
        D.Rect(40,143,342.f*Step09/520,7,Sky);
        D.Txt(466,104,FString::Printf(TEXT("남은 공사   %d칸"),Limit09(D)-Work09),29,Gold);
        D.Txt(821,104,FString::Printf(TEXT("지킨 집   %d / 3"),Safe09()),29,Safe09()<3?Red:Mint);
        D.Txt(1556,104,Live09?FString::Printf(TEXT("바다로 보낸 물   %d%%"),Percent):FString(TEXT("두 집 이상 지키면 성공")),29,D.Time-Ping09<.50f?Gold:Sky,1);
        FString Help;
        if(Jam09>=0)Help=Step09<210?TEXT("통나무가 떠내려와요! 동그라미 친 물길을 살펴보세요."):TEXT("통나무가 물길을 막았어요!   표시된 칸을 눌러 치우거나 다른 길을 파세요.");
        else if(D.Time-TipAt09<2.4f)Help=Alert09;
        else if(Tool09==3)Help=TEXT("공사한 칸을 누르면 땅과 공사 한 칸을 되돌려 받아요. 흐른 물은 그대로예요.");
        else if(Tool09==2)Help=DikeRise09==2.35f?FString(TEXT("둑 앞에 고인 물은 낮은 곳으로 넘쳐요. 옆으로 빠질 길을 열어 주세요.")):
            FString::Printf(TEXT("둑을 쌓으면 높이 +%.2f    ·    물이 옆으로 빠질 길을 열어 주세요."),DikeRise09);
        else if(!Live09&&!Work09)Help=TEXT("물줄기에서 바다까지 옆으로 드래그해 물길을 파세요. 바위는 피하세요.");
        else if(!Live09)Help=FString::Printf(TEXT("시험 물길을 확인하고 장마를 시작하세요. 첫 폭우는 %s 산에서 와요."),Bank09(TopBank));
        else if(Rest)Help=TEXT("마지막 물이 빠지는 중이에요. 집 앞에 고인 물도 바다로 보내세요.");
        else if(Step09<300)Help=FString::Printf(TEXT("%d초 뒤 %s 산에 큰비가 와요. 비가 오는 동안에도 공사할 수 있어요."),(150-Step09%150+9)/10,Bank09(Order09[Wave09()+1]));
        else Help=TEXT("세 산에서 비가 쏟아져요. 물길이 넘치면 다른 쪽 바다로 나눠 보내세요.");
        D.Rect(0,729,1600,56,Night);
        D.Txt(800,742,Help,26,Snow,.5f);
        const TCHAR* Labels[]={TEXT("1   물길 파기"),TEXT("2   둑 쌓기"),TEXT("3   복원"),TEXT("Z   취소"),!Live09?TEXT("Space   장마 시작"):Fast09?TEXT("Space   보통 속도로"):TEXT("Space   2배속으로")};
        for(int I=0;I<5;++I){
            float U=BtnX[I],V=789+(D.Down&&OverButton(I)?3:0),W=BtnW[I];
            bool Selected=I+1==Tool09;
            uint32 BG=Selected?(I==0?Sky:I==1?Gold:Mint):OverButton(I)?Snow:I==4?(Live09?Mint:Gold):0x294555;
            D.Rect(U,V+6,W,87,0x081C25);
            D.Rect(U,V,W,87,OverButton(I)||Selected?Snow:0x476675);
            D.Rect(U+3,V+3,W-6,81,BG);
            D.Txt(U+W*.5f,V+27,Labels[I],28,BG==0x294555?Snow:Night,.5f);
        }
        D.Tip=TEXT("마우스 클릭·드래그로 공사     1  물길     2  둑     3  복원     Z  취소     Space  시작·속도");
        if(Safe09()<2||Step09>=520){
            D.Strategy=Safe09()<2?TEXT("시험 방류를 보면서 산 아래 물길을 바다까지 이어 보세요. 둑만 쌓으면 물이 옆집으로 넘칠 수 있어요."):Percent<80?
                TEXT("둑 앞에 모인 물을 옆으로 빼 보세요. 짙은 파랑은 깊은 물이에요."):TEXT("비가 몰리는 산에 따라 반대편 바다로 물을 나눠 보내 보세요.");
            D.Challenge(Safe09()==3,Percent>=80);
            int Points=Safe09()*650+Percent*18+FMath::RoundToInt(35*(24-Flood09[0]-Flood09[1]-Flood09[2]));
            D.Finish(Safe09()>=2,Points+(Restored09>=0?150:0),FString::Printf(TEXT("지킨 집 %d채   ·   바다로 %d%%   ·   공사 %d칸"),Safe09(),Percent,Work09));
        }
    }
