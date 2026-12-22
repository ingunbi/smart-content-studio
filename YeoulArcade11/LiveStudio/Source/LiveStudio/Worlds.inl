// Arcade 02 / 03. UE units are cm. Both games use world-space tests, not HUD sprites.
struct FWorlds
{
    static constexpr uint32 White=0xF7F8F6, Mint=0x65FDD3, InkBlue=0x0E1F30,
                            Sun=0xFFCB5A, Red=0xFF5B65, Sky=0x84CEFF;
    int Score=0,Count=0,Chain=0;
    bool Ready=false,Ended=false;
    FRandomStream Dice{0};
    float Notice=0;
    FString Report;
    uint32 Tint=Mint;
    void Say(const FString& Text,uint32 Color,float Seconds=1.15f)
    {
        Report=Text; Notice=Seconds; Tint=Color;
    }
    static float Ease(float T)
    {
        T=FMath::Clamp(T,0.f,1.f);
        return T*T*(3.f-2.f*T);
    }
    void Panel(FDesk& D,float Left,float Limit,int Goal,const TCHAR* Unit)
    {
        const uint32 TimeInk=Left<=10?0xFF9B86:White;
        D.Rect(40,102,1520,62,InkBlue,.94f);
        D.Rect(40,160,1520,5,0x354D64);
        D.Rect(40,160,1520*FMath::Clamp(Left/Limit,0.f,1.f),5,Left<=10?Red:Mint);
        D.Txt(62,116,FString::Printf(TEXT("%02d:%02d"),FMath::CeilToInt(Left)/60,FMath::CeilToInt(Left)%60),29,TimeInk);
        D.Txt(214,117,FString::Printf(TEXT("%s  %d / %d"),Unit,Count,Goal),26,White);
        for(int I=0;I<Goal;I++)
        {
            D.Rect(400+I*40,126,32,12,I<Count?Mint:0x34516A);
            if(I==Count)D.Rect(400+I*40,126,32,12,Mint,.18f+.1f*FMath::Sin(D.Time*6));
        }
        if(Chain>0){
            D.Txt(1000,117,FString::Printf(TEXT("%d연속"),Chain),24,Sun,.5f);
            for(int I=0;I<3;++I){
                const uint32 Level=I<Chain?Sun:0x456076;
                D.Line(1040+I*13,123,1047+I*13,130,Level,4);
                D.Line(1047+I*13,130,1040+I*13,137,Level,4);
            }
        }
        D.Txt(1534,114,FString::Printf(TEXT("%d 점"),Score),31,White,1);
    }
    void Wrap(FDesk& D,float Left,int Goal,const TCHAR* Unit)
    {
        if(Ended || (Count<Goal && Left>0))return;
        Ended=true;
        const int Bonus=Count>=Goal?FMath::FloorToInt(Left)*12:0;
        Score+=Bonus;
        D.Finish(Count>=Goal,Score,Bonus?
            FString::Printf(TEXT("최고 %d연속  ·  격파 %d회  ·  드리프트 %d건  ·  시간 +%d"),PeakChain,Leaps,DriftJobs,Bonus):
            FString::Printf(TEXT("%s %d / %d  ·  최고 %d연속  ·  격파 %d회"),Unit,Count,Goal,PeakChain,Leaps));
    }

