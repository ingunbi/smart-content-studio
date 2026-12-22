#include "Forest.inl"
#include "Animals.inl"
#include "Trail.inl"

    // Hunt mode uses a free camera. The player, tracks, fox, terrain and the
    // archived composition all live in the same world and share the same lens.
    struct FPrint10 {
        FVector Eye{}, Feet{}, Cone{};
        float Pitch=0,Yaw=0,Lens=78,T=0,Dir=0,Walk=0,Look=0,Jump=0,Run=0,Sniff=0,Range=0;
        int Site=0,Points=0,Action=0,Rare=0,Bonus=0,Composition=0;float Phase=0;
        bool HasCone=false, Near=false, Air=false;
        FQuat Rotation()const{return FRotator(Pitch,Yaw,0).Quaternion();}
        float Glass()const{return 800.f/FMath::Tan(Lens*PI/360.f);}
        FVector Ray(float U,float V)const{
            return Rotation().RotateVector(FVector(Glass(),U-800,450-V)).GetSafeNormal();
        }
        FVector Project(FVector P)const{
            FVector Q=Rotation().UnrotateVector(P-Eye);
            float Mag=Glass()/FMath::Max(1.,Q.X);
            return {800+Q.Y*Mag,450-Q.Z*Mag,Q.X};
        }
    };
    FTrailAudio10 WoodSound;
    int Winner=-1,Site10=0,Tracks10=1,Spooks10=0,Shots10=0,Optic10=0;
    FVector Hiker{-4980,0,0},Goal10{},Fox10{},LeapFrom10{},LeapTo10{},Lure10{},Throw10{},EscapeTo10{};
    TArray<FVector> Track10;
    FPrint10 Frame10,Best10,Proof10;
    float Heading10=0,Up10=-10,Feet10=0,Tap10=0,Tilt10=0,Duck10=0,Step10=0;
    FVector Drift10{};
    float Panic10=0,Local10=0,Listen10=0,JumpTime10=99,Return10=0,Review10=0,NextCall10=3.2f;
    float Zoom10=78,Turn10=0,LookUp10=-10,WalkTime10=0,CallPin10=0,CardTime10=0,Brush10=-10;
    bool Slow10=false,Way10=false,Click10=false,Drag10=false,Alert10=false,Saw10=false,Landed10=true,Hold10=false,Save10=false;
    FVector2D First10{},Prev10{};
    FString CardName10;
    void Call10(FDesk& D,int Id,float Volume,float Pitch=1){
        if(!D.Muted&&!D.PC->GetWorld()->IsNetMode(NM_DedicatedServer))WoodSound.Play(D.PC,Id,Volume,Pitch);
    }
