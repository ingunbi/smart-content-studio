    // Each row is one guest's request. Keys and clicks always identify the same frames.
    int Guests07=0,Happy07=0,Streak07=0,Peak07=0,Quick07=0,ShowScore07=0;
    int Frames07[5]={1,3,5,2,4},Ask07[3]={},Lit07=0,Prev07=-1,Miss07=-1,Last07=0;
    float Wait07=0,Settle07=0,Flash07=0,Oops07=0;
    bool Ready07=false,Good07=false,Clean07=true,Fast07=false;
    void Welcome07(FDesk& D){
        const int Level=Guests07/5, FrameCount=3+Level;
        Lit07=0; Wait07=0; Flash07=0; Oops07=0; Clean07=true; Good07=false; Fast07=false;
        FRandomStream Shuffle(D.Seed*157+Guests07*2137);
        // Avoid a repeated target on the next beat and never request a missing work.
        for(int I=0;I<=Level;++I){
            int Start=Shuffle.RandRange(0,FrameCount-1);
            for(int K=0;K<FrameCount;K++){
                int Test=(Start+K)%FrameCount;
                bool Free=I!=0||Test!=Prev07;
                for(int J=0;J<I;J++)if(Test==Ask07[J])Free=false;
                if(Free){Ask07[I]=Test;break;}
            }
        }
        if(Guests07==0)Ask07[0]=1;
        Prev07=Ask07[Level];
        Ready07=true;
        if(D.Replay)UE_LOG(LogTemp,Display,TEXT("GALLERY07|guest=%d|keys=%d%d%d|seed=%d"),Guests07+1,Ask07[0]+1,Level>0?Ask07[1]+1:0,Level>1?Ask07[2]+1:0,D.Seed);
    }
    void Dispatch(FDesk& D){
        constexpr uint32 Ink=0x12182E,Cream=0xFFF3DD,Teal=0x79F6D1,Gold=0xFFD275,Peach=0xFF927C;
        constexpr float BoardY=414.f,BoardEnd=747.f;
        if(!Ready07)Welcome07(D);
        if(Settle07>0){
            Settle07-=D.Dt;
            if(Settle07<=0){
                if(++Guests07==15){
                    D.Challenge(Peak07>=10,Quick07>=8);
                    D.Finish(Happy07>=12,ShowScore07,FString::Printf(TEXT("성공 %d / 15명    최고 %d연속    빠른 성공 %d회"),Happy07,Peak07,Quick07));
                    return;
                }
                Welcome07(D);
                D.Fx(Guests07%5==0?EFeel::Whoosh:EFeel::Paper,.46f);
            }
        }
        const int Level=Guests07/5, FrameCount=Level+3, Need=Level+1;
        const bool Lesson=Guests07%5==0;
        const float Limit=3.35f+Level*.85f-(Guests07%5-1)*.23f+D.ExtraSeconds;
        const float FastUntil=Limit*(D.FastPercent/100.f);
        const float Gap=Level==0?406.f:Level==1?343.f:295.f;
        auto At=[&](int Pos){return 800+(Pos-(FrameCount-1)*.5f)*Gap;};
        auto Width=Gap-26;
        const FKey Numbers[]={EKeys::One,EKeys::Two,EKeys::Three,EKeys::Four,EKeys::Five};
        Oops07=FMath::Max(0.f,Oops07-D.Dt);Flash07=FMath::Max(0.f,Flash07-D.Dt);
        if(Settle07<=0){
            if(!Lesson)Wait07+=D.Dt;
            int Pick=-1;
            for(int J=0;J<FrameCount;J++)if(D.Hit(Numbers[J])||
                (D.Press&&D.Over(At(J)-Width*.5f,BoardY,Width,BoardEnd-BoardY)))Pick=J;
            if(Wait07>=Limit){
                Good07=false;Settle07=1.12f;Streak07=0;D.Fx(EFeel::Bump,.72f);
            }else if(Pick>=0){
                if(Pick==Ask07[Lit07]){
                    ++Lit07;Flash07=.36f;Oops07=0;
                    D.Tone(1+Lit07*2);D.Fx(EFeel::Glow,.62f,.87f+.14f*Lit07);
                    if(Lit07==Need){
                        Good07=true;++Happy07;
                        Streak07=Clean07?Streak07+1:0; Peak07=FMath::Max(Peak07,Streak07);
                        Fast07=!Lesson&&Clean07&&Wait07<=FastUntil;
                        if(Fast07)++Quick07;
                        Last07=Need*100+(Fast07?D.FastBonus:0)+FMath::Min(10,Streak07)*10;
                        ShowScore07+=Last07;
                        Settle07=Lesson?1.14f:.84f;
                        D.Fx(EFeel::Chime,.68f,.88f+.03f*FMath::Min(10,Streak07));
                    }
                }else{
                    Miss07=Pick;Oops07=.8f;D.Fx(EFeel::Error,.48f);
                    if(!Lesson){Clean07=false;Streak07=0;}
                }
            }
        }
        const bool End=Settle07>0;
        const float Time=D.Time, Pulse=.5f+.5f*FMath::Sin(Time*5);
        const float Cheer=Good07?FMath::Sin(F01(Settle07/(Lesson?1.14f:.84f))*PI):0;
        const int Wanted=Ask07[FMath::Min(Lit07,Level)];
        const uint32 Wall[]={0x352542,0x173955,0x372964};
        // Theatre wall, stage apron, curtains and warm marquee.
        D.Rect(0,84,1600,816,Wall[Level]);
        for(int K=0;K<32;K++)D.Rect(K*50,84,25,681,Ink,.14f);
        D.Rect(0,768,1600,132,0x742F49);D.Rect(0,766,1600,8,0xDA896B);
        D.Rect(0,786,1600,114,0x211932);
        for(int S:{-1,1}){
            const float U=S<0?0.f:1600.f;
            for(int J=0;J<4;J++){
                float Wide=165-36*J;
                D.Poly({{U,84},{U-S*Wide,84},{U-S*23,392},{U,430}},J%2?0x932C4A:0xBA4053);
            }
            D.Line(U,341,U-42*S,340,Gold,8);
        }
        for(int J=0;J<23;++J){
            float X=83+J*65.2f;
            D.Disc(X,99,10,Gold,.18f);D.Disc(X,99,4,(J+int(Time*3))%3==0?Cream:Gold);
        }
        // The goal, request, and score form a single reading row.
        D.Txt(252,150,FString::Printf(TEXT("%d막   ·   손님 %d / 15"),Level+1,Guests07+1),29,Cream,.5f);
        D.Txt(252,202,Happy07>=12?FString::Printf(TEXT("목표 달성!  %d명"),Happy07):FString::Printf(TEXT("성공  %d / 12명"),Happy07),37,Teal,.5f);
        for(int J=0;J<12;J++)D.Rect(119+J*22,264,17,10,J<Happy07?Teal:0x796783);
        D.Txt(1344,144,FString::Printf(TEXT("%d점"),ShowScore07),42,Gold,.5f);
        D.Txt(1344,208,FString::Printf(TEXT("%d연속   ·   빠른 성공 %d회"),Streak07,Quick07),25,Cream,.5f);
        D.Txt(1344,254,Lesson?TEXT("시간 제한 없음"):FString::Printf(TEXT("남은 시간   %.1f초"),FMath::Max(0.f,Limit-Wait07)),26,Wait07>.75f*Limit?Peach:Teal,.5f);
        // A large visitor with a speech balloon. Subsequent guests point to ordered miniatures.
        float HeadX=493,HeadY=231-13*Cheer+3*FMath::Sin(Time*3);
        uint32 Hair=Guests07%3?0x462744:0x693D40,Face=Guests07%4==1?0xCB8056:0xFFD49F;
        uint32 Shirt=GalleryColors[Guests07%5+1];
        D.Disc(HeadX,HeadY-17,55,Hair);D.Disc(HeadX,HeadY+77,50,Shirt);
        for(int S:{-1,1}){
            D.Line(HeadX+S*30,HeadY+58,HeadX+S*64,HeadY+43-Cheer*62,Shirt,22);
            D.Disc(HeadX+S*65,HeadY+39-Cheer*62,12,Face);
            D.Disc(HeadX+S*47,HeadY,11,Face);
        }
        D.Disc(HeadX,HeadY,49,Face);
        D.Disc(HeadX-21,HeadY-39,22,Hair);D.Disc(HeadX+6,HeadY-44,23,Hair);
        for(int S:{-1,1}){
            D.Disc(HeadX+S*18,HeadY,5,Ink);D.Disc(HeadX+S*30,HeadY+12,6,Peach);
        }
        D.Line(HeadX-10,HeadY+15,HeadX,HeadY+21+Cheer*3,Hair,4);
        D.Line(HeadX,HeadY+21+Cheer*3,HeadX+10,HeadY+15,Hair,4);
        D.Rect(595,138,535,188,Ink,.6f);D.Rect(589,131,535,188,Cream);
        D.Poly({{551,241},{597,203},{597,248}},Cream);
        D.Txt(856,146,Good07?TEXT("이 그림이에요! 고마워요!"):End?TEXT("아쉬워요. 다음 손님 차례예요."):Level?TEXT("이 순서대로 보여 주세요!"):TEXT("이 그림을 보여 주세요!"),30,Ink,.5f);
        for(int J=0;J<Need;J++){
            float U=856+(J-Level*.5f)*167;
            if(J<Lit07)D.Rect(U-68,184,136,120,0x3CA689);
            else if(J==Lit07&&Level)D.Rect(U-68,184,136,120,0xE89231);
            PrintWork(D,Frames07[Ask07[J]],U,244,1.21f,Time);
            if(J<Lit07){
                D.Disc(U+48,211,18,0x138566);
                D.Line(U+39,210,U+46,219,Cream,4);D.Line(U+46,219,U+58,202,Cream,4);
            }
            if(J<Level){D.Line(U+76,235,U+86,244,Ink,4);D.Line(U+86,244,U+76,253,Ink,4);}
        }
        FString Prompt;
        if(Good07)Prompt=FString::Printf(TEXT("%s  +%d점"),Fast07?TEXT("빠른 성공!"):TEXT("성공!"),Last07);
        else if(End)Prompt=FString::Printf(TEXT("시간 끝!   ‘%s’ 그림을 놓쳤어요."),Exhibit(Frames07[Wanted]));
        else if(Lesson||Oops07>0)Prompt=FString::Printf(TEXT("%s‘%s’ 그림을 눌러 주세요."),Oops07>0?TEXT("다시 한 번!  "):Lit07?TEXT("이제 "):TEXT(""),Exhibit(Frames07[Wanted]));
        else Prompt=Level?FString::Printf(TEXT("왼쪽부터 순서대로   %d / %d"),Lit07,Need):TEXT("손님과 같은 그림을 누르세요.");
        D.Rect(0,337,1600,61,Ink);
        D.Txt(800,350,Prompt,34,Good07?Teal:(End||Oops07>0)?Peach:Gold,.5f);
        if(!Lesson){
            const float Rem=1-F01(Wait07/Limit);
            D.Rect(0,398,1600,8,Ink);D.Rect(0,398,1600*Rem,8,Wait07<=FastUntil?Gold:Rem<.25f?Peach:Teal);
        }
        for(int J=0;J<FrameCount;J++){
            bool Lit=false;
            for(int K=0;K<Lit07;K++)if(J==Ask07[K])Lit=true;
            const bool Point=!End&&J==Wanted&&(Lesson||Oops07>0);
            const bool On=!End&&D.Over(At(J)-Width*.5f,BoardY,Width,BoardEnd-BoardY);
            const bool Miss=Oops07>0&&J==Miss07;
            const float X=At(J)+(Miss?FMath::Sin(Oops07*54)*Oops07*9:0);
            const float Pop=Lit&&J==Ask07[Lit07-1]?Flash07/.36f:0.f;
            const float Y=BoardY+(D.Down&&On?4:On?-4:0)-8*FMath::Sin(PI*Pop);
            const float L=X-Width*.5f;
            const uint32 Accent=Miss?Peach:Lit?Teal:Point?Gold:On?Cream:0x8A7897;
            const uint32 KeyColor=Lit?Teal:Point?Gold:On?Cream:0xE6DCF3;
            if(Lit||Point){
                D.Rect(L-9,Y-8,Width+18,348,Accent,.12f+.20f*Pulse);
                D.Disc(X,588,Width*.56f,Accent,.085f);
            }
            D.Rect(L+5,Y+9,Width,333,Ink,.76f);
            D.Rect(L,Y,Width,333,Accent);
            D.Rect(L+4,Y+4,Width-8,325,Lit?0x225265:On?0x433A63:0x1C1D37);
            const float S=FMath::Min(2.66f,(Width-27)/102.f);
            PrintWork(D,Frames07[J],X,Y+127,S,Time);
            if(Lit){
                D.Poly({{X-20,Y+3},{X+20,Y+3},{X+Width*.45f,Y+240},{X-Width*.45f,Y+240}},Gold,.14f);
                D.Rect(X-26,Y+3,52,8,Gold);
            }
            D.Rect(L+10,Y+255,Width-20,67,KeyColor);
            D.Rect(L+22,Y+265,47,47,Ink);
            D.Txt(L+45,Y+275,FString::FromInt(J+1),27,Cream,.5f);
            D.Txt(X+21,Y+271,Exhibit(Frames07[J]),34,Ink,.5f);
            if(Point){
                float H=Y+31+7*Pulse;
                D.Disc(X,H,24,Ink);D.Line(X,H-13,X,H+8,Gold,6);
                for(int Side:{-1,1})D.Line(X,H+12,X+Side*11,H+1,Gold,6);
            }
            if(Pop>0)for(int K=0;K<18;K++){
                float A=K*2*PI/18,Rad=(1-Pop)*113+31;
                float U=X+Rad*FMath::Cos(A),V=Y+136+.80f*Rad*FMath::Sin(A);
                D.Disc(U,V,(K%2?8:5)*Pop,K%2?Cream:Gold);
            }
        }
        for(int J=0;J<Happy07;J++){
            float X=J%2?1507-J/2*49:93+J/2*49;
            Visitor(D,X,841,J,Cheer,3*FMath::Sin(3*Time+J));
        }
        D.Txt(800,813,Lesson?FString(TEXT("액자를 클릭하거나 숫자 키를 누르세요.")):
            D.FastBonus?FString::Printf(TEXT("막대가 금색일 때 한 번에 맞히면 %d점 추가!"),D.FastBonus):
            FString(TEXT("막대가 금색일 때 한 번에 맞히면 빠른 성공!")),27,Cream,.5f);
        D.Txt(800,854,Happy07>=12?TEXT("목표 달성! 남은 손님에게도 도전해 보세요."):TEXT("손님 15명 중 12명에게 그림을 보여 주세요."),23,0xCFBFDE,.5f);
    }
