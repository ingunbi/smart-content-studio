#include "LiveStudio.h"
#include "Modules/ModuleManager.h"
#include "Engine/Canvas.h"
#include "CanvasItem.h"
#include "GlobalRenderResources.h"
#include "Fonts/SlateFontInfo.h"
#include "Engine/Engine.h"
#include "Engine/Font.h"
#include "Engine/Texture2D.h"
#include "Engine/World.h"
#include "Engine/GameViewportClient.h"
#include "Camera/CameraActor.h"
#include "Camera/CameraComponent.h"
#include "Components/AudioComponent.h"
#include "Kismet/GameplayStatics.h"
#include "Materials/MaterialInterface.h"
#include "ProceduralMeshComponent.h"
#include "Sound/SoundBase.h"
#include "UnrealClient.h"
#include "UObject/StrongObjectPtr.h"
#include "Misc/FileHelper.h"
#include "Misc/Paths.h"

IMPLEMENT_PRIMARY_GAME_MODULE(FDefaultGameModuleImpl, LiveStudio, "LiveStudio");

static FLinearColor Ink112(uint32 RGB, float Opacity=1.f){
    FLinearColor Linear=FLinearColor::FromSRGBColor(FColor(RGB>>16,(RGB>>8)&255,RGB&255,255));
    Linear.A=Opacity;
    return Linear;
}
struct FDesk
{
    APlayerController* PC=nullptr;
    UCanvas* C=nullptr;
    UFont* Font=nullptr;
    ACameraActor* Cam=nullptr;
    UProceduralMeshComponent* Mesh=nullptr;
    TStrongObjectPtr<UTexture2D> Print;
    TStrongObjectPtr<USoundBase> Bells[8],Effects[3];
    TWeakObjectPtr<UAudioComponent> Audio;
    TArray<FCanvasUVTri> Batch;
    TArray<FVector> Vertices;
    TArray<FColor> Colors;
    TArray<int32> Indices;
    float X=0,Y=0,DX=0,DY=0,Dt=0,Time=0,Scale=1,OX=0,OY=0;
    bool Down=false,Press=false,Release=false,Right=false;
    FString Tip;
    int Mode=0;
    void Sound(int N){
        if(Audio.IsValid()) Audio->Stop();
        if(N>=0 && N<3 && Effects[N].IsValid()) Audio=UGameplayStatics::SpawnSound2D(PC,Effects[N].Get(),.7f);
    }
    void Tone(int N){
        if(N>=0 && N<8 && Bells[N].IsValid()) UGameplayStatics::PlaySound2D(PC,Bells[N].Get(),.42f);
    }
    bool Over(float A,float B,float W,float H) const {return X>=A && Y>=B && X<A+W && Y<B+H;}
    FVector2D Pt(float A,float B)const {return FVector2D(OX+A*Scale,OY+B*Scale);}
    void Flush(){
        if(Batch.Num()){
            FCanvasTriangleItem Item(Batch,GWhiteTexture);
            Item.BlendMode=SE_BLEND_Translucent;
            C->DrawItem(Item);
            Batch.Reset();
        }
    }
    void Tri(FVector2D A,FVector2D B,FVector2D Z,const FLinearColor& Col){
        auto& T=Batch.AddDefaulted_GetRef();
        T.V0_Pos=A;T.V1_Pos=B;T.V2_Pos=Z;
        T.V0_UV=T.V1_UV=T.V2_UV=FVector2D(.5,.5);
        T.V0_Color=T.V1_Color=T.V2_Color=Col;
    }
    void Rect(float A,float B,float W,float H,uint32 Color,float Alpha=1){
        const auto Col=Ink112(Color,Alpha);
        Tri(Pt(A,B),Pt(A+W,B),Pt(A+W,B+H),Col);Tri(Pt(A,B),Pt(A+W,B+H),Pt(A,B+H),Col);
    }
    void Line(float A,float B,float U,float V,uint32 Color,float Width=2,float Alpha=1){
        const auto Col=Ink112(Color,Alpha);
        FVector2D P=Pt(A,B),Q=Pt(U,V),N=FVector2D(V-B,A-U).GetSafeNormal()*(Scale*Width*.5);
        Tri(P-N,P+N,Q+N,Col);Tri(P-N,Q+N,Q-N,Col);
    }
    void Disc(float A,float B,float Radius,uint32 Color,float Alpha=1){
        const auto Col=Ink112(Color,Alpha);
        const int N=FMath::Clamp(int(Radius*.52f)+9,10,110);
        FVector2D First=Pt(A,B),Last=Pt(A+Radius,B);
        for(int J=1;J<=N;J++){
            float Angle=2*PI*J/N;
            FVector2D Next=Pt(A+Radius*FMath::Cos(Angle),B+Radius*FMath::Sin(Angle));
            Tri(First,Last,Next,Col);Last=Next;
        }
    }
    void Poly(std::initializer_list<FVector2D> Points,uint32 Color,float Alpha=1){
        int I=0;FVector2D First(0,0),Last(0,0);auto Col=Ink112(Color,Alpha);
        for(auto P:Points){
            FVector2D Next=Pt(P.X,P.Y);
            if(I==0)First=Next;
            if(I>1)Tri(First,Last,Next,Col);
            Last=Next;++I;
        }
    }
    void Txt(float A,float B,const FString& Str,float Size,uint32 Color,float Align=0){
        if(Str.IsEmpty())return;
        Flush();
        // Rasterize at native screen resolution. Scaling the small engine font blurs Hangul.
        struct FLabel112 : FCanvasTextItem {
            using FCanvasTextItem::FCanvasTextItem;
            FVector2D Measure()const{return GetTextSize(1.f);}
        };
        FSlateFontInfo Info=Font->GetLegacySlateFontInfo();
        Info.Size=FMath::Max(8,FMath::RoundToInt(Size*Scale*.616f));
        auto Pos=Pt(A,B);
        FLabel112 Label(Pos,FText::FromString(Str),Info,Ink112(Color));
        const FVector2D Bounds=Label.Measure();
        Label.Position.X=FMath::RoundToDouble(Pos.X-Bounds.X*Align);
        Label.Position.Y=FMath::RoundToDouble(Pos.Y+(Size*Scale-Bounds.Y)*.5);
        C->DrawItem(Label);
    }
    bool Button(float A,float B,float W,float H,const FString& Label,bool Selected=false){
        bool On=Over(A,B,W,H);
        Rect(A,B,W,H,On?0xB8F3DB:Selected?0x66E4C7:0x203849);
        Txt(A+W*.5f,B+H*.5f-12,Label,24,On||Selected?0x102031:0xF1F5F5,.5f);
        return On&&Press;
    }
    void Photo(float A,float B,float W,float Opacity){
        Flush();
        if(Print.IsValid())C->K2_DrawTexture(Print.Get(),Pt(A,B),FVector2D(W*Scale,W*.525*Scale),
            FVector2D(74./1280.,188./720.),FVector2D(800./1280.,420./720.),FLinearColor(1,1,1,Opacity));
    }
    void Camera(FVector Eye,FVector At,float Fov=75){
        Cam->SetActorLocationAndRotation(Eye,(At-Eye).Rotation());
        Cam->GetCameraComponent()->SetFieldOfView(Fov);
    }
    void Face(FVector A,FVector B,FVector Q,FVector Z,uint32 Color){
        auto Normal=FVector::CrossProduct(B-A,Q-A).GetSafeNormal();
        auto Shade=.66f+.29f*Normal.Z-.18f*Normal.Y+.11f*Normal.X;
        FColor Col=(Ink112(Color)*float(Shade)).ToFColor(true);Col.A=255;
        int J=Vertices.Num();Vertices.Append({A,B,Q,Z});Colors.Append({Col,Col,Col,Col});
        Indices.Append({J,J+1,J+2,J,J+2,J+3});
    }
    void Box(FVector Center,FVector Full,uint32 Color,float Yaw=0,float Pitch=0,float Roll=0){
        FQuat Spin=FRotator(Pitch,Yaw,Roll).Quaternion();
        FVector A=Spin.GetAxisX()*Full.X*.5,B=Spin.GetAxisY()*Full.Y*.5,Z=Spin.GetAxisZ()*Full.Z*.5;
        auto End=[&](FVector N,FVector U,FVector V){
            FVector P=Center+N;Face(P-U-V,P+U-V,P+U+V,P-U+V,Color);
            P=Center-N;Face(P-U-V,P-U+V,P+U+V,P+U-V,Color);
        };
        End(A,B,Z);End(B,Z,A);End(Z,A,B);
    }
    void Cyl(FVector Center,float Radius,float Height,uint32 Color,int Sides=16){
        FVector Up(0,0,Height*.5),P=Center+FVector(Radius,0,0);
        for(int I=1;I<=Sides;I++){
            float T=I*2*PI/Sides;
            FVector Q=Center+FVector(Radius*FMath::Cos(T),Radius*FMath::Sin(T),0);
            Face(P-Up,Q-Up,Q+Up,P+Up,Color);Face(Center+Up,P+Up,Q+Up,Center+Up,Color);
            Face(Center-Up,Q-Up,P-Up,Center-Up,Color);P=Q;
        }
    }
    void Ball(FVector Center,FVector Radii,uint32 Color){
        auto Point=[&](int I,int J){double T=I*UE_DOUBLE_PI/6,Z=J*UE_DOUBLE_PI/6;
            return Center+Radii*FVector(FMath::Cos(T)*FMath::Cos(Z),FMath::Sin(T)*FMath::Cos(Z),FMath::Sin(Z));};
        for(int J=-3;J<3;J++)for(int I=0;I<12;I++)Face(Point(I,J),Point(I+1,J),Point(I+1,J+1),Point(I,J+1),Color);
    }
    void PublishMesh(){
        if(Vertices.Num()){
            Mesh->CreateMeshSection(0,Vertices,Indices,{},{},Colors,{},false);
            Vertices.Reset();Indices.Reset();Colors.Reset();
        }else if(Mesh->GetNumSections())Mesh->ClearAllMeshSections();
    }
    float DriveScale=1,InitialZoom=1;
    bool LampWarm=false,ExtraMinute=false,StormFront=false,StartOverlap=false;
    // Optional repeatable rehearsal, driven through the same per-frame controls.
    TArray<FString> Steps;
    TSet<FString> Held,Prior;
    int Step=0,Frames=0;
    bool Snapshot=false;
    bool Replay=false;
    bool Key(FKey K)const{return Replay?Held.Contains(K.ToString()):PC->IsInputKeyDown(K);}
    // Movement uses continuous input. Each toggle fires once until the key is released.
    TSet<FKey> LastKeys;
    bool Hit(FKey K)const{
        if(Replay) return Held.Contains(K.ToString())&&!Prior.Contains(K.ToString());
        return !LastKeys.Contains(K)&&(PC->IsInputKeyDown(K)||PC->WasInputKeyJustPressed(K));
    }
    void RememberKeys(){
        if(Replay)return;
        static const FKey Keys[]={EKeys::A,EKeys::B,EKeys::C,EKeys::D,EKeys::Down,EKeys::E,EKeys::Enter,EKeys::Escape,EKeys::F,EKeys::Five,EKeys::Four,EKeys::H,EKeys::L,EKeys::Left,EKeys::LeftMouseButton,EKeys::O,EKeys::One,EKeys::P,EKeys::Q,EKeys::R,EKeys::Right,EKeys::RightMouseButton,EKeys::S,EKeys::Six,EKeys::SpaceBar,EKeys::T,EKeys::Three,EKeys::Two,EKeys::Up,EKeys::W};
        LastKeys.Reset();
        for(const auto& K:Keys)if(PC->IsInputKeyDown(K)) LastKeys.Add(K);
    }
    void Input(){
        Snapshot=false;
        float PrevX=X,PrevY=Y;
        if(Replay){
            Prior=Held;Dt=1.f/30;
            if(Frames<=0){
                if(Step>=Steps.Num()){
                    FPlatformMisc::RequestExit(false);return;
                }
                TArray<FString> Cells;Steps[Step++].ParseIntoArrayWS(Cells);
                if(Cells.Num()<4){FPlatformMisc::RequestExit(false);return;}
                Frames=FCString::Atoi(*Cells[0]);X=FCString::Atof(*Cells[1]);Y=FCString::Atof(*Cells[2]);
                Held.Reset();
                for(int I=3;I<Cells.Num();++I){
                    if(Cells[I].StartsWith(TEXT("@"))){
                        Snapshot=true;
                        FString Id=FPaths::MakeValidFileName(Cells[I].Mid(1));
                        FScreenshotRequest::RequestScreenshot(FPaths::Combine(FPaths::ProjectSavedDir(),TEXT("Screenshots"),Id+TEXT(".png")),false,false);
                        UE_LOG(LogTemp,Display,TEXT("LIVE|shot|%s|%d"),*Id,Mode);
                    }else Held.Add(Cells[I]);
                }
            }
            --Frames;
        }else{
            float MX=0,MY=0;
            if(PC->GetMousePosition(MX,MY)){X=(MX-OX)/Scale;Y=(MY-OY)/Scale;}
        }
        DX=X-PrevX;DY=Y-PrevY;
        bool Before=Down;
        Down=Key(EKeys::LeftMouseButton);Press=Hit(EKeys::LeftMouseButton)||(!Before&&Down);
        Release=Before&&!Down;Right=Key(EKeys::RightMouseButton);
        Time+=Dt;Tip.Reset();
    }
};
#include "Worlds.inl"
#include "Plans.inl"
#include "Optics.inl"
#include "Front.inl"
struct FWorkshopDesk : FDesk
{
    FWorlds World;
    FPlans Plan;
    FOptics Optics;
    void Start(int Index){
        Sound(-1);Mode=Index;Time=0;
        World=FWorlds{};Plan=FPlans{};Optics=FOptics{};
        if(auto* G=Cast<ALiveStudioMode>(PC->GetWorld()->GetAuthGameMode())){
            InitialZoom=G->Zoom;DriveScale=G->Drive;LampWarm=G->Warm;StartOverlap=G->Overlap;
            StormFront=G->Front;ExtraMinute=G->Minute;
        }
        Tone(Index);
        UE_LOG(LogTemp,Display,TEXT("LIVE|mode=%d|zoom=%.2f|drive=%.2f|lamp=%d|light=%d|truck=%d|rain=%d"),
        Index,InitialZoom,DriveScale,LampWarm,StartOverlap,ExtraMinute,StormFront);
    }
    void Frame(){
        Input();
        if(Mode&& (Hit(EKeys::H)||(Press&&Over(1370,15,196,54))))Start(0);
        else if(Mode&&(Hit(EKeys::R)||(Press&&Over(1182,15,175,54))))Start(Mode);
        if(!Mode){
            int Pick=Front(*this);
            if(Pick>0)Start(Pick);
        }else{
            switch(Mode){
            case 1: Optics.Map(*this);break;
            case 2: World.Robot(*this);break;
            case 3: World.Show(*this);break;
            case 4: Optics.Light(*this);break;
            case 5: Plan.Dispatch(*this);break;
            case 6: Plan.Garden(*this);break;
            }
            if(Snapshot){
                if(Mode==2) UE_LOG(LogTemp,Display,TEXT("LIVE|robot|job=%d|leg=%d"),World.Job,World.Leg);
                if(Mode==3) UE_LOG(LogTemp,Display,TEXT("LIVE|show|saved=%d|ambient=%d|reverse=%d|late=%d|playing=%d|viewed=%d"),
                    int32(World.SavedView[0]||World.SavedView[1]||World.SavedView[2]),World.Ambient,World.Reverse,World.Late,World.Playing,World.Viewed);
                if(Mode==4) UE_LOG(LogTemp,Display,TEXT("LIVE|light|A=%06X|B=%06X|compare=%d|posted=%d"),
                    Optics.Stored.Center(),Optics.Rig.Center(),Optics.Compare,Optics.Posted);
            }
            TopBar(*this);
        }
        if(OX>0){Rect(-OX/Scale-1,0,OX/Scale+1,900,0x08141C);Rect(1600,0,OX/Scale+1,900,0x08141C);}
        if(OY>0){Rect(0,-OY/Scale-1,1600,OY/Scale+1,0x08141C);Rect(0,900,1600,OY/Scale+1,0x08141C);}
        RememberKeys();PublishMesh();Flush();
    }
};
ALiveStudioMode::ALiveStudioMode(){ HUDClass=ALiveStudioHUD::StaticClass();DefaultPawnClass=nullptr; }
void ALiveStudioHUD::BeginPlay(){
    Super::BeginPlay();
    Desk=MakeShared<FWorkshopDesk>();
    FDesk& D=*Desk;
    auto* PC=GetOwningPlayerController();D.PC=PC;
    PC->bShowMouseCursor=true;
    PC->SetInputMode(FInputModeGameAndUI().SetHideCursorDuringCapture(false).SetLockMouseToViewportBehavior(EMouseLockMode::DoNotLock));
    PC->bAutoManageActiveCameraTarget=false;
    D.Cam=GetWorld()->SpawnActor<ACameraActor>();
    auto* Camera=D.Cam->GetCameraComponent();Camera->bConstrainAspectRatio=false;Camera->SetAspectRatio(16.f/9.f);
    Camera->bOverrideAspectRatioAxisConstraint=true;
    Camera->AspectRatioAxisConstraint=AspectRatio_MaintainXFOV;
    PC->SetViewTarget(D.Cam);
    auto* Scene=GetWorld()->SpawnActor<AActor>();
    D.Mesh=NewObject<UProceduralMeshComponent>(Scene);
    Scene->SetRootComponent(D.Mesh);D.Mesh->RegisterComponent();
    D.Mesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);D.Mesh->SetCastShadow(false);
    D.Mesh->SetMaterial(0,LoadObject<UMaterialInterface>(nullptr,TEXT("/Game/Live/M_Studio.M_Studio")));
    D.Print.Reset(LoadObject<UTexture2D>(nullptr,TEXT("/Game/Live/Print07.Print07")));
    const TCHAR* Clips[]={TEXT("door"),TEXT("relief"),TEXT("window")};
    for(int I=0;I<3;I++)D.Effects[I].Reset(LoadObject<USoundBase>(nullptr,*FString::Printf(TEXT("/Game/Studio/Media/show/%s.%s"),Clips[I],Clips[I])));
    for(int I=0;I<8;I++)D.Bells[I].Reset(LoadObject<USoundBase>(nullptr,*FString::Printf(TEXT("/Game/Live/Bell%d.Bell%d"),I,I)));
    D.Font=GEngine->GetLargeFont();
    FString Demo;
    if(FParse::Value(FCommandLine::Get(),TEXT("LessonReplay="),Demo)&&FParse::Param(FCommandLine::Get(),TEXT("unattended"))){
        D.Replay=FFileHelper::LoadFileToStringArray(D.Steps,*Demo);
        IFileManager::Get().MakeDirectory(*FPaths::Combine(FPaths::ProjectSavedDir(),TEXT("Screenshots")),true);
    }
    UE_LOG(LogTemp,Display,TEXT("LIVE|home|%s|replay=%d"),*GetWorld()->GetAuthGameMode()->GetClass()->GetName(),D.Replay);
}
void ALiveStudioHUD::EndPlay(const EEndPlayReason::Type Reason){
    if(Desk)Desk->Sound(-1);
    Desk.Reset();
    Super::EndPlay(Reason);
}
void ALiveStudioHUD::DrawHUD(){
    if(!Desk||!Canvas||Canvas->SizeX<=0||Canvas->SizeY<=0)return;
    auto& D=static_cast<FWorkshopDesk&>(*Desk);
    D.C=Canvas;D.Dt=FMath::Min(GetWorld()->GetDeltaSeconds(),.067f);
    D.Scale=FMath::Min(Canvas->SizeX/1600.f,Canvas->SizeY/900.f);
    D.OX=(Canvas->SizeX-1600*D.Scale)/2;D.OY=(Canvas->SizeY-900*D.Scale)/2;
    if(D.OY>0) D.Cam->GetCameraComponent()->AspectRatioAxisConstraint=AspectRatio_MaintainXFOV;
    else D.Cam->GetCameraComponent()->AspectRatioAxisConstraint=AspectRatio_MaintainYFOV;
    D.Frame();
}
