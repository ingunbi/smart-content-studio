#include "Art.inl"
static const TCHAR* const ATitles[]={TEXT(""),TEXT("안개섬 인양대"),TEXT("번개 배송 로봇"),TEXT("야생동물 탐험대"),TEXT("쌍둥이 광선"),TEXT("그림을 찾아줘!"),TEXT("범람하는 마을")};
static const TCHAR* const Genres[]={TEXT(""),TEXT("기록함 세 개를 건져 귀항하기"),TEXT("로봇으로 시료 일곱 개 배달하기"),TEXT("붉은여우의 특별한 순간 담기"),TEXT("거울을 돌려 보석 밝히기"),TEXT("손님이 찾는 그림 누르기"),TEXT("물길을 파서 마을 구하기")};
static const TCHAR* const Mission[]={TEXT(""),
    TEXT("기록함 3개를 건져 등대로 돌아오세요."),
    TEXT(""), // Formatted in ArcadeMission.
    TEXT("숲에 숨은 붉은여우를 찾아 사진을 찍으세요."),
    TEXT(""), // Formatted in ArcadeMission.
    TEXT("손님이 찾는 그림을 차례로 누르세요."),
    TEXT("산에서 내려온 물을 양옆 바다로 돌리세요.")};
static FString ArcadeMission(const FDesk& D){
    if(D.Mode==2)return FString::Printf(TEXT("출발 후 %d초 안에 시료 7개를 배달하세요."),int(D.TimeLimit));
    if(D.Mode==4)return FString::Printf(TEXT("%d회 안에 세 방의 보석을 밝히세요."),D.TurnBudget);
    return FString(Mission[D.Mode]);
}
static const TCHAR* const Lessons[][3]={{TEXT(""),TEXT(""),TEXT("")},
    {TEXT("배 옆의 밝은 칸을 눌러 출발해요."),TEXT("F로 두 칸 뛰어 폭풍을 앞지르세요."),TEXT("바늘이 초록에 오면 인양 버튼을 누르세요.")},
    {TEXT("아래 좌우 버튼이나 A·D를 길게 눌러요."),TEXT("속도 막대가 파랄 때 차선을 바꿔 보세요."),TEXT("시료를 싣고 빛나는 출구로 가세요.")},
    {TEXT("발자국을 클릭해 걷고 드래그로 둘러봐요."),TEXT("여우 쪽을 우클릭하면 망원렌즈로 봐요."),TEXT("기다렸다가 Space로 행동을 포착해요.")},
    {TEXT("거울을 눌러 두 빛을 가운데 보석에 모아요."),TEXT("둘째 방은 연결된 거울도 함께 돌아요."),TEXT("빛을 프리즘에 쏘아 작은 보석도 밝히세요.")},
    {TEXT("손님이 보여 준 그림과 같은 액자를 눌러요."),TEXT("여러 장이면 왼쪽부터 순서대로 눌러요."),TEXT("열다섯 명 중 열두 명이 만족하면 성공!")},
    {TEXT("산에서 바다 쪽으로 물길을 파세요."),TEXT("시험 방류를 보고 Space로 시작해요."),TEXT("세 차례 큰비에서 두 집 이상 지켜요.")}};
static const TCHAR* const Medals[][2]={{TEXT(""),TEXT("")},
    {TEXT("황금함 싣고 귀항"),TEXT("은빛 함 첫 시도 2회 성공")},
    {TEXT("금색 2건 무사고 배달"),TEXT("드리프트 보너스 2건")},
    {TEXT("오늘의 의뢰 완수"),TEXT("8m 안 또는 도약")},
    {TEXT("자동 조정 없이 통과"),TEXT("4회 이상 남기기 또는 혼합")},
    {TEXT("실수 없이 10명 연속 성공"),TEXT("빠른 성공 8회")},
    {TEXT("세 집 모두 지키기"),TEXT("바다로 80% 이상 배수")}};
