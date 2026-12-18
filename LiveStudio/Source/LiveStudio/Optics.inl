struct FOptics
{
    // The source print has no date or location. Overlap tests hypotheses only.
    float Zoom=0,PanX=0,PanY=0,CardX=1316,CardY=339,GripX=0,GripY=0;
    int Drag=0,Found=0,Choice=0,Last=0;
    bool Oral=false,Miss=false;
    void Map(FDesk& D){
        if(!Zoom)Zoom=D.InitialZoom;
        bool OnMap=D.Over(0,84,1070,746);
        float Old=Zoom;
        if(OnMap&&D.Hit(EKeys::MouseScrollUp))Zoom=FMath::Min(2.f,Zoom+.2f);
        if(OnMap&&D.Hit(EKeys::MouseScrollDown))Zoom=FMath::Max(1.f,Zoom-.2f);
        if(Old!=Zoom){
            PanX+=(D.X-535-PanX)*(1-Zoom/Old);PanY+=(D.Y-450-PanY)*(1-Zoom/Old);
        }
        if(D.Press){
            if(D.Over(CardX-166,CardY-98,332,196)){Drag=2;GripX=D.X-CardX;GripY=D.Y-CardY;Miss=false;}
            else if(OnMap) Drag=1;
        }
        if(Drag==1&&D.Down){PanX+=D.DX;PanY+=D.DY;}
        if(Drag==2){CardX=D.X-GripX;CardY=D.Y-GripY;}
        PanX=FMath::Clamp(PanX, -530*(Zoom-1)-115,530*(Zoom-1)+115);
        PanY=FMath::Clamp(PanY, -365*(Zoom-1)-75,365*(Zoom-1)+75);
        auto X=[&](float A){return 535+(A-535)*Zoom+PanX;};
        auto Y=[&](float B){return 450+(B-450)*Zoom+PanY;};
        auto Bank=[](float U){return 415+58*FMath::Sin((U-142)*.009f)+20*FMath::Sin(U*.016f);};
        float Sites[2]={322,794};
        int Touch=0;
        for(int I=0;I<2;I++){
            float U=X(Sites[I]),V=Y(Bank(Sites[I]));
            if(Drag==2&& (FMath::Square(U-CardX)+FMath::Square(V-CardY)<135*135 ||
               FMath::Square(U-D.X)+FMath::Square(V-D.Y)<68*68))Touch=I+1;
        }
        if(D.Release||(!D.Down&&Drag)){
            if(Drag==2){
                if(Touch){
                    Last=Touch;Found|=Touch;D.Tone(Found==3?6:4);
                    UE_LOG(LogTemp,Display,TEXT("LIVE|archive|found=%d"),Found);
                }else{Miss=true;D.Tone(0);}
                CardX=1316;CardY=339;
            }
            Drag=0;
        }
        const uint32 Paper=0xEFE5C7,Ink=0x203A36,Deep=0x0D645F,Rust=0xAD4728;
        D.Rect(0,84,1600,746,Paper);
        auto Road=[&](float U){return Bank(U)-123+15*FMath::Sin(U*.02f);};
        for(int I=-150;I<1250;I+=5){
            float U=I,V=Bank(U),V2=Bank(U+5);
            auto Band=[&](float Shift,float Thick,uint32 Color){
                D.Poly({{X(U),Y(V+Shift)},{X(U+5),Y(V2+Shift)},{X(U+5),Y(V2+Shift+Thick)},{X(U),Y(V+Shift+Thick)}},Color);};
            Band(0,169,0x62ABA8);Band(0,6,0x176D71);Band(158,11,0x468F8D);
            Band(-9,8,0xD5BB86);
            D.Line(X(U),Y(Road(U)),X(U+5),Y(Road(U+5)),0xB78F68,6*Zoom);
            if(I%30==0){
                D.Line(X(U),Y(V+20),X(U+16),Y(V2+20),0xB6D6C8,2*Zoom);
                for(int J=0;J<4;J++){
                    float H=39+J*28+7*FMath::Sin(I*.025f+J);
                    D.Line(X(U-J*4),Y(V+H),X(U+12-J*4),Y(V2+H),0xC3DCD1,1,.67f);
                }
            }
        }
        for(int I=-2;I<=18;I++){D.Line(X(I*67),84,X(I*67),830,Ink,1,.13f);D.Line(0,Y(I*67),1070,Y(I*67),Ink,1,.13f);}
        FRandomStream Grove(192805);
        for(int I=0;I<190;I++){
            float U=Grove.FRandRange(-100,1170),V=Grove.FRandRange(30,910);
            if(V>Road(U)-26&&V<Bank(U)+204)continue;
            float R=Grove.FRandRange(6,18)*Zoom;
            D.Disc(X(U)+3,Y(V)+4,R,0x9CA477,.58f);D.Disc(X(U),Y(V),R,I%3?0x709371:0x9BAB7A);
            D.Line(X(U),Y(V)-R*.48f,X(U),Y(V)+R*.5f,0x4B7151,1.8f);
        }
        for(float U:{166,205,245,662,697,928,967}){
            float V=Road(U)-5;
            D.Rect(X(U),Y(V-30),31*Zoom,23*Zoom,0xFFF4D8);D.Rect(X(U),Y(V-30),31*Zoom,11*Zoom,Rust);
        }
        for(int I=0;I<2;I++){
            float A=Sites[I],U=X(A),V=Y(Bank(A));int Mask=I+1;
            bool Done=(Found&Mask)!=0;
            for(int J=-1;J<=1;J++)D.Line(X(A+6*J),Y(Bank(A)),X(A+6*J),Y(Bank(A)+39),0x855636,4*Zoom);
            if(I)D.Rect(X(A)-15,Y(Bank(A)-95),30,26,Ink);
            float Pulse=4*FMath::Sin(4*D.Time);
            D.Disc(U,V,44+Pulse,Touch==Mask?0xFFF2A3:Done?Deep:Rust,.32f);
            D.Disc(U,V,30,Done?Deep:Rust);D.Disc(U,V,23,Paper);
            D.Txt(U,V-16,Done?TEXT("✓"):I?TEXT("B"):TEXT("A"),29,Done?Deep:Rust,.5);
            D.Rect(U-99,V-80,198,42,Ink);
            D.Txt(U,V-74,I?TEXT("돌턱  ·  창고"):TEXT("버들굽 나루"),27,0xFFFAEC,.5);
        }
        D.Rect(30,110,450,99,0xFAF6E9,.96f);D.Rect(30,110,7,99,Deep);
        D.Txt(54,123,TEXT("여울천 북안    /    갈수 답사"),33,Ink);
        D.Txt(55,170,TEXT("M-12      1928년 5월      실습용 모식도"),21,Deep);
        D.Rect(34,733,1002,70,Ink,.97f);
        D.Txt(59,751,Oral?TEXT("그날 배를 탄 장소와 상설 나루의 이전을 구별하세요."):
            Found==3?TEXT("사진에는 지명이 없습니다. 이제 구술 기록을 열어 보세요."):
            Miss?TEXT("인화 한가운데의 십자를 A나 B 원에 맞추고 놓으세요."):
            Found?TEXT("목책과 비탈만으로 충분할까요? 남은 원에도 겹쳐 보세요."):
            TEXT("1938년 큰물 때 사람들은 어디서 배를 탔을까요?"),28,0xFFF8E5);
        D.Rect(1070,84,530,746,0xFAF5E8);
        D.Txt(1112,120,TEXT("흔적을 맞춰 보세요"),38,Ink);
        D.Txt(1113,177,FString::Printf(TEXT("P-07    ·    장소와 연도 미상       %d / 2"),int(Found==3?2:Found>0)),24,Deep);
        auto Picture=[&](float A,float B,float Opacity){
            D.Rect(A-183,B-101,366,202,Ink,Opacity);D.Photo(A-175,B-92,350,Opacity);
            D.Line(A-12,B,A+12,B,0xffffff,3);D.Line(A,B-12,A,B+12,0xffffff,3);
        };
        if(Drag!=2)Picture(CardX,CardY,1);
        D.Txt(1316,454,TEXT("인화를 A와 B에 각각 끌어 놓으세요."),23,Ink,.5);
        if(Found==3){
            bool Flip=D.Button(1110,509,409,51,Oral?TEXT("O   구술 기록 접기"):TEXT("O   구술 기록 열기"),!Oral);
            if(Flip||D.Hit(EKeys::O)){Oral=!Oral;D.Tone(3);Choice=0;}
            if(Oral){
                D.Txt(1109,573,TEXT("“어머니 손잡고 돌턱 비탈로 내려가"),24,Ink);
                D.Txt(1109,605,TEXT(" 배를 탔어요.”   O-03  ·  1972년 면담"),22,Ink);
                if(D.Button(1110,646,409,48,TEXT("1   두 시점 구분"),Choice==1)||D.Hit(EKeys::One)){Choice=1;D.Tone(7);UE_LOG(LogTemp,Display,TEXT("LIVE|archive|label=1"));}
                if(D.Button(1110,700,409,48,TEXT("2   상설 나루 이전"),Choice==2)||D.Hit(EKeys::Two)){Choice=2;D.Tone(0);}
                D.Txt(1110,762,Choice==2?TEXT("이전 근거가 부족합니다. 다시 고르세요."):Choice==1?TEXT("표찰 완성    1928 버들굽 · 1938 돌턱"):TEXT("표찰에 어떤 내용을 쓸까요?"),22,Choice==2?Rust:Deep);
            }else D.Txt(1109,587,TEXT("촬영 위치는 아직 알 수 없습니다."),24,Ink);
        }else{
            D.Line(1111,522,1520,522,0xB7B296);
            D.Txt(1110,555,Found?TEXT("첫 비교를 마쳤습니다."):TEXT("인화에서 찾을 단서"),28,Deep);
            D.Txt(1110,606,Found?Last==1?TEXT("A   원도에는 나루가 있습니다."):TEXT("B   네모는 창고를 뜻합니다."):TEXT("줄이 걸린 목책, 물에 잠긴 눈금,"),24,Ink);
            D.Txt(1110,648,Found?TEXT("큰물 때의 사정은 어땠을까요?"):TEXT("비탈을 오르는 사람을 보세요."),24,Ink);
            D.Txt(1110,754,TEXT("두 곳을 비교하면 구술 기록이 열립니다."),21,Rust);
        }
        if(Drag==2)Picture(CardX,CardY,.62f);
        D.Tip=TEXT("지도 드래그   이동       휠   확대·축소       인화 드래그   두 곳 대조       O   구술       1 / 2   표찰");
    }
    struct FRig {
        float AX=429,AY=442,BX=823,BY=442;
        bool Hot=true,Cool=true,Navy=false;
        int RGB(bool Amber,bool Blue)const{
            double A=Amber?(Hot?.85:.25):0,B=Blue?(Cool?.85:.25):0;
            auto Encode=[](double C){
                return FMath::RoundToInt(255.*(C<=.0031308?C*12.92:1.055*FMath::Pow(C,1./2.4)-.055));};
            return (Encode(.025+.64*A+.02*B)<<16)|(Encode(.035+.16*A+.32*B)<<8)|Encode(.050+.025*A+.62*B);
        }
        int Center() const{
            auto Covers=[](float U,float V){return FMath::Square(U-553.f)+FMath::Square(V-442.f)<=210.f*210.f;};
            return RGB(Covers(AX,AY),Covers(BX,BY));
        }
        uint32 TextColor()const{return Navy?0x15232E:0xFFFFFF;}
        float Contrast()const{
            auto Y=[](int C){FLinearColor V=Ink112(C);return V.R*.2126f+V.G*.7152f+V.B*.0722f;};
            float P=Y(Center()),Q=Y(TextColor());
            return (FMath::Max(P,Q)+.05f)/(FMath::Min(P,Q)+.05f);
        }
    };
    FRig Rig,Stored;
    int Lamp=0;
    float SavedUntil=-1;
    bool InitLight=false,Compare=false,Sign=false,Posted=false;
    void Light(FDesk& D){
        if(!InitLight){InitLight=true;if(D.StartOverlap)Rig.BX=682;Stored=Rig;}
        auto Dist=[&](int I){return FMath::Square(D.X-(I==1?Rig.AX:Rig.BX))+FMath::Square(D.Y-(I==1?Rig.AY:Rig.BY));};
        if(D.Press && D.Over(25,165,1040,550)){
            Lamp=Dist(1)<Dist(2)?1:2;if(Dist(Lamp)>210*210)Lamp=0;
            if(Lamp){
                GripX=D.X-(Lamp==1?Rig.AX:Rig.BX);GripY=D.Y-(Lamp==1?Rig.AY:Rig.BY);
                Posted=false;D.Tone(Lamp==1?3:5);
            }
        }
        if(Lamp){
            float U=FMath::Clamp(D.X-GripX,255.f,855.f),V=FMath::Clamp(D.Y-GripY,370.f,518.f);
            if(Lamp==1){Rig.AX=U;Rig.AY=V;}else{Rig.BX=U;Rig.BY=V;}
            if(!D.Down){
                UE_LOG(LogTemp,Display,TEXT("LIVE|light|drag=%d|center=%06X"),Lamp,Rig.Center());
                Lamp=0;
            }
        }
        uint32 Ice=0xF0F1E9,Sea=0x71E8BF;
        D.Rect(0,84,1600,746,0x101B2B);
        D.Rect(0,84,1098,746,Rig.RGB(false,false));
        D.Rect(1098,84,502,746,0x14283A);
        for(int I=55;I<1080;I+=50)for(int J=144;J<776;J+=50)D.Rect(I,J,2,2,Ice,.25f);
        if(D.Button(1128,425,203,52,Rig.Hot?TEXT("1   호박빛 0.85"):TEXT("1   호박빛 0.25"),Rig.Hot)||D.Hit(EKeys::One)){Rig.Hot=!Rig.Hot;Posted=false;D.Tone(1);}
        if(D.Button(1340,425,223,52,Rig.Cool?TEXT("2   푸른빛 0.85"):TEXT("2   푸른빛 0.25"),Rig.Cool)||D.Hit(EKeys::Two)){Rig.Cool=!Rig.Cool;Posted=false;D.Tone(2);}
        if(D.Button(1128,489,203,52,TEXT("A   현재 판 보관"))||D.Hit(EKeys::A)){Stored=Rig;D.Tone(3);Compare=false;SavedUntil=D.Time+2;}
        if(D.Button(1340,489,223,52,TEXT("B   나란히 보기"),Compare)||D.Hit(EKeys::B)){Compare=!Compare;D.Tone(4);}
        if(D.Button(1128,553,203,52,TEXT("T   글씨색 전환"))||D.Hit(EKeys::T)){
            Rig.Navy=!Rig.Navy;Posted=false;D.Tone(5);
            UE_LOG(LogTemp,Display,TEXT("LIVE|light|ink=%06X|ratio=%.2f"),Rig.TextColor(),Rig.Contrast());}
        if(D.Button(1340,553,223,52,TEXT("P   판형 전환"))||D.Hit(EKeys::P)){Sign=!Sign;Posted=false;D.Tone(2);}
        bool OK=Rig.Contrast()>=4.5f;
        if(D.Button(1128,752,435,54,Posted?TEXT("다시 편집"):TEXT("Enter   게시 요청"),OK)||D.Hit(EKeys::Enter)){Posted=!Posted;D.Tone(OK?7:0);}
        // Horizontal spans render the exact linear RGB sum for every point in both discs.
        auto Span=[](float M,float V){return FMath::Sqrt(FMath::Max(0.f,210*210-FMath::Square(M-V)));};
        for(int J=155;J<=730;J++){
            float A=Span(Rig.AY,J),B=Span(Rig.BY,J);
            if(A>0)D.Rect(Rig.AX-A,J,2*A,1.01f,Rig.RGB(true,false));
            if(B>0)D.Rect(Rig.BX-B,J,2*B,1.01f,Rig.RGB(false,true));
            float L=FMath::Max(Rig.AX-A,Rig.BX-B),U=FMath::Min(Rig.AX+A,Rig.BX+B);
            if(L<U)D.Rect(L,J,U-L,1.01f,Rig.RGB(true,true));
        }
        for(int I=1;I<=2;I++){
            float A=I==1?Rig.AX:Rig.BX,B=I==1?Rig.AY:Rig.BY;
            D.Disc(A+5,B+8,34,0x0C1320,.25f);D.Disc(A,B,33,Ice);
            D.Disc(A,B,28,I==1?0x943B20:0x155581);
            D.Txt(A,B-17,I==1?TEXT("1"):TEXT("2"),32,0xffffff,.5);
        }
        D.Disc(553,442,17,0x0A1A2F,.65f);
        D.Line(543,442,563,442,Ice,3);D.Line(553,432,553,452,Ice,3);
        D.Txt(46,111,TEXT("두 빛을 움직여 중앙의 색을 바꾸세요"),28,Ice);
        D.Txt(1053,113,FString::Printf(TEXT("현재   #%06X"),Rig.Center()),26,Ice,1);
        D.Txt(47,763,TEXT("중앙의 + 에 닿는 빛만 포스터에 들어갑니다."),23,Ice);
        if(!Compare&&D.Time<SavedUntil) D.Txt(1030,761,TEXT("A 판 보관 완료"),24,Sea,1);
        if(Compare){
            D.Rect(645,737,407,78,0x142235);
            D.Rect(658,751,52,50,Stored.Center());D.Rect(853,751,52,50,Rig.Center());
            D.Txt(723,765,FString::Printf(TEXT("A  %06X"),Stored.Center()),22,Ice);
            D.Txt(918,765,FString::Printf(TEXT("B  %06X"),Rig.Center()),22,Ice);
        }
        D.Txt(1128,111,TEXT("실시간 교정쇄"),27,Ice);
        D.Rect(1128,159,435,239,Rig.Center());
        uint32 Letter=Rig.TextColor();
        D.Txt(1153,180,Sign?TEXT("NIGHT GALLERY    /    02"):TEXT("CONCERT    /    01"),22,Letter);
        D.Txt(1150,233,Sign?TEXT("야간 출입구   →"):TEXT("겹빛 음악회"),52,Letter);
        D.Line(1154,316,1534,316,Letter,2);
        D.Txt(1154,337,Sign?TEXT("밤 9시까지      동쪽 문"):TEXT("여울홀     10. 24     저녁 7시"),25,Letter);
        D.Txt(1129,630,FString::Printf(TEXT("명암비     %.2f : 1"),Rig.Contrast()),35,OK?Sea:0xF9B788);
        D.Txt(1129,692,Posted?(OK?TEXT("게시 완료   ·   다음 판형에도 도전하세요."):TEXT("게시 보류   ·   글씨색이나 빛을 바꾸세요.")):TEXT("목표    글씨와 바탕의 명암비 4.5 이상"),22,Ice);
        D.Tip=TEXT("광원 드래그     1 / 2   세기      A   보관      B   비교      T   글씨색      P   판형      Enter   게시");
    }
};