#include "Journey.inl"
#include "Behavior.inl"
    void InitHunt10(FDesk& D){
        Ready=true;Site10=D.Seed%3;
        Fox10=Glade10(Site10);BeginTrail11(D);
        FString Album;
        if(!D.Replay&&FFileHelper::LoadFileToString(Album,*(FPaths::ProjectSavedDir()/TEXT("SaveGames/FoxAlbum11.txt"))))
            Images11=FCString::Atoi(*Album)&15;
        Frame10.Eye=Hiker+FVector(0,0,151);Frame10.Pitch=Up10;
        UE_LOG(LogTemp,Display,TEXT("TRAIL10|start|site=%d|side=%d"),Site10,Channel11);
    }
    bool Built10=false,PaperScene10=false;
    FVector FoliageEye10{},FoliageDir10{};
    float FoliageAt10=-100;
    void Landscape10(FDesk& D,const FPrint10& V,bool Mark){
        const auto Dir=V.Rotation().GetAxisX();
        D.Camera(V.Eye,V.Eye+Dir*1800,V.Lens);
        D.UsingWoods=true;
        const bool NewScene=!Built10||!D.Terrain10->GetNumSections();
        if(NewScene){
            ExpeditionForest10(D,V.T,D.Seed,V.Eye,Dir,true);
            DrawThickets10(D,V.T,V.Eye,Dir,D.Seed,true);
            for(int I=0;I<3;++I){
                const FVector Root=Tree11(I);
                D.Cyl(Root+FVector(0,0,208),23,416,0x854C2E,8);
                D.Cyl(Root+FVector(0,0,24),31,48,0x53382F,7);
                for(int J=0;J<4;++J){
                    const auto Arm=Unit10(J*91);
                    D.Box(Root+Arm*46+FVector(0,0,290+J*24),{142,16,17},0x673E28,J*91,36);
                    D.Ball(Root+Arm*85+FVector(0,0,369+J*32),{130,124,123},J%2?0x75AA44:0x3E8248);
                }
            }
            D.BakeWoods(true);Built10=true;
        }
        // The shutter freezes the entire exposure, including animated foliage.
        // Re-use it for the proof, the results and the saved postcard.
        const bool SameExposure=!Mark&&PaperScene10&&!NewScene&&V.T==FoliageAt10
            &&V.Eye==FoliageEye10&&Dir==FoliageDir10;
        if(SameExposure){D.KeepActors=true;return;}
        if(NewScene||Hold10||Winner>=0||PaperScene10!=!Mark||D.Snapshot||V.T-FoliageAt10>=(D.Eco?.128f:.092f)
            ||FVector::DistSquared(V.Eye,FoliageEye10)>FMath::Square(62.)
            ||(Dir|FoliageDir10)<.998){
            ExpeditionForest10(D,V.T,D.Seed,V.Eye,Dir,false);
            DrawThickets10(D,V.T,V.Eye,Dir,D.Seed,false);
            D.BakeWoods(false);
            FoliageEye10=V.Eye;FoliageDir10=Dir;FoliageAt10=V.T;
        }
        PaperScene10=!Mark;
        if(Mark){
            int TrailEnd=Track10.Num();
            if(Return10>0)TrailEnd=FMath::Clamp(1+int((1-Return10/FlightTime11)*TrailEnd),1,TrailEnd);
            DrawTrail10(D,Track10,V.Eye,V.T,Listen10>0,Dir,Spooks10>0,TrailEnd);
            DrawClues11(D,V);
        }
        if(Way10&&Mark){
            for(int K=0;K<16;K++){
                FVector P=Goal10+FVector(0,0,4)+Unit10(22.5f*K+V.T*90)*32;
                D.Box(P,FVector(7,3,3),0xFFF4B3,22.5f*K+V.T*90+90);
            }
        }
        if(V.HasCone){
            D.Ball(V.Cone,FVector(6,6,9),0xA45A22);
            for(int K=0;K<7;++K)D.Box(V.Cone+Unit10(K*51)*6,FVector(3,5,9),K%2?0xD69735:0x823E17,K*51,0,18);
        }
        const FVector Toward=V.Feet-V.Eye;
        const double Depth=(Toward|Dir);
        if(Depth>FMath::Cos(FMath::DegreesToRadians(V.Lens*.62))*Toward.Size()-232
           &&(Toward.SizeSquared2D()<1650.*1650.||!Block10(V.Eye,V.Feet))){
            const float H=FMath::Clamp(float(V.Feet.Z)*.009f,0.f,1.f);
            D.Ball(FVector(V.Feet.X,V.Feet.Y,1.4),FVector(49,38,1.8)*(1-H*.31f),H>.3f?0x548541:0x315037);
            WildFox10(D,V.Feet,V.Dir,V.T,V.Walk,V.Look,V.Jump,V.Run,V.Sniff,(V.Eye-V.Feet).Rotation().Yaw,V.Action,V.Phase);
        }
    }
    void Lens10(FDesk& D,int Level){
        Optic10=FMath::Clamp(Level,0,2);Way10=false;Tap10=0;Click10=false;
        Call10(D,3,.57f,Optic10==0?.85f:1.1f);Notice=0;
    }
    void ClickLook10(FVector Ray){
        const auto Aim=Ray.Rotation();
        Heading10=Turn10=Aim.Yaw;Up10=LookUp10=FMath::Clamp(float(Aim.Pitch),-48.f,36.f);
    }
    void WalkOrder10(FDesk& D,FVector Where){
        Goal10=Stand11(Where);
        Way10=true;Tap10=0;
        if(FVector::Dist2D(Hiker,Goal10)>90)
            Turn10=(Goal10-Hiker).Rotation().Yaw;
        LookUp10=-10;Notice=0;
        D.Fx(EFeel::Plant,.36f,1.33f);
    }
    void FoxStep10(FDesk& D,FPrint10& V,float Dt10,bool Moving,bool Toss){
        V.T=D.Time;V.Action=0;V.Phase=0;V.HasCone=false;Response11-=Dt10;V.Jump=V.Look=V.Sniff=V.Run=V.Walk=0;
        float Range=FVector::Dist2D(Hiker,Fox10);
        const bool Clear=!Occluded11(Hiker,Fox10);
        const FVector Home=Glade10(Site10);
        if(Return10<=0){
            Local10+=Dt10;JumpTime10+=Dt10;
            if(Range<1340&&Clear){
                const float Risk=FMath::Clamp((1260.f-Range)/700,.0f,1.32f);
                const float BeforeAlert=Panic10;
                if(Moving)Panic10+=Dt10*(Slow10?.27f:1.28f)*Risk;
                else Panic10-=Dt10*(Slow10?.44f:.21f);
                if(Range<(Slow10?312:433))Panic10+=Dt10*1.45f;
                // Scale only the rise. Waiting still calms the fox normally.
                if(Panic10>BeforeAlert)Panic10=BeforeAlert+(Panic10-BeforeAlert)*D.AlertScale;
                Panic10=FMath::Clamp(Panic10,0.f,1.f);
                if(Panic10>.6f&&!Alert10){Call10(D,0,.52f,.92f);Alert10=true;}
                if(Panic10<.21f)Alert10=false;
                if(Panic10>=.999f)Flee11(D);
            }else Panic10=FMath::Max(0.f,Panic10-Dt10*.4f);
        }
        if(Return10>0){Run11(D,V,Dt10);return;}
        if(Toss){
            if(Range>2180||!Clear)Say(TEXT("먼저 여우가 보이는 곳까지 다가가세요."),Sun);
            else if(JumpTime10<4.15f)Say(TEXT("잠시 뒤에 다시 던질 수 있어요."),Sun,.74f);
            else{
                const FVector BaseRay=V.Rotation().GetAxisX();
                // Throw to the side selected by the player. Keep the landing spot
                // on the open ground of this clearing and reachable in one bound.
                const FVector Cross=V.Rotation().GetAxisY().GetSafeNormal2D();
                float Side=(BaseRay|(Fox10-Hiker).GetSafeNormal2D())<.5f?0.f:(Cross|(Hiker-Fox10));
                if(FMath::Abs(Side)<42)Side=((Home-Fox10)|Cross)>=0?1:-1;
                if((BaseRay|(Fox10-Hiker).GetSafeNormal2D())<.62f){
                    Say(TEXT("여우 쪽으로 카메라를 돌리세요."),Sun,1.f);
                }else{
                    if(Optic10==0)Lens10(D,1);
                    Act11=0;Still11=0;Peak11=FPrint10{};NextLeap11=0;
                    JumpTime10=0;Landed10=false;LeapFrom10=Fox10;LeapFrom10.Z=0;
                    FVector Delta=Cross*(Side>0?163.f:-163.f);
                    if((Fox10+Delta-Home).Size2D()>303)Delta=-Delta;
                    LeapTo10=Clamp10(Fox10+Delta,80);
                    Lure10=LeapTo10+FVector(0,0,7);
                    Throw10=V.Eye+BaseRay*42+Cross*16-FVector(0,0,30);
                    D.Fx(EFeel::Whoosh,.69f,1.23f);Notice=0;
                    UE_LOG(LogTemp,Display,TEXT("TRAIL10|toss|dist=%.0f"),Range);
                }
            }
        }
        if(JumpTime10<4.15f){
            V.Action=5;const float Ball=FMath::Clamp(JumpTime10/.53f,0.f,1.f);
            V.HasCone=true;V.Cone=FMath::Lerp(Throw10,Lure10,Ball)+FVector(0,0,108*4*Ball*(1-Ball));
            if(JumpTime10>=.53f&&JumpTime10<.53f+Dt10)D.Fx(EFeel::Drop,.63f,1.44f);
            float U=FMath::Clamp((JumpTime10-1.32f)/1.55f,0.f,1.f);
            Fox10=FMath::Lerp(LeapFrom10,LeapTo10,U);
            V.Jump=4*U*(1-U);Fox10.Z=V.Jump*62;
            V.Dir=FMath::Lerp(V.Dir,V.Dir+FMath::FindDeltaAngleDegrees(V.Dir,float((LeapTo10-LeapFrom10).Rotation().Yaw)),FMath::Min(1.f,Dt10*10.f));
            V.Sniff=Ease((JumpTime10-.49f)/.57f)*Ease((1.50f-JumpTime10)/.20f)+Ease((JumpTime10-2.78f)/.4f)*Ease((3.92f-JumpTime10)/.33f);
            V.Look=Ease((JumpTime10-3.59f)/.5f);
            if(JumpTime10>=2.87f&&!Landed10){Landed10=true;Call10(D,1,.8f,.93f);}
            if(JumpTime10>=1.32f&&JumpTime10<1.32f+Dt10)Call10(D,1,.8f,1.33f);
        }else{
            Nature11(D,V,Dt10,Moving,Clear,Range);
        }
        V.Feet=Fox10;
        if(D.Time>=NextCall10){
            NextCall10=D.Time+5.6f+(D.Seed%9)*.24f;
            Call10(D,0,FMath::Clamp(700.f/FMath::Max(100.f,Range),.19f,.54f),1.02f);
            CallPin10=1.7f;
        }
    }
    static FVector Chest10(const FPrint10& V){
        return V.Feet+FVector(0,0,44+2*V.Look-14*V.Sniff-3*V.Jump-(V.Action==3?20*Ease(V.Phase*5)*Ease((1-V.Phase)*5):0));
    }
    static const TCHAR* Title10(const FPrint10& V){
        return V.Rare?Moment11(V.Rare):V.Air?TEXT("공중의 사냥꾼"):V.Sniff>.52f?TEXT("풀숲의 냄새"):V.Look>.50f?TEXT("마주친 눈빛"):TEXT("숲의 산책자");
    }
    void Print10(FDesk& D){
        const bool Done=Winner>=0;
        if(Prints11.Num()>1&&!Save10){
            int Step11=int(D.Hit(EKeys::Right))-int(D.Hit(EKeys::Left));
            if(D.Press&&D.Over(1115,105,90,62))Step11=1;
            if(Step11){
                Pick11=(Pick11+Step11+Prints11.Num())%Prints11.Num();Proof10=Prints11[Pick11];
                PaperScene10=false;D.Fx(EFeel::Paper,.42f);CardTime10=0;
            }
        }
        const auto& V=Proof10;
        Review10+=D.Dt;CardTime10-=D.Dt;
        FPrint10 Display=V;
        // Keep the composition of the shot. Leave extra space only when
        // the borders would cover the ears, tail or feet of the fox.
        const FVector Image=V.Project(Chest10(V));
        const double Px=V.Glass()/FMath::Max(25.,Image.Z);
        const double Border=FMath::Max((FMath::Abs(Image.Y-450)+Px*(V.Air?36:59)+10)/260.,
                                     (FMath::Abs(Image.X-800)+Px*111+15)/780.);
        Display.Lens=FMath::RadiansToDegrees(2.f*FMath::Atan(float(FMath::Clamp(Border,1.,3.5))*800.f/V.Glass()));
        Landscape10(D,Display,false);
        constexpr uint32 Dark10=0x0D2427,Paper10=0xFFF3D8;
        if(Save10&&!FScreenshotRequest::IsScreenshotRequested()){
            D.PrintFrame=true;Save10=false;CardTime10=3;
            D.Rect(0,0,1600,74,Dark10);D.Rect(0,795,1600,105,Dark10);
            D.Rect(0,74,20,721,Dark10);D.Rect(1580,74,20,721,Dark10);
            D.Txt(42,22,TEXT("야생동물 탐험대    /    붉은여우"),28,Paper10);
            D.Txt(1554,23,FString::Printf(TEXT("숲   %04d"),D.Seed),26,Sun,1);
            D.Txt(42,818,Title10(V),48,Paper10);
            D.Txt(1552,831,FString::Printf(TEXT("%s    /    %.1f m"),Area10(V.Site),V.Range),29,Sun,1);
            const FString Folder=FPaths::ConvertRelativePathToFull(FPaths::Combine(FPaths::ProjectSavedDir(),TEXT("Postcards")));
            IFileManager::Get().MakeDirectory(*Folder,true);
            CardName10=FPaths::Combine(Folder,FString::Printf(TEXT("Fox_%s.png"),*FDateTime::Now().ToString(TEXT("%Y%m%d_%H%M%S_%s"))));
            FScreenshotRequest::RequestScreenshot(CardName10,false,false);
            D.Fx(EFeel::Shutter,.7f);
            UE_LOG(LogTemp,Display,TEXT("TRAIL10|photo"));
            return;
        }
        D.Rect(0,84,1600,95,Dark10,.96f);
        D.Rect(0,176,1600,5,Paper10);D.Rect(0,713,1600,5,Paper10);
        D.Rect(0,181,12,532,Paper10);D.Rect(1588,181,12,532,Paper10);
        D.Rect(0,718,1600,Done?112:182,Dark10);
        D.Txt(45,110,Title10(V),36,Paper10);
        D.Txt(362,116,FString::Printf(TEXT("%s    %.1f m    %s"),Area10(V.Site),V.Range,V.Bonus?*FString::Printf(TEXT("+%d점"),V.Bonus):TEXT("")),26,Mint);
        D.Txt(868,108,FString::Printf(TEXT("%d점"),V.Points),38,Sun);
        if(Prints11.Num()>1){
            D.Txt(1180,114,FString::Printf(TEXT("%d/%d  ▷"),Pick11+1,Prints11.Num()),26,Mint,1);
        }
        if(!Done)D.Txt(1542,116,FString::Printf(TEXT("오늘의 최고   %d점"),Best10.Points),28,Sun,1);
        if(Done){
            D.Txt(46,744,Commission11?TEXT("의뢰 완료!"):TEXT("탐험 성공!"),34,Mint);
            D.Txt(298,751,FString::Printf(TEXT("촬영 %d회    도주 %d회"),Shots10,Spooks10),26,Paper10);
            if(D.Button(663,747,291,66,TEXT("P    사진 저장"))||D.Hit(EKeys::P))Save10=true;
            D.Button(997,747,221,66,TEXT("N    다른 숲"));
            D.Button(1231,747,312,66,TEXT("H    게임 목록"),true);
            D.Tip=FString::Printf(TEXT("오늘의 의뢰  %s     /     근접 또는 도약  %s        최고 %d점        ←  →  사진 보기"),
                Commission11?TEXT("완료"):TEXT("미완료"),Expert11?TEXT("성공"):TEXT("미달성"),Best10.Points);
        }else{
            D.Txt(43,738,V.Rare==Order11?TEXT("의뢰 성공!   +800점"):V.Rare?TEXT("특별한 순간을 담았어요!"):TEXT("붉은여우를 발견했어요!"),28,V.Rare?Sun:Mint);
            D.Txt(43,779,FString::Printf(TEXT("구도 %d   ·   단서 %d   ·   %s"),V.Composition,Found11*75,V.Air?TEXT("도약"):V.Near?TEXT("근접"):TEXT("일반")),23,Paper10);
            bool Again=D.Button(567,743,296,70,TEXT("W    더 찍기"))||D.Hit(EKeys::W);
            if(D.Button(879,743,253,70,TEXT("P    이 사진 저장"))||D.Hit(EKeys::P))Save10=true;
            bool File=D.Button(1148,743,414,70,TEXT("Space    최고 사진으로 완료"),true)||D.Hit(EKeys::SpaceBar)||D.Hit(EKeys::Enter);
            D.Rect(0,833,1600,67,0x0C1721);
            FString Journal=TEXT("관찰 수첩    ");
            for(int K=1;K<=4;++K)Journal+=FString::Printf(TEXT("%s %s     "),(Images11&(1<<(K-1)))?TEXT("●"):TEXT("○"),Moment11(K));
            D.Txt(44,850,Journal,24,Paper10);
            D.Txt(1550,850,Prints11.Num()>1?TEXT("←  →   사진 넘기기"):FString::Printf(TEXT("의뢰    %s"),Moment11(Order11)),24,Sun,1);
            if(Review10<.17f)D.Rect(0,84,1600,746,White,.8f*(1-Review10/.17f));
            if(Review10>.18f&&!Save10){
                if(Again){
                    Hold10=false;Way10=false;Click10=false;Tap10=0;Notice=0;CardTime10=0;
                    D.Fx(EFeel::Paper,.52f);
                }else if(File){
                    Winner=0;WoodSound.Stop();Proof10=Best10;PaperScene10=false;
                    for(int I=0;I<Prints11.Num();I++)if(Prints11[I].T==Best10.T)Pick11=I;
                    D.Challenge(Commission11,Expert11);
                    D.Finish(true,Best10.Points,FString::Printf(TEXT("%s   %.1f m    촬영 %d회"),Title10(Best10),Best10.Range,Shots10));
                }
            }
        }
        if(CardTime10>0){
            D.Tip=IFileManager::Get().FileExists(*CardName10)?FString::Printf(TEXT("저장 완료    Saved / Postcards / %s"),*FPaths::GetCleanFilename(CardName10)):
                CardTime10>1.5f?TEXT("사진 저장 중…"):TEXT("저장 공간을 확인해 주세요.");
            if(!Done){D.Rect(0,833,1600,67,0x0C1721);D.Txt(44,850,D.Tip,24,Mint);}
        }
    }
    void Show(FDesk& D){
        if(!Ready)InitHunt10(D);
        D.Tip=FString::Printf(TEXT("%s     /     %s   %s"),Weather11(D.Seed,D.LampWarm),Commission11?TEXT("의뢰 완료"):TEXT("촬영 의뢰"),Moment11(Order11));
        if(Hold10||Winner>=0){Print10(D);return;}
        auto& V=Frame10;
        float Dt10=D.Dt;
        constexpr uint32 Night=0x0C2328,Light10=0xFFF7E3,Clay=0xFFBA65;
        Notice-=Dt10;Listen10-=Dt10;CallPin10-=Dt10;
        auto Btn=[&](int J){return D.Press&&D.Over(32+J*310,768,295,68);};
        const bool InView=D.Over(0,86,1600,652);
        const bool RightClick=D.Hit(EKeys::RightMouseButton)&&InView;
        bool Shoot=D.Hit(EKeys::SpaceBar)||Btn(2);
        bool Toss=D.Hit(EKeys::F)||Btn(3);
        const bool Ping=D.Hit(EKeys::E)||Btn(0);
        const bool Sneak=D.Hit(EKeys::C)||Btn(1);
        const bool Magnify=D.Hit(EKeys::Z)||(Btn(4)&&!Optic10)||D.Hit(EKeys::MouseScrollUp);
        const bool Lower=D.Hit(EKeys::MouseScrollDown)||D.Hit(EKeys::Q)||(Btn(4)&&Optic10);
        if(Sneak){Slow10=!Slow10;Call10(D,1,.68f,Slow10?.91f:1.1f);Notice=0;}
        if(Ping){
            if(Saw10&&!Occluded11(Hiker,Fox10)&&FVector::Dist2D(Hiker,Fox10)<2480){
                Response11=6.f;Still11=FMath::Max(Still11,1.f);
                Call10(D,0,.48f,1.28f);Say(TEXT("여우가 소리를 들었어요.   가만히 기다려 보세요."),Mint,1.6f);
            }else{
            Listen10=12.f;FindHelp11(D);CallPin10=3.5f;NextCall10=D.Time+6;
            Call10(D,0,.61f);Notice=0;
            if(Optic10)Lens10(D,0);
            }
        }
        if(Magnify)Lens10(D,Optic10==2&&D.Hit(EKeys::Z)?1:Optic10+1);
        if(Lower)Lens10(D,(D.Hit(EKeys::Q)||Btn(4))?0:Optic10-1);
        if(RightClick){
            if(Optic10)Lens10(D,0);
            else {ClickLook10(V.Ray(D.X,D.Y));Lens10(D,1);}
            Shoot=false;
        }
        auto NearNode=[&](){
            if(HasHelp11&&Listen10>0)return Help11;
            int J=FMath::Clamp(Tracks10,1,Track10.Num()-1);
            return Track10[J];
        };
        auto Hint10=[&](){
            FVector U=V.Project(NearNode()+FVector(0,0,11));
            const bool Clear=U.Z>50&&!Block10(Hiker,NearNode());
            const bool ShowNode=Clear&&(Tracks10<Track10.Num()-1||HasHelp11)&&!Cross11(Hiker,NearNode(),32)&&U.X>97&&U.X<1503&&U.Y>206&&U.Y<789;
            if(ShowNode)U.Y=FMath::Clamp(U.Y-51,210.,675.);
            else U.Z=-1;
            return U;
        };
        const FVector PrevHint=Hint10();
        auto Guided10=[&](){return (Tracks10<=2&&Spooks10==0)||Listen10>0;};
        auto SideHint10=[&](const FVector& UV){
            if(!Guided10()||Optic10||Way10||Return10>0||(Tracks10>=Track10.Num()-1&&!HasHelp11)||UV.Z>195)return 0;
            if(Cross11(Hiker,NearNode(),32))return 0;
            const float Delta=FMath::FindDeltaAngleDegrees(V.Yaw,float((NearNode()-Hiker).Rotation().Yaw));
            return FMath::Abs(Delta)>30?(Delta>0?1:-1):0;
        };
        bool DeltaView=false;
        if(D.Press&&InView){
            Click10=true;Drag10=false;
            First10=Prev10=D.StrokeStart09?D.Stroke09:FVector2D(D.X,D.Y);
        }
        if(Click10){
            const FVector2D Now(D.X,D.Y);
            if((Now-First10).Size()>8)Drag10=true;
            if(Drag10){
                const auto Step=Now-Prev10;
                float Strength=V.Lens*.00108f;
                Heading10=Turn10=FMath::UnwindDegrees(Heading10-Step.X*Strength);
                Up10=LookUp10=FMath::Clamp(Up10+float(Step.Y)*Strength,-47.f,35.f);
                DeltaView=true;Way10=false;
            }
            Prev10=Now;
            if(!D.Down){
                if(!Drag10&&InView){
                    if(Optic10)Shoot=true;
                    else{
                        const FVector Ray=V.Ray(D.X,D.Y);
                        const FVector Q=V.Project(Chest10(V));
                        const bool Found10=InPicture11(Q)&&!Occluded11(Hiker,Fox10);
                        const int Border10=SideHint10(PrevHint);
                        if(!Found10&&Border10&&D.Over(Border10>0?1379:27,398,194,85)){
                            Turn10=(NearNode()-Hiker).Rotation().Yaw;LookUp10=-10;Way10=false;Tap10=0;
                            D.Fx(EFeel::Paper,.45f);
                        }else if(!Found10&&Guided10()&&!Way10&&Return10<=0&&PrevHint.Z>195&&FMath::Abs(D.X-PrevHint.X)<79&&FMath::Abs(D.Y-PrevHint.Y)<96){
                            WalkOrder10(D,NearNode());
                        }else if(Ray.Z<-.009){
                            FVector Point=V.Eye+Ray*FMath::Min(1020.,-V.Eye.Z/Ray.Z);Point.Z=0;
                            WalkOrder10(D,Point);
                        }else{ClickLook10(Ray);Way10=false;}
                    }
                }
                Click10=false;
            }
        }
        if(Shoot&&!Optic10){Lens10(D,1);Shoot=false;}
        auto Held=[&](FKey K){return int(D.Key(K)||D.Hit(K));};
        int Spin10=Held(EKeys::Right)-Held(EKeys::Left),TiltKey=Held(EKeys::Up)-Held(EKeys::Down);
        if(Spin10||TiltKey){
            float Scale=(Optic10==2?.21f:Optic10==1?.41f:1.f);
            Turn10=FMath::UnwindDegrees(Turn10+Spin10*Scale*((D.Hit(EKeys::Right)||D.Hit(EKeys::Left))?9.f:94*Dt10));
            LookUp10=FMath::Clamp(LookUp10+TiltKey*Scale*((D.Hit(EKeys::Up)||D.Hit(EKeys::Down))?5.f:58*Dt10),-47.f,35.f);
            DeltaView=true;Way10=false;
        }
        Heading10=FMath::UnwindDegrees(Heading10+FMath::FindDeltaAngleDegrees(Heading10,Turn10)*FMath::Min(1.f,12*Dt10));
        Up10=FMath::FInterpTo(Up10,LookUp10,Dt10,15);
        int Fore=Held(EKeys::W)-Held(EKeys::S),Side=Held(EKeys::D)-Held(EKeys::A);
        if(Fore||Side){
            Way10=false;
            Drift10=(Unit10(Heading10)*Fore+Unit10(Heading10+90)*Side).GetSafeNormal2D();
            if(D.Hit(EKeys::W)||D.Hit(EKeys::S)||D.Hit(EKeys::A)||D.Hit(EKeys::D))Tap10=.086f;
        }
        float Speed=Slow10?168.f:Optic10?218.f:float(D.WalkSpeed);
        if(D.Key(EKeys::LeftShift)&&!Optic10&&!Slow10)Speed=693;
        const FVector Prev=Hiker;
        if(Way10){
            Hiker=Stand11(FMath::VInterpConstantTo(Hiker,Goal10,Dt10,Speed));
            if(FVector::Dist2D(Hiker,Goal10)<5)Way10=false;
            else if(FVector::Dist2D(Hiker,Prev)<.15f){
                Way10=false;Say(TEXT("바위 옆으로 돌아가세요.   A · D로 옆걸음"),Clay,1.6f);
            }
        }else if(Fore||Side||Tap10>0)Hiker=Stand11(Hiker+Drift10*Speed*Dt10);
        Tap10-=Dt10;
        float Moved=FVector::Dist2D(Hiker,Prev);
        bool Moving=Moved>.04f;
        if(Moving){
            WalkTime10+=Dt10;Feet10+=Moved;Step10+=Moved;
            if(Step10>(Slow10?104:151)){
                Step10=0;
                const bool Water=FMath::Abs(Hiker.X+3530)<187;
                const bool Bridge=FMath::Abs(Hiker.Y-1490*FMath::RoundToInt(Hiker.Y/1490.))<155;
                if(Water&&!Bridge)D.Fx(EFeel::Drop,.55f,1.16f);
                else if(Water)D.Fx(EFeel::Plant,.5f,.9f);
                else D.Fx(EFeel::Step,Slow10?.20f:.50f,.84f+.15f*FMath::Cos(Feet10*.021f));
            }
        }
        Duck10=FMath::FInterpTo(Duck10,Slow10?1.f:0.f,Dt10,10);
        Tilt10=FMath::FInterpTo(Tilt10,Moving?1.f:0.f,Dt10,9);
        const bool WideAction=Optic10&&((JumpTime10<3.3f)||(Act11==2&&Optic10==1));
        Zoom10=FMath::FInterpTo(Zoom10,Optic10==0?78.f:WideAction?49.f:Optic10==1?35.f:21.f,Dt10,14);
        V.Eye=Hiker+FVector(0,0,151-57*Duck10+Tilt10*(Slow10?1:2.8f)*FMath::Sin(Feet10*.042f));
        V.Yaw=Heading10;V.Pitch=Up10;V.Lens=Zoom10;V.Site=Site10;
        FoxStep10(D,V,Dt10,Moving,Toss);
        if(!Spooks10)Clues11(D);
        for(int J=Tracks10;J<Track10.Num()-1;++J){
            if(FVector::Dist2D(Hiker,Track10[J])<187){
                Tracks10=J+1;
                if(D.Time-Brush10>.65f){D.Fx(EFeel::Paper,.37f);Call10(D,1,.44f);Brush10=D.Time;}
            }
        }
        if(Listen10>0&&Return10<=0&&((HasHelp11&&FVector::Dist2D(Hiker,Help11)<137&&D.Time>HelpAt11-.4f)||(!Way10&&D.Time>=HelpAt11)))FindHelp11(D);
        if(Listen10<=0)HasHelp11=false;
        float Range=FVector::Dist2D(Hiker,Fox10);
        const bool Clear=!Occluded11(Hiker,Fox10);
        const auto Fox=V.Project(Chest10(V));
        const float Scale=V.Glass()/FMath::Max(10.,Fox.Z);
        const bool Visible=Clear&&InPicture11(Fox);
        const bool Framed=Visible&&InFrame11(Fox);
        const bool Airborne=V.Jump>.32f;
        if(Moving||Visible||DeltaView||Optic10||Return10>0||Way10||D.Press||Ping||Sneak||D.Time<1)LastMotion11=D.Time;
        if(Visible&&!Saw10&&Return10<=0){
            Saw10=true;D.Tone(5);Call10(D,1,.59f);
            if(!Optic10)Say(TEXT("붉은여우 발견!   여우를 우클릭해서 구도를 잡으세요."),Mint,2.f);
        }
        V.Range=Range*.01f;
        if(Framed&&Optic10){
            Score11(V,Fox,Scale);
            if(Airborne&&(Peak11.T<V.T-.5f||V.Jump>Peak11.Jump)){Peak11=V;}
        }
        const bool Buffered=Peak11.Air&&V.T-Peak11.T<.54f&&V.T>=Peak11.T;
        if(Shoot&&Optic10){
            ++Shots10;
            if(Framed||Buffered){
                Keep11(D,Buffered&&!Airborne?Peak11:V);Peak11=FPrint10{};
                Print10(D);return;
            }
            D.Fx(EFeel::Snap,.69f,.91f);
            Say(!Clear?TEXT("나무에 가렸어요.   옆으로 움직여 보세요."):TEXT("여우가 가운데 네 모서리 안에 오도록 드래그하세요."),Clay,1.6f);
        }
        if(D.Snapshot)UE_LOG(LogTemp,Display,TEXT("TRAIL10|view|pos=%.0f,%.0f|look=%.1f,%.1f|fox=%.0f,%.0f|uv=%.0f,%.0f|range=%.1f|optic=%d|clear=%d|frame=%d|alert=%.2f|jump=%.2f|track=%d|hint=%.0f,%.0f"),
            Hiker.X,Hiker.Y,V.Yaw,V.Pitch,Fox10.X,Fox10.Y,Fox.X,Fox.Y,V.Range,Optic10,int(Clear),int(Framed),Panic10,V.Jump,Tracks10,Hint10().X,Hint10().Y);
        if(D.Time>8.5f&&FMath::Fmod(D.Time+2,12.f)<Dt10&&!Optic10)Call10(D,2,.31f);
        Landscape10(D,V,!Optic10);
        auto Tag10=[&](float X,float Y,float R,uint32 Col){
            D.Disc(X,Y,R,Night,.92f);
            D.Disc(X,Y+R*.23f,R*.30f,Col);
            for(int K:{-1,1}){
                D.Disc(X+R*.47f*K,Y-R*.10f,R*.142f,Col);
                D.Disc(X+R*.18f*K,Y-R*.4f,R*.153f,Col);
            }
        };
        const float Bearing=FMath::FindDeltaAngleDegrees(V.Yaw,float((Fox10-Hiker).Rotation().Yaw));
        const float Lead10=FMath::FindDeltaAngleDegrees(V.Yaw,float((NearNode()-Hiker).Rotation().Yaw));
        const bool InRange=Range<2180&&Clear;
        if(Optic10){
            const uint32 Edge=Framed?(Airborne?Sun:Mint):Light10;
            for(int A:{-1,1})for(int B:{-1,1}){
                const float X=800+A*513,Y=447+B*221;
                for(int K=0;K<2;K++){
                    D.Line(X,Y,X-A*43,Y,K?Edge:Night,K?4:7);
                    D.Line(X,Y,X,Y-B*43,K?Edge:Night,K?4:7);
                }
                D.Line(800+A*10,450,800+A*21,450,Edge,2);
                D.Line(800,450+B*10,800,450+B*21,Edge,2);
            }
            if(Framed&&V.Bonus){
                D.Rect(34,184,242,48,Night,.91f);
                D.Txt(155,196,FString::Printf(TEXT("%s  +%d"),Moment11(V.Rare),V.Bonus),22,Sun,.5f);
            }
        }else if(!Visible&&!DeltaView&&Return10<=0){
            const auto U=Hint10();
            const int EdgeDir=SideHint10(U);
            if(EdgeDir){
                const int X=EdgeDir>0?1379:27;
                const bool Hot=D.Over(X,398,194,85);
                D.Rect(X,398,194,85,Night,.93f);
                const float C=X+97+EdgeDir*67;
                for(int J:{-1,1})D.Line(C+EdgeDir*7,441,C-EdgeDir*5,441+J*14,Hot?Mint:Sun,5);
                D.Txt(X+97-EdgeDir*14,427,EdgeDir>0?TEXT("오른쪽 보기"):TEXT("왼쪽 보기"),24,Hot?Mint:Sun,.5f);
            }
            if(Guided10()&&U.Z>195&&!Way10){
                const bool Over=D.Over(U.X-59,U.Y-62,118,138);
                D.Disc(U.X,U.Y,Over?38:35,Over?Mint:Sun,.86f);
                Tag10(U.X,U.Y,31,Over?Mint:Sun);
                D.Poly({{U.X-9,U.Y+38},{U.X+9,U.Y+38},{U.X,U.Y+49}},Sun);
                if(Tracks10==1&&Spooks10==0&&U.X>145&&U.X<1455){
                    D.Rect(U.X-117,U.Y-92,234,46,Night,.94f);
                    D.Txt(U.X,U.Y-82,TEXT("발자국 클릭"),24,Sun,.5f);
                }
            }
        }
        D.Rect(32,107,292,61,Night,.93f);
        if(Optic10){
            D.Disc(66,137,16,Framed?Mint:Clay);
            D.Disc(66,137,10,Night);
            D.Txt(99,123,FString::Printf(TEXT("%s    %s"),WideAction?TEXT("1.8×"):Optic10==1?TEXT("2.6×"):TEXT("4.4×"),Visible?*FString::Printf(TEXT("%.1f m"),V.Range):TEXT("망원렌즈")),26,Light10);
        }else{
            Tag10(66,138,23,Sun);
            D.Txt(101,123,Visible?TEXT("붉은여우 발견"):Slow10?TEXT("살금살금 걷기"):Way10?TEXT("이동 중"):Return10>0?TEXT("다시 추적하기"):FurRead11&&!ReedRead11?TEXT("수풀 찾기"):TEXT("흔적 찾기"),26,Visible?Mint:Light10);
        }
        if(Visible||Panic10>.12f){
            D.Rect(1250,108,317,70,Night,.91f);
            D.Txt(1272,119,TEXT("경계심"),23,Light10);D.Txt(1543,119,FString::Printf(TEXT("%d%%"),FMath::RoundToInt(Panic10*100)),24,Panic10>.5f?Clay:Mint,1);
            D.Rect(1272,154,270,11,0x435655);
            D.Rect(1272,154,270*Panic10,11,Panic10>.6f?0xFF7555:Sun);
        }else if(CallPin10>0&&!Optic10){
            D.Rect(1154,107,411,61,Night,.92f);
            const TCHAR* Where=FMath::Abs(Bearing)>132?TEXT("뒤쪽"):FMath::Abs(Bearing)<15?TEXT("정면"):Bearing<0?TEXT("왼쪽"):TEXT("오른쪽");
            for(int J=0;J<5;++J){
                float H=5+11*FMath::Abs(FMath::Sin(D.Time*8+J*1.1f));
                D.Rect(1175+J*8,137-H,4,H*2,Sun);
            }
            D.Txt(1234,124,FString::Printf(TEXT("여우 울음  ·  %s"),Where),24,Light10);
            const FVector Arrow=Unit10(Bearing);
            float X=1523,Y=137,AX=Arrow.Y,AY=-Arrow.X;
            D.Line(X-AX*15,Y-AY*15,X+AX*15,Y+AY*15,Mint,4);
            for(int K:{-1,1})D.Line(X+AX*15,Y+AY*15,X+AY*K*10,Y-AX*K*10,Mint,4);
        }
        FString Guidance;
        uint32 GuideColor=Light10;
        const bool AtEnd=Tracks10>=Track10.Num()-1;
        if(Optic10&&Framed&&V.Bonus){Guidance=V.Rare==Order11?TEXT("의뢰 장면이에요!   지금 클릭하거나 Space로 촬영하세요."):TEXT("특별한 순간!   Space로 사진을 찍으세요.");GuideColor=Sun;}
        else if(Return10>0){Guidance=TEXT("여우가 도망쳐요!   달리는 뒷모습도 촬영할 수 있어요.");GuideColor=Clay;}
        else if(Panic10>.59f){Guidance=TEXT("들키기 직전!   잠시 멈추거나 S로 물러서세요.");GuideColor=Clay;}
        else if(Notice>0){Guidance=Report;GuideColor=Tint;}
        else if(JumpTime10<1.32f){Guidance=TEXT("몸을 낮췄어요.   뛰어오를 때를 노리세요.");GuideColor=Sun;}
        else if(Framed&&Optic10){
            Guidance=Act11==2?TEXT("나비를 따라 움직여요.   몸을 낮춘 뒤 덮치는 순간을 노리세요."):
                Range>=2560?TEXT("망원 촬영 가능!   특별한 행동을 보려면 25m 안으로 접근하세요."):
                !Commission11&&Order11==4&&Act11==0?TEXT("E로 여우를 불러 보세요.   나무 옆에서 고개를 내밀어요."):
                !Commission11&&Order11==3&&!Slow10?TEXT("C로 몸을 낮추고 기다리면 여우가 잠들어요."):
                TEXT("클릭으로 촬영   ·   조용히 기다리면 여우가 움직여요.");GuideColor=Mint;
        }
        else if(Optic10&&Buffered){Guidance=TEXT("지금 눌러도 도약 순간을 담을 수 있어요!");GuideColor=Sun;}
        else if(Optic10)Guidance=Visible?TEXT("드래그로 여우를 가운데 맞추세요."):TEXT("드래그로 둘러보세요.   Q로 렌즈 내리기");
        else if(Visible)Guidance=TEXT("여우를 우클릭해 렌즈로 보세요.   C로 몸을 낮추면 가까이 갈 수 있어요.");
        else if(Saw10&&Clear&&Range<2700)Guidance=FMath::Abs(Bearing)<14?TEXT("위아래로 시선을 옮겨 보세요."):Bearing<0?TEXT("여우가 왼쪽에 있어요.   ← 로 시선을 돌리세요."):TEXT("여우가 오른쪽에 있어요.   → 로 시선을 돌리세요.");
        else if(!Spooks10&&Hiker.X< -2960&&FurRead11&&!ReedRead11&&Listen10<=0)Guidance=TEXT("건너편에서 수풀이 흔들려요.   E로 울음소리를 들어 보세요.");
        else if(AtEnd||InRange)Guidance=TEXT("근처에 있어요.   E로 소리를 듣고 드래그로 둘러보세요.");
        else if(Listen10>0)Guidance=FString::Printf(TEXT("울음소리가 들리는 곳    /    %s 근처"),Area10(Site10));
        else if(!Guided10()&&!Way10)Guidance=TEXT("땅에 남은 흔적을 찾아 걸어가세요.   길을 잃으면 E로 소리 듣기");
        else if(FMath::Abs(Lead10)>30&&!Way10)Guidance=Lead10<0?TEXT("발자국이 왼쪽으로 이어져요.   ← 로 왼쪽 보기"):TEXT("발자국이 오른쪽으로 이어져요.   → 로 오른쪽 보기");
        else if(Way10)Guidance=TEXT("새 발자국을 살펴보세요.   드래그하면 멈춰서 둘러봐요.");
        else Guidance=TEXT("발자국을 클릭하거나 W로 걸어서 흔적을 따라가세요.");
        D.Rect(0,737,1600,163,Night,.98f);
        D.Rect(340,671,920,57,Night,.94f);D.Txt(800,685,Guidance,28,GuideColor,.5f);
        D.Button(32,768,295,68,Saw10&&Clear&&Range<2480?TEXT("E    여우 부르기"):TEXT("E    소리 듣기"),Listen10>0);
        D.Button(342,768,295,68,Slow10?TEXT("C    일어서기"):TEXT("C    몸 낮추기"),Slow10);
        D.Button(652,768,295,68,Optic10?TEXT("Space    촬영"):TEXT("Space    카메라"),Framed||(!Optic10&&Visible));
        D.Button(962,768,295,68,JumpTime10<4.15f?FString::Printf(TEXT("F    솔방울   %.1f초"),4.15f-JumpTime10):FString(TEXT("F    솔방울 던지기")),InRange&&Visible&&JumpTime10>=4.15f);
        D.Button(1272,768,295,68,Optic10?TEXT("Q    렌즈 내리기"):TEXT("Z    확대"));
        D.Txt(800,854,Optic10?TEXT("드래그 · 방향키    조준         Z · 휠    배율 변경         클릭 · Space    촬영         우클릭    렌즈 내리기"):
            TEXT("WASD · 땅 클릭    이동         드래그 · 방향키    둘러보기         우클릭    카메라로 보기"),24,0xC7DFD7,.5f);
    }
