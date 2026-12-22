    // Round state is intentionally separate from the six games. R repeats the
    // exact same seed; N changes it without touching the previous best.
    enum class EPage : uint8 { Intro, Playing, Pause, Results };
    EPage Page=EPage::Intro;
    int32 Seed=0,RoundScore=0,Top[7]={},Wins[7]={},Attempts[7]={};
    bool Won=false,Record=false,Music=true;
    float ClockUI=0.f,PageAge=0.f,Lift[7]={};
    int BestStars[7]={},LastStars=0;
    bool Goals[2]={},NewStars=false;
    int PreviousBest=0,SelectedCard=0;
    bool ArrowMode=false;
    void Challenge(bool First,bool Second){Goals[0]=First; Goals[1]=Second;}
    FString Recap,Strategy;
    TStrongObjectPtr<USoundBase> Themes[7];
    TWeakObjectPtr<UAudioComponent> Backing;
    int Theme=-1;
    float BackingGain=-1.f;
    FString ProfilePath()const{return FPaths::ProjectSavedDir()/TEXT("SaveGames/Yeoul10.txt");}
    void ReadProfile(){
        for(int I=0;I<=6;I++){
            Themes[I].Reset(LoadObject<USoundBase>(nullptr,*FString::Printf(TEXT("/Game/Live/Score/Theme%d.Theme%d"),I,I)));
        }
        if(Replay)return;
        TArray<FString> Lines;
        if(!FFileHelper::LoadFileToStringArray(Lines,*ProfilePath())||Lines.Num()!=7)return;
        for(int I=0;I<7;++I){
            TArray<FString> Cells; Lines[I].ParseIntoArrayWS(Cells);
            if(Cells.Num()<3)continue;
            if(I==0){Muted=Cells[0]==TEXT("1"); Music=Cells[1]==TEXT("1");continue;}
            Top[I]=FMath::Clamp(FCString::Atoi(*Cells[0]),0,99999999);
            Wins[I]=FMath::Clamp(FCString::Atoi(*Cells[1]),0,9999999);
            if(Cells.Num()>=4) BestStars[I]=FMath::Clamp(FCString::Atoi(*Cells[3]),0,3);
            Attempts[I]=FMath::Clamp(FCString::Atoi(*Cells[2]),0,9999999);
        }
    }
    void SaveProfile(){
        if(Replay)return;
        FString Content=FString::Printf(TEXT("%d %d 0\n"),int(Muted),int(Music));
        for(int I=1;I<=6;I++)Content+=FString::Printf(TEXT("%d %d %d %d\n"),Top[I],Wins[I],Attempts[I],BestStars[I]);
        IFileManager::Get().MakeDirectory(*FPaths::GetPath(ProfilePath()),true);
        FFileHelper::SaveStringToFile(Content,*ProfilePath());
    }
    void UpdateTheme(){
        const int Wanted=Muted||!Music ? -1 : Mode;
        const float Gain=Mode==0 ? .23f : Page==EPage::Pause?.048f:Page==EPage::Results?.105f:Mode==3?.064f:.17f;
        if(Theme!=Wanted){
            if(Backing.IsValid()) Backing->FadeOut(.22f,0.f);
            Backing.Reset();
            Theme=Wanted;BackingGain=Gain;
            if(Wanted>=0 && Themes[Wanted].IsValid()){
                Backing=UGameplayStatics::SpawnSound2D(PC,Themes[Wanted].Get(),Gain);
                UE_LOG(LogTemp,Display,TEXT("ARCADE|theme|%d|%d"),Wanted,int(Backing.IsValid()));
            }
        }else if(Backing.IsValid() && BackingGain!=Gain){
            Backing->AdjustVolume(.23f,Gain);BackingGain=Gain;
        }
    }
    void Finish(bool bWon,int Points,const FString& Summary){
        if(Page!=EPage::Playing || !Mode)return;
        Won=bWon;RoundScore=FMath::Max(0,Points);Recap=Summary;
        LastStars=Won ? 1+int(Goals[0])+int(Goals[1]) : 0;
        NewStars=LastStars>BestStars[Mode];
        BestStars[Mode]=FMath::Max(LastStars,BestStars[Mode]);
        PreviousBest=Top[Mode];
        UE_LOG(LogTemp,Display,TEXT("ARCADE|stars|%d|stars=%d|a=%d|b=%d"),Mode,LastStars,int(Goals[0]),int(Goals[1]));
        Record=RoundScore>Top[Mode];Top[Mode]=FMath::Max(Top[Mode],RoundScore);
        ++Attempts[Mode];if(Won)++Wins[Mode];
        Sound(-1);NextLayer=-1;
        Page=EPage::Results;PageAge=0;SaveProfile();
        Fx(Won?EFeel::Win:EFeel::Bump,.85f);
        UE_LOG(LogTemp,Display,TEXT("ARCADE|end|%d|seed=%d|win=%d|score=%d|time=%.2f|%s"),Mode,Seed,int(Won),RoundScore,Time,*Recap);
    }
