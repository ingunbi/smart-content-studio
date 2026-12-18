// UE axes: the west-east rail follows Y. Positions and distances are in cm.
struct FWorlds
{
    static constexpr float Dock = 360.f;
    static constexpr uint32 Snow = 0xf3f7f6, Jade = 0x6befc3, Dark = 0x10202b, Gold = 0xffc86a;
    int Job = 17;
    // 0: locked, 1: empty west, 2: empty east, 3: load, 4: deliver, 5: unload, 6: received.
    int Leg = 0, Repair = 0;
    float Cart = Dock, Speed = 0, Bin = 0, Plate = 0, Probe = 0, Grip = 0, Warn = 0, Pulse = 0;
    FString Warning;
    static float Ease(float T)
    {
        T = FMath::Clamp(T, 0.f, 1.f);
        return T*T*(3-2*T);
    }

    void Robot(FDesk& D)
    {
        const float Dt = D.Dt, Clock = D.Time;
        const float Pi = 3.14159265f;
        const bool Swap = D.Button(42,107,215,52,Job==17 ? TEXT("T   시료 24로 전환") : TEXT("T   시료 17로 전환"));
        if (Swap || D.Hit(EKeys::T))
        {
            const int Next = Job==17 ? 24 : 17;
            *this = FWorlds();
            Job = Next;
            D.Tone(2);
        }
        const bool IsBlue = Job == 17;
        const uint32 Sample = IsBlue ? 0x2c94ff : 0xffb520;
        const uint32 Accent = IsBlue ? 0x82d2ff : Gold;
        const auto Reject = [&](const TCHAR* Why)
        {
            Warning = Why;
            Warn = 1.6f;
            D.Tone(0);
        };
        const auto Advance = [&](int Next)
        {
            Leg = Next;
            Warn = 0;
            Pulse = 0.75f;
            D.Tone(Next==6 ? 7 : Next+1);
        };
        Warn = FMath::Max(0.f,Warn-Dt);
        Pulse = FMath::Max(0.f,Pulse-Dt);
        Probe = FMath::Max(0.f,Probe-Dt);
        const bool Lock = Leg == 0;
        const bool West = Lock && IsBlue && D.Button(978,107,176,52,TEXT("W   서측 지정"));
        const bool East = Lock && IsBlue && D.Button(1166,107,176,52,TEXT("E   동측 지정"));
        const TCHAR* FLabel = Leg==3 ? TEXT("F   시료 적재") : Leg==5 ? TEXT("F   대조 후 인계") :
            IsBlue ? TEXT("F   구동 시험") : Repair==0 ? TEXT("F   빈 함 이동") :
            Repair==1 ? TEXT("F   시험판 넣기") : TEXT("F   시험판 빼기");
        const bool Act = (Lock || Leg==3 || Leg==5) && D.Button(1354,107,204,52,FLabel,Leg==3 || Leg==5);

        // Sense the actual overlap of the 80 cm forward beam and two movable props.
        Bin = FMath::FInterpConstantTo(Bin,Repair>0 ? 1.f : 0.f,Dt,2.8f);
        Plate = FMath::FInterpConstantTo(Plate,Repair==2 ? 1.f : 0.f,Dt,3.8f);
        const float Nose = Cart-50;
        const float CaseX = 152*Ease(Bin);
        const float PlateX = -143*(1-Ease(Plate));
        const auto InBeam = [&](float Offset,float Width,float Face)
        {
            const float Range = Nose - Face;
            return FMath::Abs(Offset) <= Width+18 && Range>=0 && Range<=80;
        };
        const bool StopCase = !IsBlue && InBeam(CaseX,38,Dock-105);
        const bool StopPlate = !IsBlue && InBeam(PlateX,45,Dock-90);
        const bool Stop = StopCase || StopPlate;
        if (!IsBlue && Lock && Repair==3 && Plate<=0 && !Stop) Advance(1);
        if (Lock && IsBlue && (East || D.Hit(EKeys::E))) Reject(TEXT("E는 출발지입니다. 17번 꼬리표의 목적지를 확인하세요."));
        if (Lock && IsBlue && (West || D.Hit(EKeys::W)))
        {
            Probe = 0;
            Advance(1);
        }
        if (Act || D.Hit(EKeys::F))
        {
            if (!Leg && IsBlue)
            {
                Probe = 0.85f;
                Warn = 0;
                D.Tone(1);
            }
            else if (!Leg && !IsBlue)
            {
                if ((Repair==0 && StopCase) || (Repair==1 && Bin>=1 && !Stop) || (Repair==2 && Plate>=1 && StopPlate))
                {
                    ++Repair;
                    Warn = 0;
                    D.Tone(Repair);
                }
            }
            else if ((Leg==3 || Leg==5) && Grip<=0)
            {
                Grip = 0.75f;
                Warn = 0;
                D.Tone(3);
            }
            else if (Leg==1 || Leg==2) Reject(TEXT("적재 보류   ·   먼저 빈 차로 W까지 갔다가 E로 돌아오세요."));
            else if (Leg==4) Reject(TEXT("인계 보류   ·   W 도킹선에서 번호를 대조하세요."));
        }
        if (Grip>0)
        {
            Grip = FMath::Max(0.f,Grip-Dt);
            if (Grip<=0) Advance(Leg+1);
        }
        const auto Hold = [&](float X, const TCHAR* Label)
        {
            const bool Over = D.X>=X && D.X<=X+173 && D.Y>=745 && D.Y<=803;
            D.Button(X,745,173,58,Label,Over && D.Down);
            return Over && D.Down;
        };
        const bool GoW = Hold(42,TEXT("A   서쪽으로")) || D.Key(EKeys::A) || D.Key(EKeys::Left);
        const bool GoE = Hold(1385,TEXT("D   동쪽으로")) || D.Key(EKeys::D) || D.Key(EKeys::Right);
        const int Dir = int(GoE)-int(GoW);
        if ((Leg==1 || Leg==2 || Leg==4) && !Stop)
        {
            Speed = FMath::FInterpConstantTo(Speed,Dir*340.f*D.DriveScale,Dt,(Dir ? 820.f : 1250.f)*D.DriveScale);
            Cart = FMath::Clamp(Cart+Speed*Dt,-Dock,Dock);
            if (Cart==Dock || Cart==-Dock)
            {
                if ((Cart==Dock && Speed>0) || (Cart==-Dock && Speed<0)) Speed = 0;
                if (Cart==-Dock && (Leg==1 || Leg==4)) Advance(Leg+1);
                else if (Cart==Dock && Leg==2) Advance(3);
            }
        }
        const float Y = Cart - (Probe>0 ? 20*FMath::Sin(Pi*Probe/0.85f) : 0);
        const float Scan = FMath::Sin(Clock*5.8f);
        const uint32 Signal = Stop ? 0xff4c3c : 0x39f5c2;
        const uint32 Base = 0x2b3e53, Slate = 0x506579, Paper = 0xdce6e7, Deep = 0x172438;
        const uint32 Yellow = 0xffa540;
        const FVector Eye(-1140,-170,714);
        const FVector Aim(-65,0,-10);
        D.Camera(Eye,Aim,58);
        const auto B = [&](float X,float Pos,float Z,float A,float L,float H,uint32 Color,float Turn=0.f)
        {
            D.Box(FVector(X,Pos,Z),FVector(A,L,H),Color,Turn);
        };

        // Floating test bench. The lane, scale, safety rails and bins share one coordinate frame.
        B(0,0,-126,8000,8000,8,0x152738);
        B(12,0,-99,518,1120,42,0x0b1927);
        B(16,0,-54,522,1112,78,Base);
        B(16,0,-45,526,1118,6,0x42cdb2);
        B(16,0,-10,532,1120,22,Slate);
        B(16,0,-2,526,1114,8,0x90a9b7);
        for(int I=-8;I<=8;++I)
        {
            for (int S : {-1,1}) B(S*160,I*64,2.5f,127,62.5f,2,0x708a9e);
            B(-247,I*64,-42,8,39,17,Deep);
            B(-252,I*64,-42,3,24,4,I%2 ? 0x5b7d92 : Jade);
        }
        B(0,0,3,180,1090,4,Base);
        B(0,0,5.5f,119,1084,2,0x42566c);
        for(int S : {-1,1})
        {
            B(S*53,0,8,10,1072,4,Deep);
            B(S*53,0,10,4,1072,3,Paper);
            B(S*85,0,6,4,1080,4,Yellow);
            B(S*210,0,6,6,1076,5,Base);
            for(int I=-16;I<=16;++I) B(S*69,I*32.f,6,I%4 ? 9:21,2,2,Paper);
        }
        for(int I=-11;I<=11;++I) B(0,I*42,7,3,22,2,0x87a6b0);
        for(int I=-1;I<=1;++I)
        {
            B(0,I*Dock,7,156,7,2,Paper);
            B(-137,I*Dock,5,72,83,4,Deep);
            const uint32 Ink = I==0 ? Paper : I>0 ? Sample : Jade;
            // Painted letters on the floor, visible from the camera above -X.
            if (I==1)
            {
                B(-137,Dock-15,8,42,6,2,Ink);
                for(int J=-1;J<=1;++J) B(-137+J*18,Dock,8,6,34,2,Ink);
            }
            else for(int J=-1;J<=1;++J)
            {
                B(-137,I*Dock+J*20,8,42,6,2,Ink,(I==0 ? 0:11)*J);
                B(I==0 ? -129 : -143,I*Dock+(I==0 ? 10:8)*J,8,35,6,2,Ink,(I==0 ? 36:-28)*J);
            }
        }
        // Fixed service fence with lamps, twin transfer docks and safety posts.
        for(int I=-6;I<=6;++I)
        {
            B(247,I*82,33,10,10,58,Base);
            B(247,I*82,58,12,12,10,Yellow);
        }
        for(int H : {26,66}) B(247,0,H,7,994,6,Yellow);
        for(int S : {-1,1})
        {
            const float P = S*Dock;
            B(147,P,14,115,132,22,Deep);
            B(147,P,28,107,126,15,Snow);
            B(147,P,37,96,111,7,Slate);
            B(147,P,41,81,88,3,Deep);
            B(146,P,43,71,77,2,IsBlue ? 0x3781ae : 0xc1904a);
            B(195,P,76,14,120,80,Base);
            B(184,P,80,9,109,60,0x334d61);
            B(178,P,98,5,97,5,S>0 ? Sample : Jade);
            for(int J : {-1,1})
            {
                B(135,P+J*56,51,78,7,29,Paper);
                B(125,P+J*56,65,35,8,4,Yellow);
                B(J*134,S*506,13,39,37,18,Deep);
                D.Cyl({J*134.,S*506.,36},12,46,Yellow);
                D.Cyl({J*134.,S*506.,46},12.2f,10,Deep);
                D.Cyl({J*134.,S*506.,63},11,8,Jade);
            }
            for(int I=-3; I<=3; ++I) B(I*21,S*471,7,14,37,2,Yellow,24);
        }

        // Inspection box and test plate sit off the rail once cleared.
        if (!IsBlue)
        {
            B(152,Dock-133,5,98,80,2,Deep);
            B(CaseX,Dock-133,14,76,56,14,0xb4bec4);
            for(int S : {-1,1})
            {
                B(CaseX+S*35,Dock-133,34,6,56,40,0xa9b7bd);
                B(CaseX,Dock-133+S*25,34,69,6,40,0xc9d5d9);
                B(CaseX+S*35,Dock-133,47,8,58,7,Yellow);
            }
            B(PlateX,Dock-94,34,90,8,44,Snow);
            B(PlateX,Dock-94,55,90,9,6,Deep);
            B(PlateX,Dock-94,60,90,9,4,Gold);
        }
        B(0,Y,8,129,117,2,0x152334);
        for (int S : {-1,1})
        {
            B(S*51,Y,22,21,96,27,Deep);
            for(int J : {-1,1})
            {
                B(S*63,Y+J*31,21,5,23,21,Slate);
                D.Box({S*66.,Y+J*31.,21},{3,16,4},Snow,0,0,-Y*5);
            }
        }
        B(0,Y,29,116,100,24,0x0d4357);
        B(0,Y,42,125,100,12,Yellow);
        B(0,Y,56,121,94,22,Paper);
        B(0,Y,68,114,86,7,Snow);
        B(0,Y,72,86,73,4,Base);
        B(-62,Y,54,5,73,12,Deep);
        for(int J=0;J<7;++J) B(-65,Y-27+9*J,55,3,6,7,(Leg>J || FMath::Abs(Speed)>0) ? Jade:0x477186);
        B(0,Y-51,47,66,7,22,Deep);
        for(int J : {-1,1}) B(J*16,Y-55,48,18,3,7,Signal);
        D.Cyl({48.,Y+30.,80},8,19,Deep);
        D.Cyl({48.,Y+30.,94},7,11,Signal);
        for(int J : {-1,1}) B(J*18,Y-90,13,2,79,2,Signal);
        B(0,Y-90+Scan*38,14,37,3,3,Signal);

        // Arc the actual sample case between shelf and moving trolley.
        const bool Loading = Grip>0 && Leg==3;
        const float T = Ease(1-Grip/.75f);
        float SX = Leg<=3 ? 147.f : Leg==6 ? 147.f : 0.f;
        float SY = Leg<=3 ? Dock : Leg==6 ? -Dock : Y;
        float SZ = SX>0 ? 44.f : 75.f;
        if (Grip>0)
        {
            SX = 147.f*(Loading ? 1-T : T);
            SZ = 44.f+31.f*(Loading ? T : 1-T)+87*FMath::Sin(T*Pi);
        }
        B(SX,SY,SZ+22,55,49,44,Sample);
        B(SX,SY,SZ+42,58,52,7,Snow);
        B(SX,SY,SZ+49,49,43,8,Sample);
        B(SX,SY,SZ+54,16,34,3,Paper);
        B(SX-28,SY,SZ+23,3,30,13,Snow);

        // Live status. The prompt always describes the next physical action.
        D.Rect(274,107,682,52,Dark,.95f);
        D.Disc(297,133,7,Sample);
        D.Txt(316,118,IsBlue ? TEXT("17   청색") : TEXT("24   황색"),20,Snow);
        D.Txt(442,118,IsBlue && Leg==0 ? TEXT("목적지   미지정") : TEXT("목적지   W"),20,Accent);
        D.Txt(632,118,StopCase ? TEXT("감지   ON   55 cm") : StopPlate ? TEXT("감지   ON   40 cm") : TEXT("감지   OFF"),20,Stop ? 0xff9375 : Jade);
        D.Txt(936,118,FString::Printf(TEXT("%.1f m/s"),FMath::Abs(Speed)*.01f),20,Snow,1);
        const TCHAR* Msg = IsBlue ? TEXT("17번 꼬리표는 W. 작업표의 빈 목적지를 채우세요.") :
            Repair==0 ? TEXT("80 cm 정지 구역 안에 빈 함이 있습니다. 통로를 비우세요.") :
            Repair==1 ? TEXT("입력 OFF 확인 후 흰 시험판을 넣어 감지를 검사하세요.") :
            Repair==2 ? TEXT("입력 ON 확인 후 시험판을 빼세요.") : TEXT("센서 복귀 검사 중");
        if (Probe>0) Msg=TEXT("점검 모드   ·   20 cm 구동 왕복 시험");
        if (Leg==1) Msg=TEXT("A를 누른 채 빈 차를 왼쪽 W 도킹선까지 이동하세요.");
        if (Leg==2) Msg=TEXT("W 도착. D를 누른 채 오른쪽 E까지 돌아오세요.");
        if (Leg==3) Msg=Grip>0 ? TEXT("시료 고정 중") : TEXT("빈 차 왕복 완료. F로 시료를 적재하세요.");
        if (Leg==4) Msg=TEXT("시료 고정 완료. A를 누른 채 W까지 운반하세요.");
        if (Leg==5) Msg=Grip>0 ? TEXT("접수함으로 인계 중") : TEXT("W 도착. F로 시료 번호를 대조하고 인계하세요.");
        if (Leg==6) Msg=IsBlue ? TEXT("17번 인계 완료!  T로 24번의 정지 원인을 찾으세요.") : TEXT("24번 인계 완료!  센서와 운반 시험을 모두 통과했습니다.");
        D.Rect(230,745,1140,58,Dark,.97f);
        D.Rect(230,745,6,58,Warn>0 ? Gold : Jade);
        D.Txt(254,759,FString::Printf(TEXT("R7    %02d / 06"),Leg),20,Accent);
        D.Txt(440,757,Warn>0 ? Warning : FString(Msg),23,Warn>0 ? Gold : Pulse>0 || Leg==6 ? Jade : Snow);
        for(int I=0;I<6;++I) D.Rect(231+I*190,803,186,4,I<Leg ? Jade : Slate);
        D.Tip=TEXT("A · D  좌우 운전     W · E  목적지 지정     F  점검 / 적재 / 인계     T  시료 전환");
    }


