// One illustrated launch card for each interaction. Coordinates are 1600 x 900.
static const TCHAR* const Titles112[]={
    TEXT(""),TEXT("물길 기록관"),TEXT("운반 로봇 정비소"),TEXT("야간 개관 연출실"),
    TEXT("빛 혼합 공방"),TEXT("이동 전시 배차실"),TEXT("빗물 정원 설계대")};
static const TCHAR* const Verbs112[]={
    TEXT(""),TEXT("지도를 움직여 인화의 단서 찾기"),TEXT("정지 원인을 찾아 시료 운반하기"),TEXT("전시장을 걸으며 12초 영화 찍기"),
    TEXT("두 빛으로 나만의 포스터 만들기"),TEXT("경로를 그려 관객과 제시간에 만나기"),TEXT("정원을 심고 소나기 견디기")};
static const uint32 Accent112[]={0,0x97E1CE,0xF8BA61,0xB7B7FA,0xFFA7A0,0xA2D7FF,0xC5DF7C};
static void TopBar(FDesk& D){
    D.Rect(0,0,1600,84,0x0C1C2A);
    D.Rect(32,19,54,46,Accent112[D.Mode]);
    D.Txt(59,27,FString::Printf(TEXT("0%d"),D.Mode),29,0x102637,.5);
    D.Txt(106,20,Titles112[D.Mode],37,0xF7F6EF);
    D.Txt(500,28,Verbs112[D.Mode],24,0xBCDDD9);
    D.Button(1182,15,175,54,TEXT("R   처음부터"));D.Button(1370,15,196,54,TEXT("H   작품 목록"));
    D.Rect(0,830,1600,70,0x0C1C2A);
    D.Rect(32,851,5,28,Accent112[D.Mode]);D.Txt(55,849,D.Tip,26,0xE6F2F4);
}
static void Artwork(FDesk& D,int N,float X,float Y,float T){
    const uint32 Dark=0x112A3B,White=0xFFF5DF;
    D.Rect(X,Y,476,166,Accent112[N]);
    auto R=[&](float A,float B,float W,float H,uint32 K){D.Rect(X+A,Y+B,W,H,K);};
    auto C=[&](float A,float B,float Radi,uint32 K){D.Disc(X+A,Y+B,Radi,K);};
    auto L=[&](float A,float B,float U,float V,float W,uint32 K){D.Line(X+A,Y+B,X+U,Y+V,K,W);};
    float Wave=FMath::Sin(T*1.7f)*10;
    if(N==1){
        for(int I=1;I<=18;I++)L(25*I,0,25*I,166,1,0x7ACDBC);
        for(int I=1;I<=6;I++)L(0,25*I,476,25*I,1,0x7ACDBC);
        for(int I=0;I<476;I+=2){
            float Top=67+22*FMath::Sin(I*.021f)+8*FMath::Cos(I*.039f);
            R(I,Top,2,46,0x176980);R(I,Top+3,2,3,0x74BFCA);R(I,Top+36,2,2,0x3595A8);
        }
        for(int I=0;I<5;I++){R(176+I*29,28+I*3,21,13,White);R(176+I*29,28+I*3,21,4,0xB06444);}
        C(292,98,32,White);C(292,98,23,Dark);C(292,98,12,0xEC8054);
        L(316,119,349,149,12,Dark);L(124+Wave,108,181+Wave,108,10,White);
    }else if(N==2){
        for(int I=0;I<9;I++)L(12+I*55,141,58+I*55,94,9,0xE6A34D);
        R(0,135,476,9,Dark);R(0,149,476,3,Dark);
        R(70,49,60,86,0xE06743);R(77,56,45,6,White);
        float A=183+Wave*3;R(A,78,170,40,Dark);R(A+11,45,110,43,White);R(A+24,57,64,17,Dark);
        C(A+36,65,4,0x70E5CF);C(A+54,65,4,0x70E5CF);
        C(A+38,114,22,Dark);C(A+38,114,10,White);C(A+138,114,22,Dark);C(A+138,114,10,White);
        L(A-8,76,143,76,3,0xEC594A);R(A+65,26,4,19,Dark);C(A+67,23,8,0xC64328);
    }else if(N==3){
        R(0,0,476,166,0x352F5B);R(0,125,476,41,0x494978);
        for(int I=0;I<3;I++){int A=150+I*106;R(A,20,81,106,0x827FF3);R(A+4,24,73,102,0xACC4FF);
        R(A+37,24,5,102,0x474880);L(A,126,A-73,166,2,0xB0C5FF);}
        C(257,67,40,0xFFB167);C(257,67,25,0xCA574F);C(257,67,14,0x352F5B);
        R(252,104,10,20,Dark);R(199,118,116,32,0x31274A);R(199,118,116,6,White);
    }else if(N==4){
        R(0,0,476,166,0x442C46);C(206+Wave,83,73,0xF47D4F);C(291-Wave,83,73,0x298FE1);
        for(int I=-72;I<=72;I++){
            float V=FMath::Sqrt(float(73*73-I*I))-(42.5f-Wave);
            if(V>0)R(248.5f-V,83+I,2*V,1,0xF3CDF2);
        }
        L(246,74,246,92,3,White);L(237,83,255,83,3,White);
    }else if(N==5){
        for(int I=0;I<6;I++)for(int J=0;J<3;J++)R(12+I*79,6+J*55,63,41,0x77B9EB);
        L(25,134,230,36,14,Dark);L(230,36,386,109,14,Dark);L(386,109,476,109,14,Dark);
        for(auto P:{FVector2D(95,101),FVector2D(230,36),FVector2D(386,109)}){C(P.X,P.Y,18,White);C(P.X,P.Y,9,0xFB794D);}
        float A=275+Wave;R(A,66,79,34,Dark);R(A,53,54,35,0xF76A3E);R(A+58,71,15,10,White);
        C(A+15,99,10,Dark);C(A+62,99,10,Dark);
    }else{
        R(0,110,476,56,0x64B6AC);R(0,135,476,31,0x257F8C);
        for(int I=0;I<6;I++){int A=85+I*64,H=I%2?67:44;C(A,120,30,0x196674);C(A,H+14,37,I%2?0x559B60:0x166C5D);
        C(A-12,H+3,14,I%2?0x95C643:0x308A62);L(A,128,A,H,5,Dark);L(A,H+25,A-13,H+12,4,Dark);}
        for(int I=0;I<34;I++){float B=FMath::Fmod(T*50+I*23,137.f);L(14+I*13,B,9+I*13,B+13,2,White);}
    }
}
static int Front(FDesk& D){
    D.Rect(0,0,1600,900,0x0C1C2A);int Choice=0;
    D.Rect(57,46,32,10,0x65E3C1);D.Rect(57,62,17,10,0x65E3C1);
    D.Txt(105,43,TEXT("LIVE STUDIO    /    01 — 06"),26,0x7AEACD);
    D.Txt(1543,42,TEXT("UNREAL ENGINE  5.9     ·     스마트 콘텐츠 제작실"),24,0xABC5D0,1);
    D.Txt(52,91,TEXT("어떤 작품을 움직여 볼까요?"),58,0xFFF9EB);
    const FKey Keys[]={EKeys::One,EKeys::Two,EKeys::Three,EKeys::Four,EKeys::Five,EKeys::Six};
    for(int I=0;I<6;I++){
        float X=57+(I%3)*505,Y=186+(I/3)*308;
        bool On=D.Over(X,Y,476,282);
        if(On){Y-=5;D.Rect(X-4,Y-4,484,290,Accent112[I+1]);}
        D.Rect(X,Y,476,282,On?0x27475A:0x172F40);
        Artwork(D,I+1,X,Y,D.Time+(I*5.f));
        D.Rect(X+16,Y+15,47,39,0x102433);
        D.Txt(X+39,Y+21,FString::Printf(TEXT("0%d"),I+1),25,0xFFFFFF,.5f);
        D.Txt(X+23,Y+180,Titles112[I+1],34,0xFFFBF2);
        D.Txt(X+24,Y+230,Verbs112[I+1],24,0xCEE3E5);
        if(On)D.Txt(X+446,Y+178,TEXT(">"),32,Accent112[I+1],1);
        if(D.Hit(Keys[I])||(On&&D.Press))Choice=I+1;
    }
    D.Line(57,815,1543,815,0x395364,2);
    D.Txt(57,839,TEXT("작품을 클릭하거나 숫자 1 ~ 6을 누르세요."),25,0xC6E2E8);
    D.Txt(1543,839,TEXT("R   처음부터             H   작품 목록             Esc   종료"),24,0xD7F6E8,1);
    if(D.Hit(EKeys::Escape)&&D.PC->GetWorld()->WorldType==EWorldType::Game) FPlatformMisc::RequestExit(false);
    return Choice;
}