static const TCHAR* const AgainTips[]={TEXT(""),
    TEXT("폭풍 뒤엔 이동에 연료가 1 더 들어요. E로 황금함을 내려 연료를 되찾을 수 있어요."),
    TEXT("드리프트 중 시료를 싣거나 장애물을 깨거나 배달하면 한 건에 한 번 180점과 2초를 얻어요."),
    TEXT("여우가 몸을 낮추고 뛰어오르는 순간을 노리세요."),
    TEXT("마지막 방에서 작은 보석에 두 빛을 모으면 500점과 추가 별을 받아요. Z로 한 수를 되돌려 보세요."),
    TEXT("막대가 금색일 때 틀리지 않고 맞히면 빠른 성공이에요. 같은 그림의 위치는 바뀌지 않아요."),
    TEXT("폭우가 쏟아지기 전에 양옆 바다로 빠지는 물길부터 파 보세요.")};
static void ArcadeStar(FDesk& D,float X,float Y,float R,bool Lit,float Pop=0){
    if(Lit&&Pop>.01f)D.Disc(X,Y,R*1.42f,0xffd360,.16f*Pop);
    const uint32 Col=Lit?0xffda70:0x486279;
    for(int J=0;J<10;J++){
        const float A=(J-5)*PI*.2f+PI*.5f;
        const float B=A+.2f*PI;
        const float R1=(J%2?.49f:1.f)*R, R2=(J%2?1.f:.49f)*R;
        D.Tri(D.Pt(X,Y),D.Pt(X+FMath::Cos(A)*R1,Y+FMath::Sin(A)*R1),
              D.Pt(X+FMath::Cos(B)*R2,Y+FMath::Sin(B)*R2),Ink112(Col));
    }
}
static void ArcadeAudio(FDesk& D){
    D.Button(1220,18,160,50,D.Music&&!D.Muted?TEXT("V   음악 켬"):TEXT("V   음악 끔"));
    D.Button(1395,18,171,50,D.Muted?TEXT("M   음소거"):TEXT("M   소리 켬"));
}
static void ArcadeBar(FDesk& D){
    const int I=D.Mode;
    D.Rect(0,0,1600,84,AInk);D.Rect(32,18,56,50,ATone[I]);
    D.Txt(60,28,FString::Printf(TEXT("0%d"),I),28,AInk,.5f);
    D.Txt(111,23,ATitles[I],36,ACream);
    const bool Game=D.Page==FDesk::EPage::Playing, Paused=D.Page==FDesk::EPage::Pause;
    D.Txt(820,27,Game&&I==3&&!D.Tip.IsEmpty()?D.Tip:Game?ArcadeMission(D):FString::Printf(TEXT("도전 번호   %04d"),D.Seed),28,Game?ATone[I]:0x9cc4cd,.5f);
    D.Button(1332,14,234,56,Game?TEXT("Esc    멈춤 · 메뉴"):Paused?TEXT("Esc    게임 복귀"):TEXT("H    게임 목록"));
    if(Game&&(I>=5||I==3))return;
    if(D.Page==FDesk::EPage::Intro||Paused)return;
    D.Rect(0,830,1600,70,AInk);D.Rect(32,853,5,24,ATone[I]);
    D.Txt(53,851,D.Tip,25,0xE2F1F5);
}
static int ArcadeHome(FDesk& D){
    const float T=D.ClockUI;
    D.Rect(0,0,1600,900,AInk);
    for(int J=0;J<4;J++){
        for(int P=0;P<36;P++){
            float X=532+P*14, B=78+J*13;
            auto Y=[&](float U){return B+20*FMath::Sin(T*1.4f+U*.015f+.4f*J)+9*FMath::Cos(U*.031f+T*.73f);};
            D.Line(X,Y(X),X+14,Y(X+14),ATone[1],3,.07f+.1f*FMath::Sin(PI*P/36));
        }
    }
    D.Rect(55,32,34,10,ATone[1]);D.Rect(55,49,20,10,ATone[2]);
    D.Txt(104,29,TEXT("Y E O U L    /    A R C A D E      +      1 1"),24,ATone[1]);
    D.Txt(52,76,TEXT("여울 아케이드"),62,ACream);
    D.Txt(1545,104,TEXT("플레이할 게임을 고르세요"),26,0xACC8D3,1);
    ArcadeAudio(D);
    static const FKey Hotkeys[]={EKeys::One,EKeys::Two,EKeys::Three,EKeys::Four,EKeys::Five,EKeys::Six};
    int Pick=0;
    int Old=D.SelectedCard;
    if(FMath::Abs(D.DX)+FMath::Abs(D.DY)>1||D.Press)D.ArrowMode=false;
    if(!D.ArrowMode){
        D.SelectedCard=0;
        for(int I=1;I<=6;I++)if(D.Over(56+505*((I-1)%3),170+315*((I-1)/3),478,294))D.SelectedCard=I;
    }
    int Horizontal=int(D.Hit(EKeys::Right))-int(D.Hit(EKeys::Left));
    if(Horizontal||D.Hit(EKeys::Up)||D.Hit(EKeys::Down)){
        D.ArrowMode=true;
        if(D.SelectedCard==0)D.SelectedCard=1;
        else if(Horizontal)D.SelectedCard=1+(D.SelectedCard-1)/3*3+(D.SelectedCard+2+Horizontal)%3;
        else D.SelectedCard=1+(D.SelectedCard+2)%6;
    }
    if(D.ArrowMode && D.Hit(EKeys::SpaceBar))Pick=D.SelectedCard;
    if(D.SelectedCard&&Old!=D.SelectedCard&&D.ClockUI>.35f)
        D.Fx(EFeel::Snap,.24f,.78f+.088f*D.SelectedCard);
    for(int I=1;I<=6;++I){
        const float X=56+505*((I-1)%3);
        float Y=178+315*((I-1)/3);
        const bool On=I==D.SelectedCard;
        D.Lift[I]=FMath::FInterpTo(D.Lift[I],On?1.f:0.f,D.Dt,17);
        Y-=7*D.Lift[I];
        D.Rect(X+4,Y+6,478,286,0x050c16,.8f);
        if(On)D.Rect(X-4,Y-4,486,294,ATone[I]);
        D.Rect(X,Y,478,286,On?0x2B4257:0x192C40);
        ArcadeCover(D,I,X,Y,478.f/460,T+I*2.f);
        D.Rect(X+14,Y+14,48,39,AInk);D.Txt(X+38,Y+21,FString::Printf(TEXT("0%d"),I),24,ACream,.5f);
        if(D.BestStars[I]){
            D.Rect(X+350,Y+14,114,39,AInk,.94f);
            for(int J=0;J<3;J++)ArcadeStar(D,X+374+33*J,Y+33,14,J<D.BestStars[I]);
        }
        D.Txt(X+19,Y+192,ATitles[I],34,ACream);
        D.Txt(X+20,Y+241,Genres[I],22,ATone[I]);
        if(D.Attempts[I])D.Txt(X+452,Y+241,FString::Printf(TEXT("최고  %d"),D.Top[I]),22,0xD1DFE4,1);
        float A=X+434+D.Lift[I]*6;
        D.Tri(D.Pt(A,Y+200),D.Pt(A,Y+222),D.Pt(A+19,Y+211),Ink112(ATone[I]));
        if(D.Hit(Hotkeys[I-1])||(On&&D.Press))Pick=I;
    }
    D.Line(56,816,1544,816,0x375168,2);
    D.Txt(56,841,TEXT("클릭 또는 1~6   게임 선택        방향키 + Space   키보드 선택"),25,0xC3D7DE);
    D.Txt(1544,841,TEXT("Alt + Enter   창 크기 전환        Esc   종료"),24,0xACC8D3,1);
    return Pick;
}
static int ArcadePanel(FDesk& D){
    const int I=D.Mode;
    const uint32 Accent=ATone[I], Pale=0xC7DDE4;
    const bool Result=D.Page==FDesk::EPage::Results, Pause=D.Page==FDesk::EPage::Pause;
    const float T=D.ClockUI;
    D.Rect(0,84,1600,816,0x112235);
    const bool StartKey=D.Hit(EKeys::SpaceBar)||D.Hit(EKeys::Enter);
    if(!Result){
        // The same physical button starts and resumes every game.
        D.Rect(286,118,1028,733,AInk);
        D.Rect(286,118,1028,6,Accent);
        D.Txt(800,162,Pause?TEXT("잠시 멈춤"):Genres[I],34,Accent,.5f);
        D.Txt(800,221,ArcadeMission(D),40,ACream,.5f);
        D.Line(375,297,1225,297,0x294662,2);
        for(int J=0;J<3;J++){
            const float Y=332+J*68;
            D.Disc(438,Y+20,21,Accent);D.Txt(438,Y+6,FString::FromInt(J+1),26,AInk,.5f);
            D.Txt(495,Y+3,Lessons[I][J],29,0xDEF0F4);
        }
        if(Pause){
            D.Button(465,556,324,55,D.Music&&!D.Muted?TEXT("V    음악 켬"):TEXT("V    음악 끔"));
            D.Button(811,556,324,55,D.Muted?TEXT("M    음소거"):TEXT("M    소리 켬"));
            D.Button(348,643,288,65,TEXT("R    다시 시작"));
            D.Button(656,643,288,65,TEXT("N    새 판"));
            D.Button(964,643,288,65,TEXT("H    게임 목록"));
        }else{
            D.Line(375,558,1225,558,0x294662,2);
            D.Txt(800,592,TEXT("추가 도전"),23,0xA3C0CF,.5f);
            for(int J=0;J<2;J++){
                ArcadeStar(D,393+422*J,667,16,true);
                D.Txt(424+422*J,653,Medals[I][J],25,Pale);
            }
        }
        const bool Click=D.Button(464,740,672,84,Pause?TEXT("Space    게임으로 돌아가기"):TEXT("Space    게임 시작"),true);
        return (Click||StartKey)?1:0;
    }
    D.Rect(60,108,666,580,AInk);
    ArcadeCover(D,I,60,108,666.f/460,T);
    D.Txt(96,380,Genres[I],24,Accent);
    D.Txt(94,425,ATitles[I],48,ACream);
    D.Line(96,495,687,495,0x294662,2);
    D.Txt(96,520,Result?TEXT("이번 판 추가 목표"):TEXT("성공하면 별 하나와 추가 목표"),24,Pale);
    if(!Result && D.Attempts[I]) D.Txt(686,560,FString::Printf(TEXT("최고  %d점"),D.Top[I]),24,Pale,1);
    for(int J=0;J<2;J++){
        const float Y=587+56*J;
        const bool Done=Result&&D.Goals[J];
        ArcadeStar(D,112,Y+4,17,!Result||Done);
        D.Txt(148,Y-11,Medals[I][J],29,Done?Accent:ACream);
        if(Result) D.Txt(687,Y-10,Done?TEXT("달성"):TEXT("다음 도전"),25,Done?Accent:0x95aebf,1);
    }
    if(Result){
        if(D.Won){
            for(int J=0;J<52;J++){
                float X=78+(J*173)%621,Y=111+FMath::Fmod(211*J+D.PageAge*(50+J%9*6),225.f);
                float A=J+T*2.f;
                D.Line(X,Y,X+10*FMath::Cos(A),Y+10*FMath::Sin(A),ATone[J%6+1],5);
            }
        }
        static const TCHAR* const Cheers[]={TEXT(""),TEXT("무사 귀항!"),TEXT("배송 완료!"),TEXT("여우를 찾았어요!"),TEXT("세 방 통과!"),TEXT("그림 극장 대성공!"),TEXT("마을을 지켰어요!")};
        D.Txt(802,167,D.Won?Cheers[I]:TEXT("한 번 더 도전할까요?"),48,D.Won?Accent:ACream);
        D.Txt(803,249,D.Recap,I==2?24:28,Pale);
        if(D.Won){
            for(int J=0;J<3;J++){
                float Age=D.PageAge-.10f-J*.15f;
                float P=FMath::Clamp(1.f-Age/.24f,0.f,1.f);
                bool Got=J<D.LastStars&&Age>=0;
                float Pop=Got?FMath::Sin(P*PI):0.f;
                ArcadeStar(D,845+92*J,350,38+10*Pop,Got,Pop);
                if(Got && Age<D.Dt)D.Tone(3+J*2);
            }
            D.Txt(1498,337,D.LastStars==3?TEXT("별 세 개 달성!"):D.NewStars?TEXT("최고 별 기록 갱신"):FString::Printf(TEXT("최고 기록   별 %d개"),D.BestStars[I]),27,0xffda70,1);
        }else{
            D.Rect(805,316,5,58,Accent);
            static const TCHAR* const Suggestions[]={TEXT(""),TEXT("황금함을 지나치고 먼저 기록함을 챙겨 보세요."),TEXT("일반 시료를 실으면 돌진이 바로 충전돼요."),TEXT("E로 방향을 듣고 발자국을 찾으세요."),TEXT("사슬 한가운데를 돌리면 세 거울이 바뀌어요."),TEXT("두 장 이상이면 주황색 테두리를 보세요."),TEXT("시험 방류를 보며 바다까지 물길을 파세요.")};
            D.Txt(829,330,Suggestions[I],26,0xc5d7e7);
        }
        const float P=FMath::Clamp(D.PageAge/.36f,0.f,1.f);
        D.Txt(800,425,FString::Printf(TEXT("%d점"),FMath::RoundToInt(D.RoundScore*P*(2.f-P))),68,ACream);
        if(D.Record&&D.PreviousBest>0)
            D.Txt(1498,455,FString::Printf(TEXT("최고 점수 갱신   +%d"),D.RoundScore-D.PreviousBest),26,Accent,1);
        else D.Txt(1498,455,FString::Printf(TEXT("최고 %d점    성공 %d회"),D.Top[I],D.Wins[I]),26,Pale,1);
        const bool Same=D.Button(507,722,586,76,(I==2||I==5||I==6)?TEXT("Enter    같은 판 다시 하기"):TEXT("Space    같은 판 다시 하기"),true);
        const bool New=D.Button(180,722,307,76,TEXT("N    새 판 시작"));
        const bool Back=D.Button(1113,722,307,76,TEXT("H    게임 목록"));
        D.Txt(803,561,TEXT("목표"),25,Accent);
        D.Txt(803,606,ArcadeMission(D),28,Pale);
        D.Tip=D.Won && D.LastStars==3?TEXT("새 판을 누르면 다른 조건으로 도전할 수 있어요."):AgainTips[I];
        if(I==5&&D.FastBonus&&!(D.Won&&D.LastStars==3))
            D.Tip=FString::Printf(TEXT("막대가 금색일 때 틀리지 않고 맞히면 %d점이 더 붙어요. 같은 그림의 위치는 바뀌지 않아요."),D.FastBonus);
        if(!D.Strategy.IsEmpty())D.Tip=D.Strategy;
        // Ignore a last-second plant or shot spilling into the replay buttons.
        if(D.PageAge<.50f || (D.Press&&D.PageAge<1.20f))return 0;
        if(Same||((I==2||I==5||I==6)?D.Hit(EKeys::Enter):StartKey))return 1;
        return New?2:Back?3:0;
    }
    return 0;
}