    FVector Visitor = FVector(-98,50,157);
    float Bearing = -4.f, Tilt = 3.f, PlayClock = 0, Footfall = 0;
    int LastCut = -1;
    FVector Shots[3] = {FVector::ZeroVector,FVector::ZeroVector,FVector::ZeroVector};
    FVector Targets[3] = {FVector::ZeroVector,FVector::ZeroVector,FVector::ZeroVector};
    bool SavedView[3] = {false,false,false};
    bool Playing = false, Ambient = false, Reverse = false, Late = false, Viewed = false;
    void Show(FDesk& D)
    {
        const float Dt = D.Dt;
        const TCHAR* Scenes[] = {TEXT("문턱"),TEXT("부조"),TEXT("청색 창")};
        int Focus = 0;
        const bool LightPress = D.Button(42,107,249,52,Ambient ? TEXT("L   주변광 유지") : TEXT("L   작품 강조"),Ambient);
        const bool CutPress = D.Button(305,107,249,52,Reverse ? TEXT("C   창부터") : TEXT("C   문턱부터"),Reverse);
        const bool TimePress = D.Button(568,107,282,52,Late ? TEXT("T   자막 +1.25초") : TEXT("T   자막 동시"),Late);
        const bool PlayPress = D.Button(1292,107,266,52,Playing ? TEXT("Space   상영 중지") : TEXT("Space   12초 상영"),!Playing);
        const auto StopFilm = [&]()
        {
            D.Sound(-1);
            Playing = false;
            LastCut = -1;
        };
        if (LightPress || D.Hit(EKeys::L)) Ambient = !Ambient;
        if (CutPress || D.Hit(EKeys::C))
        {
            if (Playing) StopFilm();
            Reverse = !Reverse;
        }
        if (TimePress || D.Hit(EKeys::T)) Late = !Late;
        if (PlayPress || D.Hit(EKeys::SpaceBar))
        {
            if (Playing) StopFilm();
            else
            {
                PlayClock = 0.f;
                LastCut = -1;
                Playing = true;
                Viewed = false;
            }
        }
        if (Playing && PlayClock>=12)
        {
            StopFilm();
            Viewed = true;
        }

        // Keep the eye at visitor height. Separate axis checks allow sliding along the plinths.
        const auto Walkable = [](const FVector& P)
        {
            if (P.X < -302 || P.X > 982 || P.Y < -347 || P.Y > 345) return false;
            if (FMath::Abs(P.X-510)<133 && FMath::Abs(P.Y+170)<129) return false;
            if (FMath::Abs(P.X-765)<90 && FMath::Abs(P.Y-224)<89) return false;
            return true;
        };
        FVector Eye = Visitor, Look;
        float Fov = 76;
        if (!Playing)
        {
            const float Turn = float(D.Key(EKeys::E) || D.Key(EKeys::Right))-float(D.Key(EKeys::Q) || D.Key(EKeys::Left));
            Bearing += Turn*86*Dt;
            if ((D.Down || D.Right) && D.Y>165 && D.Y<733 && !D.Press)
            {
                Bearing += FMath::Clamp(D.DX,-100.f,100.f)*.19f;
                Tilt = FMath::Clamp(Tilt-D.DY*.15f,-33.f,41.f);
            }
            Bearing=FMath::UnwindDegrees(Bearing);
            const float Fwd = float(D.Key(EKeys::W) || D.Key(EKeys::Up))-float(D.Key(EKeys::S) || D.Key(EKeys::Down));
            const float RightStep = float(D.Key(EKeys::D))-float(D.Key(EKeys::A));
            const FVector Forward = FRotator(0,Bearing,0).Vector();
            const FVector Across(-Forward.Y,Forward.X,0);
            const FVector Move = (Forward*Fwd+Across*RightStep).GetSafeNormal()*Dt*254;
            const FVector Before = Visitor;
            const FVector XStep = Visitor+FVector(Move.X,0,0);
            if (Walkable(XStep)) Visitor = XStep;
            const FVector YStep = Visitor+FVector(0,Move.Y,0);
            if (Walkable(YStep)) Visitor = YStep;
            const float Distance = float(FVector::Distance(Visitor,Before));
            Footfall += Distance*.043f;
            Eye = Visitor + FVector(0,0,FMath::Sin(Footfall)*FMath::Min(1.f,Distance*.28f)*1.45f);
            Look = Eye + FRotator(Tilt,Bearing,0).Vector()*600;
            if (Distance>0.1f || Turn!=0 || D.Down) Viewed=false;
            // Frame whichever landmark is closest to the camera axis. F toggles
            // the selected shot between a user angle and the original dolly.
            const FVector Marks[] = {{-375,0,155},{1060,0,208},{489,417,216}};
            const FVector View = (Look-Eye).GetSafeNormal();
            double Best = -2;
            for (int I=0; I<3; ++I)
            {
                const double Score = FVector::DotProduct(View,(Marks[I]-Eye).GetSafeNormal());
                if (Score>Best) { Best=Score; Focus=I; }
            }
            const bool SavePress = D.Button(1216,746,342,55,
                FString::Printf(TEXT("F   %s  ·  %s"),Scenes[Focus],
                    SavedView[Focus] ? TEXT("구도 해제") : TEXT("구도 저장")),SavedView[Focus]);
            if (SavePress || D.Hit(EKeys::F))
            {
                Shots[Focus]=Eye;
                Targets[Focus]=Look;
                SavedView[Focus]=!SavedView[Focus];
                Viewed=false;
                D.Tone(SavedView[Focus] ? 5 : 2);
            }
        }
        else
        {
            const int Cut = FMath::Clamp(int(PlayClock*.25f),0,2);
            const int Shot = Reverse ? 2-Cut : Cut;
            const float Elapsed = PlayClock-Cut*4.f;
            const float T = Ease(Elapsed*.25f);
            if (Cut!=LastCut)
            {
                LastCut=Cut;
                D.Sound(Shot);
            }
            if (Shot==0)
            {
                Eye=FVector(110-131*T,78-67*T,139+19*T);
                Look=FVector(-389,0,163-10*T);
                Fov=72+5*T;
            }
            else if (Shot==1)
            {
                Eye=FVector(480+66*T,-49+166*T,165+15*T);
                Look=FVector(1052,14,219);
                Fov=62;
            }
            else
            {
                Eye=FVector(330+111*T,-76+102*T,162+12*T);
                Look=FVector(488,422,206+31*T);
                Fov=76-7*T;
            }
            if (SavedView[Shot])
            {
                Eye=Shots[Shot];
                Look=Targets[Shot];
                Fov=76-6*T;
            }
            const TCHAR* Captions[] = {TEXT("[왼편에서 두 걸음]"),TEXT("[돌 표면을 가볍게 두드리는 소리]"),TEXT("[창가에서 맑은 울림]")};
            const bool HasCaption = Elapsed >= (Late ? 1.25f : 0.f);
            D.Rect(367,716,866,82,0x070f1f,.94f);
            D.Txt(390,738,FString::Printf(TEXT("%d  /  3     %s"),Cut+1,Scenes[Shot]),23,Gold);
            if (HasCaption) D.Txt(800,737,Captions[Shot],24,Snow,.5f);
            D.Txt(1210,738,FString::Printf(TEXT("%04.1f / 12 s"),PlayClock),21,Jade,1);
            for(int N=0;N<3;++N) D.Rect(367+N*290,793,286,5,0x384656);
            for(int N=0;N<=Cut;++N) D.Rect(367+N*290,793,N<Cut ? 286.f : Elapsed*71.5f,5,Jade);
            PlayClock += Dt;
        }
        D.Camera(Eye,Look,Fov);
        // Warm gallery lamps against the blue of a harbour at night. Two light rigs
        // change the bounce on the envelope, keeping the exhibit geometry constant.
        const auto B = [&](float X,float Y,float Z,float W,float L,float H,uint32 Color,float R=0.f)
        {
            D.Box({X,Y,Z},{W,L,H},Color,R);
        };
        const uint32 Floor = Ambient ? 0x82736b : 0x3d3b45;
        const uint32 Wall = Ambient ? 0xb99b82 : 0x494156;
        const uint32 Edge = Ambient ? 0x4e3f41 : 0x1a1b2b;
        const uint32 Ink = Ambient ? 0x2d3541 : 0x101526;
        const uint32 Brass = Ambient ? 0xe4ad78 : 0x9a785e;
        const uint32 Rim = Ambient ? 0xffdf9c : 0xffbf70;
        const uint32 Cove = Ambient ? 0x957c6b : 0x393342;
        const uint32 Frame = 0x1f2531, Lamp = 0xffefd0, Blue = D.LampWarm ? 0xffbb61 : 0x83dff7;
        const float Phase = D.Time;
        B(355,0,-8,1510,866,16,Floor);
        B(355,0,465,1510,866,22,Ink);
        B(355,-431,230,1510,20,460,Wall);
        B(-390,0,230,22,866,460,Wall);
        B(1100,0,230,24,866,460,Wall);
        // Long window aperture built into the wall.
        B(-148,430,230,484,20,460,Wall);
        B(996,430,230,230,20,460,Wall);
        B(486,430,32,805,21,64,Wall);
        B(486,430,420,805,21,80,Wall);
        for(int I=-4;I<=13;++I)
        {
            const float X=I*80.f;
            B(X,0,.12f,1.1f,849,.18f,Edge);
            B(X,0,446,5,845,10,Edge);
        }
        for (int I=-4;I<=4;++I) B(355,I*90,.11f,1496,1.2f,.2f,Edge);
        for (int S : {-1,1})
        {
            B(355,S*248,.35f,1500,1.8f,.22f,Brass);
            B(355,S*414,11,1490,12,22,Edge);
            B(355,S*406,18,1490,6,4,Brass);
            B(355,S*398,423,1490,46,63,Cove);
            B(355,S*391,389,1490,29,6,Rim);
            B(355,S*280,432,1490,9,16,Frame);
            B(355,S*279,422,1490,6,5,Ambient ? Lamp : Brass);
            B(355,S*113,438,1490,13,12,Edge);
            for (int I=-1;I<=3;++I)
            {
                const float X=I*296.f;
                D.Cyl({X,113.*S,417},13,37,Frame,10);
                D.Cyl({X,113.*S,398},11,4,Lamp,10);
            }
        }
        // Door portal. A nested frame and recessed brass inlay catch the
        // available light even in low-key mode.
        for (int I=0;I<4;++I)
        {
            const float Span=211-15*I, Height=379-16*I;
            B(-342-8*I,0,Height,16,Span*2+10,12,I==1 ? Rim : Frame);
            for (int S : {-1,1}) B(-342-8*I,S*Span,Height/2,16,12,Height,I==1 ? Rim : Frame);
        }
        B(-373,0,163,10,326,327,Edge);
        for (int S : {-1,1})
        {
            B(-364,S*77,156,8,146,310,0x653f36);
            for (int I=0;I<12;++I) B(-359,S*(11+12*I),155,5,6,305,0x9e6950);
            B(-351,S*15,135,10,5,65,Gold);
            B(-364,S*269,203,19,12,134,Lamp);
            B(-354,S*269,122,25,17,29,Frame);
            B(-351,S*269,282,25,17,29,Frame);
        }
        B(-362,0,152,9,5,302,Lamp);
        B(-257,0,.6f,217,300,.7f,Edge);
        B(-202,0,1.1f,4,288,.6f,Brass);
        for(int I=0;I<3;++I) B(-310+I*23,0,1.1f,4,288,.6f,Brass);
        // Coastal skyline behind the blue window. The deep sets and nearby
        // mullions move at different rates when the visitor walks.
        B(480,1830,150,7600,25,3400,0x112955);
        for(int S : {-1,1}) B(480+1550*S,1070,220,23,1510,2100,0x112955);
        B(480,940,-155,5100,1520,38,0x286494);
        for(int I=0;I<10;++I)
            B(480,1540,10+I*47,4300,15,47.2f,0x4286ad-I*0x040806);
        D.Ball({764,1355,476},{96,22,96},0xffe9b9);
        for (int I=0;I<67;++I)
        {
            const float X = -458 + (I*733)%2310;
            const float Z = 335+(I*239)%488;
            B(X,1250,Z,I%6 ? 3.f : 6.f,4,I%6 ? 3.f : 6.f,I%3 ? Blue : Lamp);
        }
        for(int I=0;I<29;++I)
        {
            const float X = -508+I*74;
            const float H = 113+(I*57)%172;
            const uint32 Hue = I%2 ? 0x163761 : 0x102845;
            B(X,1120,H*.5f-100,73,48,H+80,Hue);
            B(X+8,1120,H-53,36,41,43,Hue);
            for (int J=0;J<4;++J)
                B(X+(J%2 ? 15 : -15),1095,H-85-J*17,11,4,6,I%3 ? 0x91c4e2 : Gold);
        }
        for(int I=0;I<27;++I)
            B(-190+(I*773)%1340,712+(I*71)%187,-10+(I*13)%29,96,5,2+FMath::Sin(Phase*1.7f+I),0x4a9acd);
        for (int I=0;I<=6;++I)
        {
            const float X = 93+I*131;
            B(X,417,219,15,29,332,Ink);
            B(X,402,219,3,3,320,Blue);
            B(X,322,.54f,14,170,.42f,Edge);
        }
        B(486,410,64,799,50,10,Frame);
        B(486,393,70,798,22,7,Blue);
        B(486,417,309,793,31,8,Frame);
        B(486,417,379,793,34,10,Ink);
        // Broken shafts of cool light reach into the room from the window.
        for(int I=0;I<6;++I)
        {
            B(155+I*131,340,.52f,102,135,.45f,D.LampWarm ? (Ambient ? 0xc79968 : 0x895944) : (Ambient ? 0x878995 : 0x455e7c));
            B(155+I*131,255,.52f,97,24,.45f,D.LampWarm ? (Ambient ? 0xab886b : 0x6c4d44) : (Ambient ? 0x837c7c : 0x414c60));
            B(155+I*131,223,.52f,92,15,.45f,D.LampWarm ? (Ambient ? 0x947c6b : 0x514344) : (Ambient ? 0x827678 : 0x3f4552));
        }

        // Carved relief: stacked strips create real ridges, a gilt sun and a
        // blue escarpment. The backing, edge lips and shadow reveal stay visible.
        B(1080,0,217,12,637,365,Edge);
        B(1069,0,217,15,609,340,Brass);
        B(1058,0,217,14,600,332,0x253e58);
        D.Ball({1048,-101,269},{21,91,91},0xffc878);
        for(int I=-24;I<=24;++I)
        {
            const float Y = I*12;
            const float Ridge = 145+38*FMath::Sin(I*.266f)+12*FMath::Sin(I*.64f);
            const float Tide  = 69+25*FMath::Sin(I*.245f+1);
            const float Hill = 102+29*FMath::Cos(I*.31f);
            B(1032,Y,56+Ridge*.5f,16,11,Ridge,I%2 ? 0xbe7751 : 0xcf935e);
            B(1015,Y,56+Hill*.5f,20,11,Hill,I%2 ? 0x528896 : 0x609daa);
            B(1002,Y,56+Tide*.5f,14,11,Tide,I%2 ? 0x265769 : 0x367083);
            B(994,Y,57+Tide,4,11,3,Lamp);
        }
        for (int I : {-1,1}) B(1039,I*330,218,14,8,326,Blue);
        B(1010,0,25,125,650,50,Frame);
        B(1008,0,52,126,650,4,Brass);
        B(943,0,42,5,616,7,Blue);
        // Three deep-set compositions on the west wall.
        for(int I=0;I<3;++I)
        {
            const float X = 28+I*321;
            B(X,-411,211,218,24,286,Edge);
            B(X,-394,211,205,12,274,Brass);
            B(X,-386,211,193,9,261,I==1 ? 0x24596b : 0x98483e);
            D.Ball({X+(I-1)*37.,-379,253},{49,11,49},Lamp);
            for(int K=-4;K<=4;++K)
            {
                const float H = 77+43*FMath::Sin(K*.58f+I*1.6f);
                B(X+K*20,-375,85+H/2,18,11,H,I==1 ? 0x55b2bb : 0xe39857);
            }
            B(X,-383,52,52,7,19,Snow);
        }
        // Twisting bronze and malachite sculpture, individually rotated fins.
        B(504,-166,1.3f,222,210,1.5f,Ink);
        B(510,-170,32,175,175,61,Frame);
        B(510,-170,61,179,179,6,Brass);
        B(510,-170,67,176,176,7,0xd8c4a5);
        B(421,-170,38,3,61,23,0xf1d9b9);
        for(int I=0;I<21;++I)
        {
            const float T = I/20.f;
            const float Height = 76+T*228;
            const float Span = 101+46*FMath::Cos(T*7.8f);
            const float Curl = 164*T-25;
            const float X = 510+27*FMath::Sin(T*5.7f);
            const float Y = -170+36*FMath::Sin(T*6.28f);
            B(X,Y,Height,Span,50,10,I<11 ? 0x418e94 : 0xe08442,Curl);
            B(X,Y,Height+5,Span+1,51,2,I<11 ? 0x81dfd1 : Lamp,Curl);
        }
        B(765,224,1.3f,138,137,1.5f,Ink);
        B(765,224,48,119,119,94,Frame);
        B(765,224,96,121,121,6,Brass);
        D.Cyl({765,224,108},36,17,0x3f4b5e);
        D.Ball({765,224,151},{47,47,47},0x6fcbd3);
        D.Ball({732,210,176},{10,11,11},Lamp);
        if (!Playing)
        {
            // North-up floor plan, with position and the actual viewing direction.
            D.Rect(41,578,167,223,0x0c1424,.88f);
            D.Rect(67,600,114,178,0x263644);
            D.Rect(86,601,76,5,Gold);
            D.Rect(179,629,4,91,Blue);
            D.Rect(104,775,43,4,Snow);
            D.Rect(90,658,21,20,Brass);
            D.Disc(153,638,7,0x6eb0b3);
            const float PX = float(124+Visitor.Y*.133f);
            const float PY = float(776-(Visitor.X+380)*.116f);
            for (int I : {-1,1})
            {
                const float A = FMath::DegreesToRadians(Bearing+I*32.f);
                D.Line(PX,PY,PX+FMath::Sin(A)*19,PY-FMath::Cos(A)*19,Jade,2.5f);
            }
            D.Disc(PX,PY,5,Jade);
            D.Rect(517,750,566,48,0x0c1424,.89f);
            const FString Label = FString::Printf(TEXT("%02d    %s"),Focus+1,Scenes[Focus]);
            if (Viewed) D.Txt(800,760,TEXT("상영 완료   ·   한 조건만 바꾸고 다시 보세요."),21,Jade,.5f);
            else
            {
                D.Txt(539,760,Label,21,Gold);
                D.Txt(1058,760,SavedView[Focus] ? TEXT("상영 때 저장한 구도를 씁니다.") : TEXT("마우스로 끌어 구도를 잡으세요."),20,Snow,1);
            }
        }
        D.Tip=TEXT("WASD  걷기    Q · E  회전    F  구도    L  조명    C  순서    T  자막    Space  상영 / 중지");
    }
};
