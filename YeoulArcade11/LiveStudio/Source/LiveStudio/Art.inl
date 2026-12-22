// Drawn directly into the HUD. Artwork uses a 460 x 170 local canvas.
static const uint32 AInk=0x0c1626,ACream=0xfff5db, ATone[]={0x8deed1,0x6de5d8,0xffb34e,0xe3b6ff,0x94dcff,0xff9674,0xb0ed8a};
static void ArcadeCover(FDesk& D,int N,float X,float Y,float K,float T){
    const uint32 Navy=0x11223b, Paper=0xffefd0, Lemon=0xffd765;
    auto R=[&](float U,float V,float W,float H,uint32 C,float A=1.f){D.Rect(X+K*U,Y+K*V,K*W,K*H,C,A);};
    auto L=[&](float U,float V,float P,float Q,float W,uint32 C,float A=1.f){D.Line(X+K*U,Y+K*V,X+K*P,Y+K*Q,C,W*K,A);};
    auto O=[&](float U,float V,float H,uint32 C,float A=1.f){D.Disc(X+K*U,Y+K*V,H*K,C,A);};
    auto Tri=[&](float U,float V,float I,float J,float P,float Q,uint32 C,float A=1.f){
        D.Tri(D.Pt(X+K*U,Y+K*V),D.Pt(X+K*I,Y+K*J),D.Pt(X+K*P,Y+K*Q),Ink112(C,A));};
    auto Star=[&](float U,float V,float H,uint32 C){L(U-H,V,U+H,V,1.8f,C);L(U,V-H,U,V+H,1.8f,C);O(U,V,1.8f,C);};
    auto Shine=[&](float U,float V,float H,uint32 C){for(int J=4;J>=1;--J)O(U,V,H*J*.25f,C,.11f);};
    const float Wave=FMath::Sin(1.85f*T);
    if(N==1){
        R(0,0,460,170,0x338587);R(0,0,460,66,0x83D4BE);O(331,45,35,Lemon);
        for(int I=0;I<5;++I){
            float H=16+((I*73)%39);Tri(92*I,74,92*I+46,H,92*I+92,74,0x43958B);
            Tri(92*I,74,92*I+46,H,92*I+26,74,0x2E7178);
        }
        R(0,72,460,98,0x105069);R(0,72,460,8,0x6BCEC0);
        for(int I=0;I<26;++I)R(9+I*27%420+Wave*6,84+I*43%82,10+I%4*6,2,0x4fc5be,.65f);
        Tri(345,76,395,54,460,76,0x24596A);
        Tri(375,68,386,28,405,68,Paper);R(383,29,13,39,Paper);
        R(380,48,20,9,0xf2614c);R(378,25,23,15,Navy);R(382,28,15,9,Lemon);
        Tri(374,26,389,12,405,26,0xe55342);
        Tri(384,32,309,9,309,40,0xFFE69C);
        Star(388,32,3.7f,Paper);
        float A=134+8*Wave,B=87+3*FMath::Sin(T*3);
        R(A+22,B-34,57,36,Paper);R(A+14,B-40,71,7,0xF25C43);
        R(A+30,B-27,17,14,Navy);R(A+54,B-27,17,14,Navy);
        L(A+41,B-41,A+41,B-65,3,Navy);Tri(A+42,B-66,A+71,B-60,A+42,B-52,0xE64C41);
        L(A+86,B,A+109,B-51,6,Navy);L(A+109,B-51,A+164,B-51,6,Navy);
        L(A+163,B-51,A+163,123,2,Lemon);
        R(A-7,B,112,20,Navy);Tri(A+105,B,A+130,B,A+105,B+20,Navy);
        R(A-7,B,114,7,0xFA845A);L(A-15,B+20,A+112,B+20,3,Paper);
        Shine(A+163,132,35,Lemon);R(A+146,121,34,23,0xe98232);
        R(A+146,127,34,5,Lemon);R(A+160,129,7,7,Paper);Star(A+188,116,5,Lemon);
    }else if(N==5){
        R(0,0,460,170,0x271D42);
        for(int I=0;I<12;I++)R(I*40,0,20,145,0x54336B,.25f);
        for(int I=0;I<3;I++){
            float U=98+132*I;
            L(U,0,U,20,4,Navy);R(U-16,15,32,10,Navy);O(U,25,6,Lemon);
            Tri(U,22,U-69,141,U+69,141,Lemon,(I==1?.42f:.11f)+.04f*Wave);
            FPlans::PrintWork(D,I==0?1:I==1?3:5,X+U*K,Y+83*K,(I==1?1.18f:.91f)*K,T);
        }
        R(0,141,460,29,0x151D36);R(0,141,460,4,0xEA9F83);
        for(int S:{-1,1}){
            float U=S<0?0:460;
            Tri(U,0,U-61*S,0,U,145,0xAB334F);
            Tri(U,0,U-33*S,0,U,145,0xD24961);
            Star(230+81*S,56+8*Wave*S,6,Lemon);
        }
        for(int I=0;I<6;I++){float U=79+I*60;O(U,161+Wave,12,Navy);O(U,159+Wave,9,0xEDB781);R(U-10,150+Wave,19,7,Navy);}
    }else if(N==2){
        R(0,0,460,170,0xFFAC40);
        O(335,70,61,0xFFE58D);
        for(int I=0;I<20;I++){
            int H=21+(I*71)%69;
            R(I*23,128-H,23,H,0xD47336);
            for(int J=12;J<H;J+=12)R(23*I+6,128-H+J,7,4,Paper,.54f);
        }
        R(0,118,460,52,Navy);
        for(int I=0;I<8;I++)R(18+I*56+Wave*9,148,32,4,0x5D8C9C);
        const float U=141+Wave*15,V=84+2*FMath::Cos(T*6);
        for(int J=0;J<4;J++)L(U-50+10*(J%2),V+J*10,U+4,V+J*10,3,Paper);
        {
            R(U,V,151,44,Navy);R(U+7,V+2,137,26,0x6AD7D9);
            R(U+18,V-40,92,46,Paper);R(U+31,V-32,72,24,Navy);
            for(int I=0;I<2;I++)R(U+63+I*20,V-26,7,12,0x6DF5F3);
            L(U+40,V-40,U+36,V-55,3,Navy);O(U+36,V-58,7,0xE94744);
            R(U+115,V-29,33,35,0xe94744);R(U+126,V-29,9,19,Lemon);
            for(int I=0;I<3;++I){
                float J=U+187+I*24;
                L(J,72,J+16,88,7,Paper);L(J+16,88,J,104,7,Paper);
            }
        }
        for(int I=0;I<2;I++){O(U+19+I*112,V+43,20,0x111B2C);O(U+19+I*112,V+43,10,Paper);O(U+19+I*112,V+43,5,Navy);}
    }else if(N==3){
        // The last low sun through the pines. Keep the number and medal corners free.
        R(0,0,460,170,0x8bd7bd);
        O(129,57,50,0xffdb72);O(129,57,40,0xffeeaa);
        for(int J=0;J<8;++J){
            const float U=57.5f*J;
            Tri(U,102,U+32,51+J*17%26,U+57.5f,102,0x5ea58a);
        }
        R(0,92,460,78,0x307569);
        for(int J=0;J<10;++J){
            const float U=23+46*J,H=12+J*37%69;
            const uint32 Pine=J%2?0x276b5b:0x21575a;
            Tri(U-18,H+42,U,H,U+18,H+42,Pine);
            Tri(U-23,H+76,U,H+18,U+23,H+76,Pine);
            R(U-4,H+41,8,106-H,Pine);
        }
        for(int S:{-1,1}){
            float B=230+S*151;
            R(B,0,12,151,0x153e44);
            Tri(B+6,40,B+41*S,7,B+7,53,0x153e44);
            B+=40*S;R(B,0,27,146,0x123640);
            Tri(B,90,B-59*S,48,B,76,0x123640);
            for(int J=0;J<5;++J){
                const float U=230+S*(88+28*J),H=106+(J*29)%22;
                O(U,H,28,0x1d5951);O(U,H+13,28,0x10434a);
            }
        }
        R(0,145,460,25,0x10434a);
        for(int J=0;J<25;++J){
            const float U=32+J*73%396,V=57+J*37%97+5*FMath::Sin(T+J);
            O(U,V,1.5f+J%3,Lemon,.35f+.3f*FMath::Sin(T*2+J));
        }
        // A brush tipped in ivory, then the copper coat and the shirt front.
        const float U=222+Wave*1.6f,V=Wave*2,Brush=322+5*FMath::Cos(T*2);
        const uint32 Coal=0x221c2b,Copper=0xd44329,Fire=0xff782f,Ruff=0xfff3d8;
        Tri(245,168,Brush,103,Brush-15,169,Copper);
        Tri(Brush,103,Brush-15,169,Brush+22,130,Fire);
        Tri(Brush,103,Brush+17,138,Brush+29,77,Ruff);
        Tri(Brush+9,120,Brush+22,130,Brush+29,77,0xffcf9b);
        Tri(Brush-8,109,Brush+29,77,Brush+8,110,Ruff);
        for(int S:{-1,1}){
            Tri(U,86,U+61*S,170,U,170,Copper);
            Tri(U,105,U+39*S,142,U+26*S,170,0xffce96);
            Tri(U,105,U,170,U+26*S,170,Ruff);
        }
        const float Blink=FMath::Abs(FMath::Fmod(T,4.3f)-2.2f);
        for(int S:{-1,1}){
            auto Fur=[&](float A,float B,float E,float F,float G,float H,uint32 Hue){
                Tri(U+S*A,V+B,U+S*E,V+F,U+S*G,V+H,Hue);
            };
            const float Ear=57+S*2*Wave;
            Fur(12,61,Ear,19,58,86,Coal);
            Fur(15,61,Ear-1,29,56,81,Fire);
            Fur(26,60,Ear-6,41,51,75,0x8b3341);
            Fur(26,66,Ear-9,47,46,75,0xffb585);
            Fur(0,45,42,58,0,119,S<0?0xff9939:Fire);
            Fur(42,58,59,82,0,119,S<0?Fire:0xee5924);
            Fur(59,82,71,92,0,119,Copper);
            Fur(0,114,71,92,0,139,Ruff);
            Fur(0,114,63,97,56,112,Ruff);
            Fur(56,112,0,139,0,110,Ruff);
            Fur(0,104,21,114,0,121,0xffb154);
            Fur(0,46,12,49,0,89,0xffb749);
            const float A=U+S*29,B=V+88;
            O(A-3*S,B-15,3.6f,0xffc46d);
            if(Blink<.08f){
                L(A-7,B,A,B+3,3.5f,Coal);L(A,B+3,A+7,B,3.5f,Coal);
            }else{
                O(A,B,10,Coal);O(A,B+1,8,0x864025);O(A+Wave*1.4f,B-1,7.5f,Coal);
                O(A-3+Wave*1.4f,B-4,3.1f,0xffffff);O(A+4,B+3,1.4f,Paper);
            }
            Fur(0,113,9,113,0,121,Coal);O(U+S*4,V+113,4.8f,Coal);
            L(U,V+120,U+6*S,V+124,2,Coal);L(U+6*S,V+124,U+11*S,V+121,2,Coal);
            O(U+S*22,V+117,1.4f,0xc27851);O(U+S*28,V+114,1.1f,0xc27851);
        }
        O(U-4,V+111,1.7f,0xffcea4);
        // Finder corners remain stationary as the subject breathes.
        for(int S:{-1,1})for(int J:{-1,1}){
            const float A=222+S*96,B=85+J*68;
            L(A,B,A-S*24,B,3.2f,ACream);L(A,B,A,B-J*18,3.2f,ACream);
        }
        O(143,33,5.6f,0xff533d);O(143,33,3,0xffe095,.7f+.3f*Wave);
        Star(108,109,4.5f+Wave,Lemon);Star(345,68,6-Wave,Lemon);
    }else if(N==4){
        R(0,0,460,170,0x1A2E54);
        for(int I=0;I<15;I++)for(int J=0;J<5;J++)O(I*31+13,J*31+19,1.5f,0x4F6D93);
        for(int I:{-1,1}){
            const uint32 C=I==1?0x53DBFF:0xffa84c;
            const float U=230+I*116,V=85-I*42;
            for(int B:{14,7,3}){
                L(U+78*I,V,U,V,B,C,B>4?.28f:1);
                L(U,V,230,85,B,C,B>4?.28f:1);
            }
            O(U+78*I,V,13,Navy);O(U+78*I,V,8,C);L(U+3,V-20,U-3,V+20,9,Paper);
        }
        Shine(230,85,62+5*Wave,0xC592FF);
        Tri(230,37,194,85,230,133,0xbab3ff);Tri(230,37,266,85,230,133,0x8462d2);
        Tri(230,37,194,85,230,75,Paper);Tri(230,75,266,85,230,37,0xF5A7FD);
        Star(276,56,7,Paper);Star(182,112,4,Paper);
    }else{
        const uint32 Aqua=0x62e2ef,Foam=0xecfeff,Water=0x1781bd;
        // A mountain storm breaks over the valley. Three streams meet at the levee.
        R(0,0,460,170,0x496585);
        R(0,38,460,49,0x7996a2);
        O(301,40,33,0xffd481);
        for(int I=0;I<6;++I){
            const float U=40+76*I,H=I==1?8:22+(I*19)%32;
            Tri(U-40,85,U,H,U+40,85,0x304465);
            Tri(U,85,U,H,U+40,85,0x657b92);
            Tri(U-12,H+(85-H)*.3f,U,H,U+12,H+(85-H)*.3f,0xd2eff2);
        }
        for(int I=0;I<34;++I){
            const float U=18+I*179%238,V=4+FMath::Fmod(125*T+I*53,76.f);
            L(U,V,U-6,V+11,1.7f,Aqua,.51f);
        }
        R(0,79,460,91,0x427451);
        Tri(160,90,460,55,460,144,0x8ba54b);
        Tri(238,73,414,170,231,170,0xadc54e);
        Tri(357,170,460,123,460,170,0x9fb94c);
        for(int I=0;I<15;++I){
            const float U=247+14*I,V=64+I*13%21;
            Tri(U-8,V,U,V-22,U+8,V,0x20464a);
            Tri(U,V,U,V-22,U+8,V,0x316657);
        }
        L(306,68,334,105,6,0xe7c77b);L(333,105,406,104,7,0xe7c77b);
        L(341,103,362,157,9,0xe7c77b);L(362,157,448,163,12,0xe7c77b);
        auto Cottage=[&](float U,float V,float S,uint32 Roof){
            Tri(U-31*S,V,U+31*S,V,U+47*S,V+7*S,0x405745);
            R(U-27*S,V-32*S,54*S,32*S,ACream);
            R(U+14*S,V-32*S,13*S,32*S,0xe8b681);
            R(U+11*S,V-51*S,8*S,18*S,Paper);
            R(U+10*S,V-52*S,10*S,4*S,Navy);
            Tri(U-35*S,V-29*S,U-7*S,V-54*S,U+8*S,V-29*S,Roof);
            Tri(U-7*S,V-54*S,U+8*S,V-29*S,U+35*S,V-29*S,Roof);
            Tri(U-7*S,V-54*S,U+35*S,V-29*S,U+19*S,V-54*S,Roof);
            Tri(U-28*S,V-29*S,U-7*S,V-48*S,U+12*S,V-29*S,Paper);
            L(U-34*S,V-29*S,U-7*S,V-53*S,4*S,0x71333a);
            L(U-7*S,V-53*S,U+15*S,V-29*S,4*S,0x71333a);
            L(U+15*S,V-29*S,U+35*S,V-29*S,4*S,0x71333a);
            O(U-7*S,V-34*S,4*S,Navy);O(U-7*S,V-34*S,2.3f*S,Lemon);
            R(U-10*S,V-20*S,11*S,20*S,0x663239);
            for(int J:{-21,5,15}){
                R(U+J*S,V-20*S,8*S,11*S,Navy);
                R(U+(J+1.4f)*S,V-19*S,5*S,8*S,Lemon);
            }
        };
        Cottage(296,81,.74f,0x19b8b5);
        Cottage(397,113,1.01f,0xfc8b36);
        Cottage(335,149,1.18f,0xeb4833);
        for(int S:{-1,1}){
            const float U=434+10*S,V=153+8*S;
            R(U-3,V-17,6,17,0x593f36);
            Tri(U-13,V-8,U,V-45,U+13,V-8,0x185650);
            Tri(U,V-8,U,V-45,U+13,V-8,0x288565);
        }
        for(int I=0;I<3;++I){
            const float U=62+65*I;
            Tri(U,51,U-42,93,U+23,93,Water);
            Tri(U,51,U-21,93,U+4,93,Aqua);
            L(U-1,53,U-7,69+Wave*5,2,Foam);
        }
        R(0,88,214,82,Water);
        Tri(214,77,214,170,295,170,Water);
        Tri(0,80,186,112,0,165,0x125598);
        Tri(0,95,0,102,190,121,Aqua);
        Tri(0,158,227,120,82,170,0x28b2d4);
        for(int I=0;I<18;++I){
            const float U=3+FMath::Fmod(71*T+I*73,172.f),V=92+I*19%67;
            L(U,V,U+19+I%4,V+4,2+I%2,I%3?Aqua:Foam,.78f);
        }
        // The amber blocks read as one continuous barrier even at thumbnail size.
        for(int I=0;I<6;++I){
            const float U=199+13*I,V=60+16*I;
            Tri(U,V,U+27,V,U+42,V+18,0xffdb78);
            Tri(U,V,U+15,V+18,U+42,V+18,0xffbe54);
            R(U+15,V+18,27,10,0xad5d37);
            Tri(U,V,U,V+11,U+15,V+18,0xb77537);
            Tri(U,V+11,U+15,V+28,U+15,V+18,0xb77537);
            L(U,V,U+27,V,2,0xffefa3);
            L(U+15,V+18,U+42,V+18,2,0x8e4b38);
        }
        // Foaming surge and a fan of droplets thrown back into the current.
        const float Crest=102+5*Wave;
        Tri(76,115,189,Crest-27,237,128,0x26bfdc);
        Tri(120,124,189,Crest-27,224,Crest-21,Aqua);
        Tri(197,Crest-25,245,135,124,143,Aqua);
        Tri(245,135,111,166,124,143,Aqua);
        Tri(167,117,191,Crest-20,118,121,0x29bfda);
        Tri(101,150,219,128,135,130,0x139dcc);
        for(int J=0;J<10;++J){
            const float A=J*.21f-.43f;
            const float U=171+55*FMath::Cos(A),V=Crest-24*FMath::Sin(A);
            O(U,V,11+J%3,Foam);
        }
        O(214,Crest-4,14,Aqua);O(202,Crest-11,11,Aqua);O(185,Crest-14,12,Aqua);
        Tri(205,Crest-14,225,Crest+4,155,Crest+21,Aqua);
        Tri(201,Crest-13,221,Crest+2,178,Crest+13,Aqua);
        Tri(140,Crest+8,188,Crest-24,186,Crest-3,Aqua);
        L(243,139,208,154,5,Foam);L(215,133,171,139,4,Foam);
        for(int I=0;I<10;++I){
            const float F=FMath::Fmod(T*1.2f+I*.23f,1.f);
            const float U=230+I%3*9-F*(35+I*6),V=115+I%3*9-4*F*(1-F)*(40+I*4);
            O(U,V,5-3*F,I%3?Foam:Aqua);
        }
        Star(164,71,4+Wave,Foam);Star(255,129,5-Wave,Lemon);
    }
}