    // Lanes are along Y, spaced 176 cm on the X axis.
    int DropLaneOld=0,Lane=0,Facing=1,DropSide=-1,DropLane=0,PickupLane=0,GoldLane=1;
    float XCar=0,YCar=0,Velocity=0,PickupY=250,GoldY=0,LegTime=0;
    float Sprint=0,Cooldown=0,Stun=0,Safe=0,CatchAge=3,HitAge=3;
    float PhaseD[3]={},PatrolTime=0;
    bool Loaded=false,Valuable=false,Clean=true;
    int Job=17,Golden=0,Leaps=0;
    float Pulse=0,GridTime=0,ShieldAge=10,LastLeap=10;
    bool Charge=false,Fragile=false,CloseLeap=false;
    float BurstX=0,BurstY=0,DashStartY=0,DashStartX=0,TapAge=1;
    int TapDir=0,PeakChain=0,LeapPoints=0,DashDir=0,Passed=0;
    float Buffer=0,Drift=0,DriftRest=0,SkidAge=1,RollOut=0;
    int SkidSign=0,BurstDir=1,DeliveryValue=0;
    bool WasGold=false,RunningClock=false,StyleThisLeg=false,SteeringHeld=false;
    int DriftJobs=0;
    float RaceClock=0,RewardAge=2,SkidCue=0;
    int ReadyDirection=0;
    struct FTrackSample {
        float X=0,Y=0,Age=1;
        uint32 Color=0;
    };
    FTrackSample Tire[34];
    int TraceAt=0;
    struct FDebris {
        float X=0,Y=0,Age=2;
        int Forward=1;
    };
    FDebris Scrap[4];
    bool GoldRoute()const {return Count>=2 && Lane==GoldLane;}
    int DashAim()const {
        if(Loaded)return DropSide;
        // Prefer the current lane. Only steer to the nearer pickup between lanes.
        const bool AimGold=GoldRoute() || (Count>=2 && Lane!=PickupLane &&
                        FMath::Abs(GoldY-YCar)<FMath::Abs(PickupY-YCar));
        return (AimGold?GoldY:PickupY)>YCar?1:-1;
    }
    void Robot(FDesk& D)
    {
        const float Dt=D.Dt,Now=D.Time;
        // Let the player read the track before committing to a run. Only the
        // race clock gains time. Animation and collision clocks never reverse.
        const uint32 Dark=0x0D2133,WhiteJet=0xE7F6FD,Cyan=0x2FD8FB;
        constexpr float Track=176.f,End=534.f;
        if(!Ready)
        {
            Ready=true; Dice.Initialize(D.Seed);
            for(float& Phase:PhaseD)Phase=Dice.FRandRange(0.f,6.28f);
        }
        const auto TickDown=[&](float& Timer){Timer=FMath::Max(0.f,Timer-Dt);};
        TickDown(Sprint);TickDown(Cooldown);TickDown(Stun);TickDown(Safe);TickDown(Notice);
        TickDown(Pulse);TickDown(Buffer);TickDown(Drift);TickDown(DriftRest);TickDown(RollOut);
        TickDown(SkidCue);
        RewardAge+=Dt;
        CatchAge+=Dt;HitAge+=Dt;LegTime+=Dt;ShieldAge+=Dt;LastLeap+=Dt;SkidAge+=Dt;
        for(auto& Part:Scrap) Part.Age+=Dt;
        for(auto& Mark:Tire) Mark.Age+=Dt;
        // The input and rendering paths use the exact same six controls. A
        // press must begin on a steering button, so dragging off the start
        // screen won't start the race. Taps use the keyboard's rollout too.
        struct FDrivePad { int X, Width; };
        constexpr FDrivePad Pads[]={{40,204},{256,204},{484,204},{700,204},{928,356},{1296,264}};
        constexpr int PadTop=746,PadHeight=68;
        const auto OnPad=[&](int I){return D.Over(Pads[I].X,PadTop,Pads[I].Width,PadHeight);};
        if(D.Press)SteeringHeld=OnPad(0)||OnPad(1);
        else if(!D.Down)SteeringHeld=false;
        const bool DashRequested=D.Hit(EKeys::SpaceBar)||(D.Press&&OnPad(4));
        // A successful break stores one pulse. Timing F trades more smash points for safety.
        if(Charge && (D.Hit(EKeys::F)||(D.Press&&OnPad(5))))
        {
            Pulse=2.65f;ShieldAge=0;Charge=false;Stun=0;Cooldown=0;
            D.Fx(EFeel::Glow,.92f,1.14f);
            Say(TEXT("방전!  드론과 전기장이 멈췄어요"),Mint);
            UE_LOG(LogTemp,Display,TEXT("ARCADE|pulse|count=%d"),Count);
        }
        if(Pulse<=0 && Count>=3)GridTime+=Dt;
        const int LiveLane=(int(GridTime/3.6f)+D.Seed)%3-1;
        const float Cycle=FMath::Fmod(GridTime,3.6f);
        const bool Warning=Count>=3 && !(Passed&8) && Pulse<=0 && Cycle<1.1f;
        const bool Field=Count>=3 && !(Passed&8) && Pulse<=0 && Cycle>=1.1f && Cycle<3.10f;

        // A quick direction tap may be down AND up in the same rendered frame.
        // A chord always wins over targeting, including a one-frame press.
        const auto Input=[&](const FKey& K){return D.Key(K)||D.Hit(K);};
        const int Dir=int(Input(EKeys::D)||Input(EKeys::Right)||(SteeringHeld&&OnPad(1)))
                     -int(Input(EKeys::A)||Input(EKeys::Left)||(SteeringHeld&&OnPad(0)));
        TapAge+=Dt;
        const float Power=FMath::Clamp(D.DriveScale,.6f,1.5f);
        const float Cruise=495.f*(1.f+.08f*FMath::Min(Chain,3))*Power;
        if(Dir){
            TapAge=0;TapDir=Dir;
            if(D.Hit(EKeys::D)||D.Hit(EKeys::Right)||D.Hit(EKeys::A)||D.Hit(EKeys::Left)||(D.Press&&SteeringHeld))
                RollOut=.206f;
        }
        const int Throttle=Dir?Dir:RollOut>0?TapDir:0;
        int Shift=int(D.Hit(EKeys::W)||D.Hit(EKeys::Up)||(D.Press&&OnPad(2)))
                 -int(D.Hit(EKeys::S)||D.Hit(EKeys::Down)||(D.Press&&OnPad(3)));
        if(Dir||Shift||DashRequested)RunningClock=true;
        if(RunningClock)RaceClock+=Dt;
        auto CanSlide=[&](){
            return Stun<=0 && DriftRest<=0 && SkidCue>0 &&
                (!Throttle||Throttle==ReadyDirection) && FMath::Abs(YCar)<End;
        };
        if(Stun<=0)
        {
            if(Shift && FMath::Abs(Lane+Shift)<=1)
            {
                Lane+=Shift;
                // Snap the rear axle around at speed. Keep the slide steerable even
                // across two lanes, without extending it by spamming W and S.
                if(CanSlide())
                {
                    Drift=.46f;DriftRest=.86f;SkidAge=0;SkidSign=Shift;
                    Facing=ReadyDirection;SkidCue=0;
                    D.Fx(EFeel::Whoosh,.86f,.79f);
                    if(Notice<=0)Say(TEXT("드리프트!  장애물을 들이받으세요"),Cyan,.68f);
                    if(D.Replay)UE_LOG(LogTemp,Display,TEXT("ARCADE|drift|lane=%d|speed=%.0f"),Lane,Velocity);
                }
                else D.Fx(EFeel::Latch,.61f,Lane>0?1.12f:.95f);
            }
            if(Sprint<=0 && Dir){
                if(Facing!=Dir)Drift=0;
                Facing=Dir;
            }
            if(DashRequested && Cooldown<=.20f){
                Buffer=.24f;
                DashDir=Throttle?Throttle:TapAge<.135f?TapDir:DashAim();
            }
            if(Buffer>0 && Cooldown<=0 && Sprint<=0)
            {
                Facing=DashDir;Buffer=0;
                DashStartY=YCar;DashStartX=XCar;
                if(D.Replay)UE_LOG(LogTemp,Display,TEXT("ARCADE|dash|lane=%d|input=%d|aim=%d|y=%.0f|gold=%d"),Lane,Dir,Facing,YCar,int(!Loaded&&GoldRoute()));
                Sprint=.29f; Cooldown=D.DashDelay;RollOut=0;
                D.Fx(EFeel::Whoosh,1.f,1.22f);
            }
        }
        if(Sprint>0)Velocity=Facing*FMath::Clamp(Cruise*2.08f,970.f,1240.f);
        else if(Stun>0)Velocity=FMath::FInterpConstantTo(Velocity,0.f,Dt,920.f);
        else if(Drift>0)Velocity=Facing*FMath::Min(1030.f,Cruise*1.46f);
        else Velocity=FMath::FInterpConstantTo(Velocity,Throttle*Cruise,Dt,
                (Velocity*Throttle<0?6000.f:FMath::Abs(Velocity)>Cruise?5400.f:Throttle?2970.f:3570.f)*Power);
        const float PrevX=XCar,PrevY=YCar;
        YCar=FMath::Clamp(YCar+Velocity*Dt,-End,End);
        XCar=FMath::FInterpConstantTo(XCar,float(Lane)*Track,Dt,Drift>0?1160.f:946.f);
        if(FMath::Abs(YCar)>=End && YCar*Velocity>0)Velocity=0;
        // Briefly retain momentum after releasing the throttle so the player
        // can sequence keys instead of having to chord them on the same frame.
        if(FMath::Abs(Velocity)>=Cruise*.70f && Stun<=0 && DriftRest<=0){
            ReadyDirection=Velocity>0?1:-1;SkidCue=.28f;
        }
        if(FMath::Abs(YCar)>=End || (Dir && Dir!=ReadyDirection))SkidCue=0;
        const auto AwardSlide=[&](){
            if(StyleThisLeg||Drift<=0)return;
            StyleThisLeg=true; ++DriftJobs; Score+=180; RaceClock-=2.f; RewardAge=0;
            D.Fx(EFeel::Chime,.93f,1.55f);D.Tone(7);
            UE_LOG(LogTemp,Display,TEXT("ARCADE|style|job=%d|count=%d"),Count+1,DriftJobs);
        };
        float Motion=FMath::Min(1.94f,FMath::Abs(Velocity)/495);
        if(Motion>.01f)D.Bed(EFeel::Motor,.12f+.31f*Motion,.62f+.7f*Motion);
        if(FMath::Abs(XCar-PrevX)+FMath::Abs(YCar-PrevY)>.1f)
        {
            const auto& Last=Tire[TraceAt];
            if(Last.Age>.014f || FMath::Abs(Last.Y-YCar)+FMath::Abs(Last.X-XCar)>26){
                TraceAt=(TraceAt+1)%34;
                Tire[TraceAt]={XCar,YCar,0,Drift>0?Cyan:Sprint>0?Mint:Chain>=3?Sun:0x5B829Du};
            }
        }

        // Collisions and scoring share a single rule even where the gate meets a drone.
        bool Danger=false,InWindow=false;
        auto Hazard=[&](int Row,float Y,float Radius,bool Gate){
            if(Pulse>0 || FMath::Abs(Row*Track-XCar)>64)return;
            const float Ahead=(Y-YCar)*(Sprint>0?Facing:Throttle?Throttle:TapAge<.135f?TapDir:DashAim());
            if(Ahead>0 && Ahead<245) Danger=true;
            if(Ahead>Radius && Ahead<=Radius+130)InWindow=true;
            if(FMath::Abs(Y-YCar)>Radius)return;
            if(Sprint>0 || Drift>0)
            {
                const int Bit=1<<(Gate?3:Row+1);
                if(!(Passed&Bit))
                {
                    LastLeap=0;Passed|=Bit;++Leaps;Charge=true;
                    const float Gap=(Y-DashStartY)*Facing;
                    CloseLeap=Sprint>0 && Gap>=Radius-38 && Gap<=Radius+130 && FMath::Abs(DashStartX-Row*Track)<66;
                    BurstX=Row*Track;BurstY=Y;BurstDir=Facing;
                    Scrap[Gate?3:Row+1]={BurstX,BurstY,0,Facing};
                    LeapPoints=(Gate?140:100)+(CloseLeap?150:0);
                    Score+=LeapPoints;AwardSlide();
                    Cooldown=Sprint;
                    D.Fx(EFeel::Bump,.79f,1.43f);
                    if(CloseLeap){
                        D.Fx(EFeel::Glow,.86f,1.28f);
                        D.Tone(6);
                    }
                    D.Fx(EFeel::Chime,.8f,CloseLeap?1.55f:1.26f);
                    Say(CloseLeap?TEXT("아슬아슬!  +150  ·  돌진과 F 충전"):
                        Gate?TEXT("전기장 격파!  돌진과 F 충전"):TEXT("드론 격파!  돌진과 F 충전"),Sun);
                    UE_LOG(LogTemp,Display,TEXT("ARCADE|leap|count=%d|gate=%d|perfect=%d"),Leaps,int(Gate),int(CloseLeap));
                }
                Safe=FMath::Max(Safe,.45f);
            }
            else if(Safe<=0)
            {
                Stun=.24f;Safe=1.48f;HitAge=0;Chain=0;Clean=false;Buffer=RollOut=0;
                Cooldown=SkidCue=0;
                Velocity=YCar>Y?210.f:-210.f;
                D.Fx(EFeel::Bump,1.1f,.73f);
                const bool Cracked=Loaded&&Fragile;
                Fragile=false;
                Say(Cracked?TEXT("충격으로 금색 보너스 소멸!  배달은 가능해요"):
                    Gate?TEXT("감전!  차선 변경 또는 Space"):TEXT("충돌!  닿기 직전에 Space"),0xFF9A88,1.35f);
            }
        };
        if(Field) Hazard(LiveLane,0,48,true);
        // Broken obstacles stay down until delivery, including an electric lane
        // whose next warning would otherwise start while the player is on it.
        const int Enemies=Count>=4?3:Count>=2?2:1;
        if(Pulse<=0)PatrolTime+=Dt;
        float DronePos[3]={};
        for(int I=0;I<Enemies;I++)
        {
            const int Row=I==0?1:I==1?-1:0;
            const float Phase=PatrolTime*(.86f+.17f*I)+PhaseD[I];
            DronePos[I]=381.f*FMath::Sin(Phase);
            if(!(Passed&(1<<(Row+1))))Hazard(Row,DronePos[I],74,false);
        }
        const auto Near=[&](int Row,float Y,float Radius){
            return FMath::Abs(XCar-Row*Track)<58 && FMath::Abs(YCar-Y)<Radius;
        };
        bool Choice=Count>=2;
        if(Stun<=0 && !Loaded && (Near(PickupLane,PickupY,68) || (Choice&&Near(GoldLane,GoldY,68))))
        {
            Valuable=Choice&&Near(GoldLane,GoldY,68);
            Loaded=true; CatchAge=0;AwardSlide();
            Fragile=Valuable;
            if(!Valuable)Cooldown=FMath::Min(Cooldown,Sprint);
            Job=Valuable?24:17;
            D.Fx(EFeel::Latch,1.12f,Valuable?1.4f:1.f);
            D.Tone(Valuable?5:3);
            Say(Valuable?TEXT("무사고로 배달하면 점수 두 배!"):TEXT("시료 고정!  돌진 충전"),Valuable?Sun:Mint);
            UE_LOG(LogTemp,Display,TEXT("ARCADE|pickup|job=%d|drop=%d,%d"),Job,DropLane,DropSide);
        }
        if(Loaded && Near(DropLane,DropSide*End,79) && Stun<=0)
        {
            AwardSlide();StyleThisLeg=false;SkidCue=0;
            Loaded=false;++Count;
            if(Fragile)++Golden;
            Chain=Clean?Chain+1:0;
            const int Points=(200+FMath::Max(Chain-1,0)*40+FMath::Max(0,100-int(LegTime*18)))*(Fragile?2:1);
            PeakChain=FMath::Max(PeakChain,Chain);Score+=Points;
            DeliveryValue=Points;WasGold=Fragile;
            D.Fx(EFeel::Win,.83f,1.f+FMath::Min(Chain,6)*.05f);
            D.Fx(EFeel::Stamp,.82f,.82f);
            Say(Chain?FString::Printf(TEXT("무사고 %d연속!  최고 속도 +%d%%"),Chain,FMath::Min(Chain,3)*8):
                FString::Printf(TEXT("배달 완료!   +%d"),Points),Sun);
            LegTime=0;Clean=true;Sprint=Drift=DriftRest=RollOut=0;TapAge=1;Fragile=Valuable=false;Buffer=0;Passed=0;
            Safe=FMath::Max(Safe,.23f);SkidAge=1;
            Choice=Count>=2;
            PickupLane=Count==1?1:Dice.RandRange(-1,1);
            if(Count>=2&&PickupLane==DropLane)PickupLane=PickupLane==1?-1:PickupLane+1;
            GoldLane=PickupLane==1?-1:PickupLane+1;
            PickupY=DropSide*Dice.FRandRange(93.f,271.f);
            GoldY=-DropSide*Dice.FRandRange(90.f,262.f);
            DropLaneOld=DropLane;DropSide=-DropSide;DropLane=Count==1?0:Dice.RandRange(-1,1);
            UE_LOG(LogTemp,Display,TEXT("ARCADE|delivery|count=%d|score=%d|next=%d,%.0f|gold=%d,%.0f"),
                Count,Score,PickupLane,PickupY,GoldLane,GoldY);
        }

        // Camera and world labels share the same small, decaying kick.
        const float Kick=6.f*BurstDir*FMath::Cos(LastLeap*47.f)*FMath::Exp(-LastLeap*19.f)
                        -4.f*Facing*FMath::Cos(HitAge*49.f)*FMath::Exp(-HitAge*19.f);
        const FVector Eye(-1220,Kick,1321),Aim(0,Kick,41);
        D.Camera(Eye,Aim,46.8f);
        const auto Screen=[&](float X,float Y,float Z){
            Z-=41.f;
            const float K=(800.f/FMath::Tan(46.8f*PI/360.f))/(1768.276f+.69f*X-.724f*Z);
            return FVector2D(800+(Y-Kick)*K,450-(.724f*X+.69f*Z)*K);
        };
        const auto B=[&](float X,float Y,float Z,float A,float L,float H,uint32 C,float R=0.f){
            D.Box({X,Y,Z},{A,L,H},C,R);
        };
        B(0,0,-168,5000,6000,12,0x0D152C);
        // Substation, grilles and a pair of high-current busbars below the track.
        for(int I=-14;I<=14;I++)
        {
            B(10,I*72,-158,1450,3,2,0x263152);
            B(I*74,0,-157,3,2600,2,0x263152);
        }
        for(int S:{-1,1})
        {
            B(20,S*626,-50,597,48,105,0x183651);
            for(int J=-5;J<=5;J++)
            {
                B(J*51,S*626,5,43,41,10,0x3A5469);
                B(J*51,S*626,12,24,5,3,(J+5)==int(Now*10)%11?White:Sky);
            }
            for(int J=-7;J<=7;J++)
            {
                B(S*304,J*81,-60,70,75,116,0x1C3354);
                B(S*305,J*81,-1,46,70,6,0x394D6A);
                B(S*304,J*81,3,4,68,4,J%3?Cyan:WhiteJet);
            }
        }
        const uint32 LoadColor=Fragile?Sun:Mint;
        for(int Row=-1;Row<=1;Row++)
        {
            const float RX=Row*Track;
            B(RX,0,-23,172,1210,51,0x162033);
            B(RX,0,0,166,1202,7,Row?0x294459:0x355666);
            for(int J=-6;J<=6;J++)
            {
                B(RX,J*89,4,111,87,3,J%2?0x3D556B:0x374C64);
                for(int S:{-1,1}) B(RX+S*40,J*89,6,16,4,2,0x7691A2);
                B(RX,J*89,6,3,40,2,0x668C9D);
            }
            for(int S:{-1,1})
            {
                B(RX+S*57,0,7,9,1173,5,0x152535);
                B(RX+S*57,0,10,4,1173,3,Row==Lane?0x9EFCF3:0x73A6BF);
                B(RX+S*75,0,6,5,1197,3,Row==Lane?Cyan:0x5187A4);
                const bool Active=Loaded && Row==DropLane && S==DropSide;
                const float SY=S*End;
                B(RX,SY,9,145,115,7,Dark);
                B(RX,SY,13,131,106,4,Active?LoadColor:0x3E5B77);
                B(RX,SY,16,117,95,3,Active?0x155457:Dark);
                for(int J:{-1,1})
                {
                    B(RX+J*66,SY,27,11,112,27,Active?LoadColor:0x58748C);
                    B(RX+J*66,SY+S*51,44,12,12,58,WhiteJet);
                    D.Cyl({RX+J*66.,SY+S*51.,80},9,16,Active?LoadColor:0x336789);
                    for(int K=0;K<2;K++)
                        B(RX+J*16,SY+S*(K*32-15),19,41,9,4,Active?White:0x547086,-J*S*34.f);
                }
                if(Active)
                {
                    for(int K=0;K<4;K++)
                    {
                        float U=FMath::Fmod(Now*1.3f+K*.25f,1.f);
                        for(int J:{-1,1})B(RX+J*12,SY-S*(71+U*133),14,31,8,6,K%2?White:LoadColor,-S*J*36.f);
                    }
                }
            }
        }
        // Parallel tyre ribbons follow the real driven curve, even on a double lane change.
        for(int I=0;I<33;++I)
        {
            const FTrackSample& A=Tire[(TraceAt+34-I)%34];
            const FTrackSample& T=Tire[(TraceAt+33-I)%34];
            if(T.Age>.37f || T.Age-A.Age>.093f)break;
            const float L=1.f-T.Age/.37f;
            const float Thick=(A.Color==Cyan||A.Color==Mint?6.f:3.f)*L;
            for(int Side:{-1,1})
            {
                const float XA=A.X+Side*40.f,XT=T.X+Side*40.f;
                const float W=T.Y>A.Y?Thick:-Thick;
                if(FMath::Abs(A.Y-T.Y)>.01f)
                    D.Face({XA-W,A.Y,17},{XA+W,A.Y,17},{XT+W,T.Y,17},{XT-W,T.Y,17},A.Color);
            }
        }
        // A violet line across one lane charges for 1.1 seconds before it arcs.
        if((Warning||Field) && !(Passed&8))
        {
            const float U=LiveLane*Track;
            const uint32 ChargeInk=Field?0xFF4F86:0xFFD66B;
            B(U,0,10,146,35,3,Dark);
            for(int S:{-1,1})
            {
                B(U+S*64,0,30,17,22,42,0x402555);
                B(U+S*64,0,59,13,20,17,ChargeInk);
                B(U+S*64,0,70,8,8,7,White);
            }
            for(int K=0;K<=10;K++)
            {
                float P=U-55+K*11;
                B(P,0,13,8,19,3,Field||K<Cycle*10?ChargeInk:0x5E4469);
                if(Field)
                {
                    float V=K%2?7.f:-7.f;
                    B(P,V,53+8*FMath::Sin(Now*22+K*1.6f),18,7,8,ChargeInk,V*6.f);
                    B(P,-V,55+6*FMath::Cos(Now*24+K*1.1f),16,4,4,White,-V*6.f);
                }
            }
        }
        // Red maintenance drones with opposed fans. A cross warns of impact.
        for(int I=0;I<Enemies;I++)
        {
            const int Row=I==0?1:I==1?-1:0;
            if(Passed&(1<<(Row+1)))continue;
            float U=Row*Track,V=DronePos[I],Z=50+FMath::Sin(6*Now+I)*5;
            D.Cyl({U,V,12},41,3,0x1B2636);
            B(U,V,Z,48,58,37,Pulse>0?0x234D66:0x941B4A);
            B(U,V,Z+12,52,62,22,Pulse>0?Sky:Red);
            for(int J:{-1,1})
            {
                B(U,V,Z+25,44,8,4,White,Pulse>0?0:J*45);
                D.Cyl({U,V+J*37.,Z+12.},16,18,InkBlue);
                B(U,V+J*37,Z+23,29,5,4,Pulse>0?Sky:Red,J*PatrolTime*780.f);
            }
            B(U-27,V,Z+3,5,51,16,InkBlue);
            B(U-30,V,Z+3,3,38,6,Pulse>0?Mint:Red);
        }
        const auto Package=[&](float X,float Y,float Z,uint32 Color,bool GoldBox)
        {
            B(X,Y,Z+22,55,49,44,Color);
            B(X,Y,Z+42,58,52,7,WhiteJet);
            B(X,Y,Z+49,49,43,8,Color);
            B(X,Y,Z+54,27,27,3,Dark,45);
            B(X,Y,Z+56,13,13,3,Color,45);
            B(X-28,Y,Z+23,3,32,14,Dark);
            for(int J=-1;J<=1;J++) B(X-30,Y+J*8,Z+23,2,3,10,White);
            if(GoldBox)B(X,Y,Z+58,7,7,3,White,45);
        };
        const auto LabelAt=[&](float X,float Y,float Z,const FString& S,uint32 C)
        {
            FVector2D P=Screen(X,Y,Z);
            float U=FMath::Clamp(float(P.X),101.f,1499.f),V=FMath::Clamp(float(P.Y),178.f,694.f);
            D.Rect(U-66,V,132,34,Dark,.97f);
            D.Rect(U-66,V,4,34,C);
            D.Txt(U,V+6,S,21,C,.5f);
        };
        if(!Loaded)
        {
            for(int K=0;K<(Choice?2:1);K++)
            {
                const float X=Track*(K?GoldLane:PickupLane),Y=K?GoldY:PickupY;
                const uint32 C=K?Sun:Mint;
                D.Cyl({X,Y,12},52,4,C,24);D.Cyl({X,Y,15},45,3,Dark,24);
                Package(X,Y,29+9*FMath::Sin(4*Now),C,K==1);
                for(int I=0;I<6;I++)
                {
                    float T=I*PI/3+Now*1.7f;
                    B(X+47*FMath::Cos(T),Y+47*FMath::Sin(T),43+19*FMath::Cos(T*2),5,5,5,C,Now*80);
                }
                LabelAt(X,Y,147,K?TEXT("무사고 ×2"):Choice?TEXT("돌진 충전"):TEXT("시료"),C);
            }
        }
        else LabelAt(DropLane*Track,DropSide*End,147,TEXT("출구"),LoadColor);
        // Same lane selection, edge and tap rules as the actual dash.
        const int Arrow=Sprint>0?Facing:Throttle?Throttle:TapAge<.135f?TapDir:DashAim();
        if(Sprint<=0 && Stun<=0){
            const uint32 Trail=Cooldown>0?0x90AABC:InWindow?Sun:Mint;
            const float Space=End-Arrow*YCar;
            for(int K=0;K<4;++K){
                float L=90+K*49+FMath::Fmod(Now*59.f,24.f);
                if(L>Space-18)break;
                for(int J:{-1,1}){
                    B(Lane*Track+J*12,YCar+L*Arrow,21,35,12,6,Dark,-J*Arrow*35.f);
                    B(Lane*Track+J*12,YCar+L*Arrow,26,31,7,4,Trail,-J*Arrow*35.f);
                }
            }
        }
        // Keep the plough at bumper height for a ram. The suspension lifts only
        // a little, then compresses under the weight of a captured sample.
        const float Jump=Sprint>0?FMath::Sin(PI*Sprint/.29f):0.f;
        const float Knock=FMath::Exp(-6.f*HitAge)*FMath::Sin(29.f*HitAge);
        const float Press=FMath::Exp(-9.f*CatchAge)*FMath::Sin(24.f*CatchAge);
        const float CX=XCar, CY=YCar+Knock*14.f;
        const float WheelZ=Jump*14.f;
        const float Z=WheelZ-FMath::Abs(Knock)*5.f-Press*6.f;
        const uint32 Plate=Stun>0?Red:Drift>0?Cyan:Sprint>0?Mint:0xFFB231;
        B(CX,YCar,16,124,104,2,0x162536);
        const int Nose=(Sprint>0 || Drift>0)?Facing:Arrow;
        if(Sprint>0 || Drift>0)
        {
            for(int I=-1;I<=1;I++)
            {
                const float Width=(I?58.f:92.f)+13.f*FMath::Sin(Now*56.f+I);
                B(CX+I*25,CY-Facing*(Width*.5f+42),Z+36,9,Width,7,I%2?Plate:White);
            }
        }
        const int32 AxleStart=D.Vertices.Num();
        for(int S:{-1,1})
        {
            B(CX+S*51,CY,WheelZ+23,21,96,27,Dark);
            for(int J:{-1,1})
            {
                const FVector Hub(CX+S*61.,CY+J*30.,WheelZ+25.);
                const float Spin=-YCar/14.f;
                const auto RimPoint=[](float A){return FVector(0,14*FMath::Cos(A),14*FMath::Sin(A));};
                const FVector Outer(S*7.,0.,0.);
                for(int K=0;K<12;K++)
                {
                    const FVector P=Hub+RimPoint(Spin+K*PI/6),Q=Hub+RimPoint(Spin+(K+1)*PI/6);
                    D.Face(P-Outer,Q-Outer,Q+Outer,P+Outer,K%2 ? Dark : 0x203349);
                    D.Face(P+Outer,Q+Outer,Hub+Outer,Hub+Outer,0x547086);
                }
                D.Box(Hub+Outer+FVector(S*1.,0.,0.)+RimPoint(Spin)*.32,{3,16,5},White,0,0,-Spin*180/PI);
            }
        }
        B(CX,CY,Z+31,116,100,24,0x133749);
        B(CX,CY,Z+42,125,100,12,Plate);
        B(CX,CY,Z+56,121,94,22,WhiteJet);
        B(CX,CY,Z+68,114,86,7,White);
        B(CX,CY,Z+72,86,73,4,Dark);
        B(CX-62,CY,Z+54,5,73,13,Dark);
        for(int J=0;J<7;++J)B(CX-65,CY-27+9*J,Z+55,3,6,7,J<int(7*Motion)||J<1?Mint:0x477186);
        B(CX,CY+Nose*51,Z+47,66,7,22,Dark);
        for(int J:{-1,1})
        {
            B(CX+J*16,CY+Nose*55,Z+48,18,3,7,Mint);
            if(!Loaded)B(CX+J*12,CY,Z+76,32,10,5,Plate,-J*Nose*30.f);
            D.Cyl({CX+J*46.,CY-Nose*33.,Z+75.},6,11,Dark);
            D.Cyl({CX+J*46.,CY-Nose*33.,Z+84.},6,9,Plate);
            if(Sprint>0||Drift>0){
                B(CX+J*30,CY+Nose*63,Z+35,67,13,28,Plate,-J*Nose*18.f);
                B(CX+J*30,CY+Nose*68,Z+48,66,6,5,White,-J*Nose*18.f);
            }
        }
        if(Loaded)Package(CX,CY,Z+75+54*(1-Ease(CatchAge/.26f)),LoadColor,Valuable);
        const float Bank=SkidSign*FMath::Sin(PI*FMath::Min(1.f,SkidAge/.42f));
        if(FMath::Abs(Bank)>.001f)
        {
            const FVector Pivot(CX,CY,Z+35.f);
            const FQuat Slip=FRotator(Bank*5,-Nose*Bank*25,0).Quaternion();
            for(int32 I=AxleStart;I<D.Vertices.Num();++I)
                D.Vertices[I]=Pivot+Slip.RotateVector(D.Vertices[I]-Pivot);
        }
        if(Safe>0 || Sprint>0)
        {
            for(int K=0;K<12;K++)
            {
                float T=Now*3.5f+K*PI/6;
                B(CX+83*FMath::Cos(T),CY+83*FMath::Sin(T),Z+45+19*FMath::Sin(3*T),
                    5,21,6,Stun>0?Red:Mint,T*180/PI);
            }
        }
        auto Spark=[&](float X,float Y,float Age,uint32 Color)
        {
            if(Age>.54f)return;
            for(int I=0;I<14;I++)
            {
                float T=I*2*PI/14, R=Age*(I%2?220:280);
                float H=35+Age*(340+50*(I%3))-Age*Age*710;
                if(H>5) B(X+R*FMath::Cos(T),Y+R*FMath::Sin(T),H,7,7,13,
                          I%2?White:Color,Age*410);
            }
        };
        Spark(CX,CY,HitAge,Red);
        if(CatchAge<.36f && Loaded)
        {
            const float U=Ease(CatchAge/.36f);
            for(int I=0;I<12;I++){
                const float Angle=I*PI/6+U*1.03f,R=91.f-48.f*U;
                B(CX+R*FMath::Cos(Angle),CY+R*FMath::Sin(Angle),52.f+U*81.f,
                    5,19.f-14.f*U,6,I%2?LoadColor:White,Angle*180/PI);
            }
        }
        // Fragments keep their own origins so a second hit never teleports debris.
        for(int J=0;J<4;++J)
        {
            const FDebris& Part=Scrap[J];
            const float U=Part.Age;
            if(U>=.52f)continue;
            const uint32 Flash=J==3?0xFF4F86:Red;
            for(int I=0;I<10;I++){
                const float Angle=I*.628319f;
                const float R=25+U*(I%2?296:211);
                const float Alt=54+U*(253+60*(I%3))-U*U*936;
                if(Alt>8)
                    D.Box({Part.X+R*FMath::Cos(Angle),Part.Y+R*FMath::Sin(Angle)+Part.Forward*U*160,Alt},
                       {13,I%2?24.:12.,10},I%3?Flash:White,I*36+U*407,U*652,U*313);
                if(U<.21f){
                    const float Ring=45.f+U*440.f;
                    B(Part.X+Ring*FMath::Cos(Angle),Part.Y+Ring*FMath::Sin(Angle),44,
                      6,19,6,I%2?Sun:White,Angle*180/PI);
                }
            }
        }
        if(LastLeap<.67f){
            Spark(BurstX,BurstY,LastLeap,CloseLeap?Sun:Sky);
            const auto U=Screen(BurstX,BurstY,140);
            // Place the award behind the ram, clear of the robot and cargo.
            float PX=FMath::Clamp(float(U.X)-BurstDir*180,172.f,1428.f);
            float PY=FMath::Clamp(float(U.Y)-LastLeap*110.f,182.f,675.f);
            D.Rect(PX-112,PY-5,224,44,Dark,.94f);
            D.Rect(PX-112,PY-5,6,44,CloseLeap?Sun:Sky);
            D.Txt(PX,PY+1,FString::Printf(TEXT("%s  +%d"),CloseLeap?TEXT("아슬아슬"):TEXT("격파"),LeapPoints),30,CloseLeap?Sun:White,.5f);
        }
        if(Count && LegTime<.82f){
            const float X=DropLaneOld*Track,Y=-DropSide*End;
            const uint32 Reward=WasGold?Sun:Mint;
            Spark(X,Y,LegTime,Reward);
            if(LegTime<.42f)
                Package(X,Y,36+LegTime*185,Reward,WasGold);
            const FVector2D Badge=Screen(X,Y,186.f);
            const float PX=FMath::Clamp(float(Badge.X),170.f,1430.f);
            const float PY=FMath::Max(180.f,float(Badge.Y)-LegTime*54.f);
            const float Size=28.f+7.f*FMath::Sin(PI*FMath::Min(1.f,LegTime/.23f));
            D.Rect(PX-118,PY-7,236,49,Dark,.96f);
            D.Rect(PX-118,PY+40,236,4,Reward);
            D.Txt(PX,PY+16.f-Size*.5f,FString::Printf(TEXT("%s +%d"),WasGold?TEXT("금색 ×2"):TEXT("배달"),DeliveryValue),
                Size,Reward,.5f);
        }
        if(ShieldAge<.48f)
        {
            for(int I=0;I<42;++I)
            {
                const float Angle=I*PI/21, R=ShieldAge*1150;
                B(CX+R*FMath::Cos(Angle),CY+R*FMath::Sin(Angle),32,6,5+R*.13f,8,I%2?Mint:White,Angle*180/PI);
            }
        }
        const float Left=FMath::Max(0.f,float(D.TimeLimit)-RaceClock);
        Panel(D,Left,D.TimeLimit,7,TEXT("배달"));
        D.Txt(685,118,FString::Printf(TEXT("금색 %d/2   드리프트 %d/2"),FMath::Min(2,Golden),FMath::Min(2,DriftJobs)),23,Sun);
        D.Txt(1220,117,Loaded?Fragile?TEXT("금색 시료 운반 중"):TEXT("시료 운반 중"):TEXT("시료 찾기"),
              24,Loaded?LoadColor:0xA6C0D3,.5f);
        const TCHAR* RowLabel[]={TEXT("아래"),TEXT("가운데"),TEXT("위")};
        // The drift mark follows the current top speed (including streaks and
        // Blueprint Drive). A successful slide must connect with a real object.
        const float Gauge=FMath::Clamp(FMath::Abs(Velocity)/Cruise,0.f,1.f);
        const bool Glide=CanSlide()||Drift>0;
        D.Rect(40,685,1520,52,Dark,.97f);
        D.Txt(56,699,TEXT("속도"),23,White);
        D.Rect(111,704,170,13,0x36506A);
        D.Rect(111,704,170*Gauge,13,Glide?Cyan:0xA6C0D3);
        D.Rect(228,698,4,25,White);
        D.Txt(296,699,Drift>0?TEXT("드리프트!"):CanSlide()?Lane==1?TEXT("S  드리프트"):Lane==-1?TEXT("W  드리프트"):TEXT("W·S  드리프트"):
            DriftRest>0?TEXT("회전 준비 중"):TEXT("70%부터 꺾기"),22,Glide?Cyan:White);
        D.Rect(459,697,5,28,Loaded?LoadColor:Mint);
        FString Prompt;
        if(!Count && Lane!=0)Prompt=TEXT("가운데 차선으로 돌아오세요");
        else if(!Count && Loaded)Prompt=TEXT("‘왼쪽’을 길게 눌러 출구로 가세요");
        else if(Loaded)
            Prompt=FString::Printf(TEXT("%s %s 출구까지 운반하세요"),DropSide>0?TEXT("오른쪽"):TEXT("왼쪽"),RowLabel[DropLane+1]);
        else if(!Count)Prompt=YCar>PickupY?TEXT("‘왼쪽’을 길게 눌러 시료를 실으세요"):TEXT("‘오른쪽’을 길게 눌러 시료를 실으세요");
        else if(Choice)Prompt=TEXT("일반은 돌진 충전  ·  금색은 무사고 두 배");
        else Prompt=Lane==1?TEXT("위 차선의 시료를 실으세요"):
            Lane<0?TEXT("‘위 차선’을 두 번 누르세요"):
            YCar>=PickupY?TEXT("왼쪽으로 달리다 막대가 파랄 때 위로 꺾으세요"):TEXT("오른쪽으로 달리다 막대가 파랄 때 위로 꺾으세요");
        D.Txt(483,698,Prompt,24,White);
        if(Warning)
            D.Txt(1540,698,FString::Printf(TEXT("%s 차선  ·  %.1f초 뒤 전기장"),RowLabel[LiveLane+1],1.1f-Cycle),24,Sun,1);
        else if(RewardAge<1.55f){
            D.Rect(1040,685,520,52,Cyan,.22f+.18f*FMath::Max(0.f,1-RewardAge*4.f));
            D.Txt(1300,698,TEXT("드리프트 성공!    +180점    +2초"),25,Cyan,.5f);
        }
        else if(Notice>0)D.Txt(1540,699,Report,23,Tint,1);
        else D.Txt(1540,699,Field?TEXT("분홍 전기장을 피하거나 돌진으로 깨세요"):Count>0?TEXT("드리프트나 돌진으로 드론을 부수세요"):TEXT("출구에 닿으면 자동으로 배달돼요"),23,Sky,1);

        // Keep the controls still even while the objective and warnings change.
        const auto DriveButton=[&](int I,const FString& Caption,bool Active,bool Enabled=true){
            const FDrivePad& P=Pads[I];
            if(Enabled)D.Button(P.X,PadTop,P.Width,PadHeight,Caption,Active);
            else{
                D.Rect(P.X,PadTop,P.Width,PadHeight,Dark);
                D.Txt(P.X+P.Width*.5f,PadTop+22,Caption,24,0xA6C0D3,.5f);
            }
        };
        const int FirstGuide=(Count||Dir||Shift||Sprint>0)?-1:Lane>0?3:Lane<0?2:(Loaded||YCar>PickupY)?0:1;
        DriveButton(0,TEXT("A   왼쪽"),Dir<0||FirstGuide==0);
        DriveButton(1,TEXT("D   오른쪽"),Dir>0||FirstGuide==1);
        DriveButton(2,TEXT("W   위 차선"),Shift>0||FirstGuide==2);
        DriveButton(3,TEXT("S   아래 차선"),Shift<0||FirstGuide==3);
        const bool Charged=Cooldown<=.20f;
        const TCHAR* AimText=Arrow>0?TEXT("오른쪽"):TEXT("왼쪽");
        DriveButton(4,Charged?FString::Printf(TEXT("Space   %s 돌진%s"),AimText,InWindow?TEXT("  지금!"):TEXT("")):
                    FString::Printf(TEXT("돌진 충전    %.1f초"),Cooldown),Danger||Sprint>0,Charged);
        if(!Charged){
            D.Rect(948,803,316,5,0x39516A);
            D.Rect(948,803,316*(1-Cooldown/D.DashDelay),5,Mint);
        }
        DriveButton(5,Charge?FString(TEXT("F   방전")):Pulse>0?FString::Printf(TEXT("방전 중    %.1f초"),Pulse):
                    FString(TEXT("F   격파 후 방전")),Charge,Charge);
        D.Tip=!RunningClock?FString::Printf(TEXT("첫 이동부터 %d초 동안 시료 7개를 배달하세요.    좌우는 길게, 차선 변경은 한 번씩 누르세요."),int(D.TimeLimit)):
            (OnPad(5)||Charge)?TEXT("장애물을 부수면 방전을 한 번 쓸 수 있어요.    방전하면 드론과 전기장이 잠시 멈춰요."):
            !Count?TEXT("좌우는 길게, 차선 변경은 한 번씩 누르세요.    돌진하면 로봇 앞의 화살표 방향으로 빠르게 달려요."):
            TEXT("막대가 파랄 때 차선을 바꾸면 드리프트!    드리프트로 시료를 싣거나 배달하거나 장애물을 부수면 +180점과 +2초");
        if(D.Replay&&D.Snapshot)
        {
            const auto P=Screen(XCar,YCar,72);
            UE_LOG(LogTemp,Display,TEXT("ARCADE|robot|t=%.2f|score=%d|count=%d|lane=%d|y=%.0f|v=%.0f|pixel=%.0f,%.0f|cargo=%d|normal=%d,%.0f|gold=%d,%.0f|gate=%d,%.0f|dash=%.2f"),
                Now,Score,Count,Lane,YCar,Velocity,P.X,P.Y,Loaded?Job:0,PickupLane,PickupY,
                Choice?GoldLane:-9,GoldY,DropLane,DropSide*End,Cooldown);
            for(int I=0;I<Enemies;I++){
                const int Row=I==0?1:I==1?-1:0;
                if(!(Passed&(1<<(Row+1))))UE_LOG(LogTemp,Display,TEXT("ARCADE|drone|lane=%d|y=%.0f"),Row,DronePos[I]);
            }
        }
        if(Count>=7||Left<=0)D.Challenge(Golden>=2,DriftJobs>=2);
        Wrap(D,Left,7,TEXT("배달"));
    }
#include "Photo.inl"
};
