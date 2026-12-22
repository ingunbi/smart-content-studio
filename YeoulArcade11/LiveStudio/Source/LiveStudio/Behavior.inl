    static float Span11(int Id){
        return Id==3?7.7f:Id==2?5.8f:Id==4?5.4f:6.1f;
    }
    void Nature11(FDesk& D,FPrint10& V,float Dt10,bool Moving,bool Clear,float Range){
        const auto Home=Glade10(Site10);const FVector Old=Fox10;
        const bool Present=Clear&&Range<2560&&Saw10;
        if(Present&&!Moving&&Panic10<.53f)Still11+=Dt10;
        else Still11=FMath::Max(0.f,Still11-2*Dt10);
        const float Towards=(Hiker-Home).Rotation().Yaw;
        if(Act11==0&&Present&&Still11>1.25f){
            // A quiet approach leads to the commissioned behaviour. A call
            // gets a curious look. Later encounters vary with the observer.
            int Wanted=Order11;
            if(Sequence11%3!=0||Commission11)Wanted=1+(D.Seed/19+Sequence11*3+Site10)%4;
            if(LastAct11==Wanted&&(Commission11||Sequence11%3!=0))Wanted=Wanted%4+1;
            if(Response11>0)Wanted=4;
            if(!Commission11&&Sequence11%3==0&&Order11==3&&!Slow10&&Still11<4.4f)Wanted=0;
            if(!Commission11&&Sequence11%3==0&&Order11==4&&Response11<=0&&Still11<4.4f)Wanted=0;
            if(Wanted){
                Response11=0;Act11=Wanted;WildClock11=0;StartAct11=Fox10;StartAct11.Z=0;
                WaterAngle11=Towards+(FMath::Sin(FMath::DegreesToRadians(Towards))>0?90:-90);
                LastAct11=Act11;++Sequence11;
                Call10(D,1,.42f,.87f);
                UE_LOG(LogTemp,Display,TEXT("TRAIL11|event|action=%d|at=%.2f"),Act11,V.T);
            }
        }
        float Desired=V.Dir;
        if(Act11){
            WildClock11+=Dt10;
            const float U=FMath::Min(1.f,WildClock11/Span11(Act11));
            const FVector Across=Unit10(Towards+90);
            V.Action=Act11;V.Phase=U;
            FVector End=Home;
            if(Act11==1){
                // Approach one of the banks in profile, not tail first.
                Desired=WaterAngle11;
                End=Home+FVector(110,0,0)-Unit10(WaterAngle11)*88;
                V.Sniff=Ease((U-.14f)/.15f)*Ease((.92f-U)/.12f);
                if(U>.32f&&U-.32f<Dt10/Span11(1))D.Fx(EFeel::Drop,.32f,1.37f);
            }else if(Act11==2){
                const float Jump11=FMath::Clamp((U-.36f)/.27f,0.f,1.f);
                End=Home+Across*(-85+165*Ease(Jump11));
                V.Jump=4*Jump11*(1-Jump11);V.Sniff=Ease((U-.15f)/.12f)*Ease((.38f-U)/.06f);
                Desired=Towards+90;
                if(U>.36f&&U-.36f<Dt10/Span11(2))D.Fx(EFeel::Whoosh,.62f,1.42f);
            }else if(Act11==3){
                End=Home+FVector(-45,-69,0);Desired=Towards-52;
            }else{
                // Stay beside the trunk so both ears and eyes can be framed.
                FVector Trunk=Tree11(Site10);
                const float Sign11=((Trunk-Home)|Across)>0?-1.f:1.f;
                End=Trunk+Across*Sign11*(57+33*Ease((U-.22f)/.23f))+Unit10(Towards)*35;
                Desired=Towards+Sign11*47;V.Look=Ease((U-.1f)/.22f);
            }
            Fox10=FMath::Lerp(StartAct11,End,Ease(U/.225f));Fox10.Z=V.Jump*64;
            if(U>=1){Act11=0;Still11=0;NextLeap11=V.T;StartAct11=Fox10;}
        }else{
            const double T=Local10*.57f+D.Seed%17;
            const auto Axis=Unit10(Site10==0?54:Site10==1?90:126);
            FVector Anchor=Home+Axis*(FMath::Sin(T)*115)+Unit10(Site10*69)*FMath::Cos(1.62*T)*34;
            Fox10=FMath::VInterpConstantTo(Fox10,Anchor,Dt10,106);
            Desired=(Fox10-Old).SizeSquared2D()>.001?(Fox10-Old).Rotation().Yaw:Towards;
            V.Look=FMath::Max(Panic10,Ease((FMath::Sin(T*1.3f)-.55f)/.38f));
            V.Sniff=Ease((FMath::Sin(T*1.7f+.65f)-.48f)/.48f)*(1-V.Look);
        }
        V.Dir=FMath::UnwindDegrees(V.Dir+FMath::Clamp(FMath::FindDeltaAngleDegrees(V.Dir,Desired),-Dt10*242,Dt10*242));
        V.Walk=FMath::Clamp(float((Fox10-Old).Size2D()/(Dt10*112+.001)),0.f,1.f);
    }
    static bool InPicture11(const FVector& Q){
        return Q.Z>30&&Q.X>22&&Q.X<1578&&Q.Y>96&&Q.Y<713;
    }
    static bool InFrame11(const FVector& Q){
        return Q.Z>30&&FMath::Abs(Q.X-800)<515&&FMath::Abs(Q.Y-450)<219;
    }
    // Evaluate the actual framing. A telephoto view at 20 m can score very
    // well, while a clipped close-up is worth less than an intact silhouette.
    void Score11(FPrint10& V,const FVector& Q,float Pixels){
        V.Air=V.Jump>.32f;V.Near=V.Range<=8;
        const float U=FMath::Abs(float(Q.X-800)),H=FMath::Abs(float(Q.Y-450));
        const float Offset=FMath::Min(U,FMath::Abs(U-235.f)*1.16f);
        const float Center=FMath::Clamp(1.f-float(FVector2D(Offset/485,H/265).Size()),0.f,1.f);
        const float Fill=FMath::Clamp(1.f-FMath::Abs(Pixels*85-303)/345,0.f,1.f);
        const float Margin=FMath::Min((760-U)/103,(265-H)/54);
        const float Fit=FMath::Clamp(Margin/FMath::Max(Pixels,.01f),.1f,1.f);
        const float Facing11=Unit10(V.Dir)|(V.Eye-V.Feet).GetSafeNormal2D();
        const float Side11=FMath::Clamp((Facing11+1.f)/.76f,0.f,1.f);
        V.Composition=FMath::RoundToInt((340*Center+315*Fill)*Fit*(.64f+.36f*Side11));
        V.Rare=Scene11(V);
        V.Bonus=V.Rare==Order11?800:V.Air?600:V.Rare?390:0;
        V.Points=240+V.Composition+V.Bonus+(V.Near?240:0)+(V.Look>.64f?75:0)+Found11*75;
    }
    void Keep11(FDesk& D,FPrint10 V){
        Proof10=V;Commission11|=V.Rare==Order11;Expert11|=V.Air||V.Near;
        if(V.Points>Best10.Points)Best10=V;
        if(V.Rare>=1&&V.Rare<=4){
            Images11|=1<<(V.Rare-1);
            if(!D.Replay){
                const FString Path=FPaths::ProjectSavedDir()/TEXT("SaveGames/FoxAlbum11.txt");
                IFileManager::Get().MakeDirectory(*FPaths::GetPath(Path),true);
                FFileHelper::SaveStringToFile(FString::FromInt(Images11),*Path);
            }
        }
        if(Prints11.Num()>=24)Prints11.RemoveAt(0);
        Pick11=Prints11.Add(V);Hold10=true;Review10=0;
        D.Fx(EFeel::Shutter,1.f);D.Tone(V.Bonus>0?7:4);
        UE_LOG(LogTemp,Display,TEXT("TRAIL11|shot|n=%d|points=%d|moment=%d|air=%d|near=%d|order=%d|range=%.2f"),
            Shots10,V.Points,V.Rare,int(V.Air),int(V.Near),int(Commission11),V.Range);
    }
