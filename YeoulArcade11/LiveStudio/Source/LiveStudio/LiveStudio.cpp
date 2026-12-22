#include "LiveStudio.h"
#include "Modules/ModuleManager.h"
#include "Engine/Canvas.h"
#include "CanvasItem.h"
#include "BatchedElements.h"
#include "CanvasTypes.h"
#include "GlobalRenderResources.h"
#include "Fonts/SlateFontInfo.h"
#include "Engine/Engine.h"
#include "Engine/Font.h"
#include "Engine/Texture2D.h"
#include "Engine/World.h"
#include "Engine/GameViewportClient.h"
#include "InputKeyEventArgs.h"
#include "Camera/CameraActor.h"
#include "Camera/CameraComponent.h"
#include "Components/AudioComponent.h"
#include "Kismet/GameplayStatics.h"
#include "Materials/MaterialInterface.h"
#include "ProceduralMeshComponent.h"
#include "Sound/SoundBase.h"
#include "UnrealClient.h"
#include "Widgets/SWindow.h"
#include "UObject/StrongObjectPtr.h"
#include "Misc/FileHelper.h"
#include "Misc/Paths.h"
#include "TrailAudio.inl"

IMPLEMENT_PRIMARY_GAME_MODULE(FDefaultGameModuleImpl, LiveStudio, "LiveStudio");

static FLinearColor Ink112(uint32 RGB, float Opacity=1.f){
    FLinearColor Linear=FLinearColor::FromSRGBColor(FColor(RGB>>16,(RGB>>8)&255,RGB&255,255));
    Linear.A=Opacity;
    return Linear;
}
enum class EFeel : uint8 { Latch, Bump, Snap, Win, Shutter, Step, Whoosh, Error, Motor, Plant, Drop, Chime, Horn, Rain, Paper, Stamp, Glow, Count };
static const TCHAR* const FeelName[] = {TEXT("Latch"), TEXT("Bump"), TEXT("Snap"), TEXT("Win"), TEXT("Shutter"), TEXT("Step"), TEXT("Whoosh"), TEXT("Error"), TEXT("Motor"), TEXT("Plant"), TEXT("Drop"), TEXT("Chime"), TEXT("Horn"), TEXT("Rain"), TEXT("Paper"), TEXT("Stamp"), TEXT("Glow")};
struct FDesk : FArcadeRules
{
    APlayerController* PC=nullptr;
    UCanvas* C=nullptr;
    UFont* Font=nullptr;
    ACameraActor* Cam=nullptr;
    UProceduralMeshComponent* Mesh=nullptr;
    // Separate components keep animated vertices from invalidating static scenery.
    UProceduralMeshComponent *Terrain10=nullptr,*Foliage10=nullptr;
    bool UsingWoods=false,KeepActors=false,LimitFrames=false,HeadlessTest=false,Eco=false;
    bool PreviousDisableWorld=false;
    float PriorLimit=0,AppliedLimit=-1;
    TStrongObjectPtr<UTexture2D> Print;
    TStrongObjectPtr<USoundBase> Bells[8],Effects[3];
    TWeakObjectPtr<UAudioComponent> Audio;
    // Flat-colour shapes use a triangle fan. Keep one colour and one copy of
    // each point per shape. As with FCanvasTriangleItem, the canvas owns the
    // final vertices after Draw, so the two scratch arrays can be reused.
    struct FShapes11 final : FCanvasItem {
        struct FShape { FLinearColor Tint; int32 Count; };
        TArray<FVector2f> Points;
        TArray<FShape> Shapes;
        FShapes11():FCanvasItem(FVector2D::ZeroVector){BlendMode=SE_BLEND_Translucent;}
        void Add(FVector2D P){Points.Emplace(float(P.X),float(P.Y));}
        void Fan(const FLinearColor& Tint,int32 Count){Shapes.Add(FShape{Tint,Count});}
        using FCanvasItem::Draw;
        virtual void Draw(FCanvas* Out) override {
            FBatchedElements* Elements=Out->GetBatchedElements(FCanvas::ET_Triangle,nullptr,GWhiteTexture,BlendMode);
            Elements->ReserveVertices(Points.Num());
            Elements->ReserveTriangles(Points.Num()-2*Shapes.Num(),GWhiteTexture,BlendMode);
            const auto Id=Out->GetHitProxyId();
            const FVector2f UV(.5f,.5f);
            int32 Index=0;
            for(const auto& Shape:Shapes){
                int32 Origin=0,Prev=0;
                for(int32 J=0;J<Shape.Count;++J){
                    const auto P=Points[Index++];
                    const int32 Next=Elements->AddVertexf(FVector4f(P.X,P.Y,0,1),UV,Shape.Tint,Id);
                    if(J==0)Origin=Next;
                    else if(J>=2)Elements->AddTriangle(Origin,Prev,Next,GWhiteTexture,BlendMode);
                    Prev=Next;
                }
            }
        }
    } Batch;
    TArray<FVector> Vertices;
    TArray<FColor> Colors;
    TArray<int32> Indices;
    float X=0,Y=0,DX=0,DY=0,Dt=0,Time=0,Scale=1,OX=0,OY=0;
    bool Down=false,Press=false,Release=false,Right=false;
    FString Tip;
    int Mode=0;
    // Each action can have a transient sound and at most one continuous layer.
    static constexpr int LayerCount=int(EFeel::Count);
    TStrongObjectPtr<USoundBase> Cues[LayerCount];
    TWeakObjectPtr<UAudioComponent> Layer;
    float Cooldown[LayerCount]={};
    bool Muted=false;
    int ActiveLayer=-1,NextLayer=-1;
    float LayerGain=0.f,LayerPitch=1.f;
    void Fx(EFeel Cue,float Gain=1.f,float Pitch=1.f){
        int I=int(Cue);
        if(Muted||!Cues[I].IsValid()||Cooldown[I]>0) return;
        Cooldown[I]=(Cue==EFeel::Plant||Cue==EFeel::Snap)?.042f:.066f;
        UGameplayStatics::PlaySound2D(PC,Cues[I].Get(),.56f*FMath::Clamp(Gain,0.f,1.3f),FMath::Clamp(Pitch,.45f,2.f));
        if(Replay)UE_LOG(LogTemp,Display,TEXT("FEEL|fx|%s"),FeelName[I]);
    }
    void Bed(EFeel Id,float Gain=1.f,float Pitch=1.f){
        if(!Muted&&Gain>.001f){NextLayer=int(Id);LayerGain=.58f*FMath::Clamp(Gain,0.f,1.f);LayerPitch=FMath::Clamp(Pitch,.35f,2.2f);}
    }
    void UpdateLayer(){
        if(NextLayer!=ActiveLayer){
            if(Layer.IsValid())Layer->FadeOut(.075f,0.f);
            Layer.Reset();ActiveLayer=NextLayer;
            if(NextLayer>=0 && Cues[NextLayer].IsValid()){
                Layer=UGameplayStatics::SpawnSound2D(PC,Cues[NextLayer].Get(),LayerGain,LayerPitch);
                if(Replay)UE_LOG(LogTemp,Display,TEXT("FEEL|layer|%s|%d"),FeelName[NextLayer],int32(Layer.IsValid()));
            }
        }else if(NextLayer>=0 && Layer.IsValid()){
            Layer->SetVolumeMultiplier(LayerGain);Layer->SetPitchMultiplier(LayerPitch);
        }
        NextLayer=-1;
    }
    void LoadFeel(){
        int Ready=0;
        for(int I=0;I<LayerCount;I++){
            Cues[I].Reset(LoadObject<USoundBase>(nullptr,*FString::Printf(TEXT("/Game/Live/Feel/%s.%s"),FeelName[I],FeelName[I])));
            if(Cues[I].IsValid()) ++Ready;
        }
        UE_LOG(LogTemp,Display,TEXT("FEEL|sounds=%d"),Ready);
    }
    void Sound(int N){
        if(Audio.IsValid()) Audio->Stop();
        if(!Muted && N>=0 && N<3 && Effects[N].IsValid()) Audio=UGameplayStatics::SpawnSound2D(PC,Effects[N].Get(),.7f);
    }
    void Tone(int N){
        if(!Muted && N>=0 && N<8 && Bells[N].IsValid()) UGameplayStatics::PlaySound2D(PC,Bells[N].Get(),.42f);
    }
    bool Over(float A,float B,float W,float H) const {return X>=A && Y>=B && X<A+W && Y<B+H;}
    FVector2D Pt(float A,float B)const {return FVector2D(OX+A*Scale,OY+B*Scale);}
    void Flush(){
        if(Batch.Shapes.Num()){
            C->DrawItem(Batch);
            Batch.Points.Reset();Batch.Shapes.Reset();
        }
    }
    void Tri(FVector2D A,FVector2D B,FVector2D Z,const FLinearColor& Col){
        Batch.Fan(Col,3);
        Batch.Add(A);Batch.Add(B);Batch.Add(Z);
    }
    void Rect(float A,float B,float W,float H,uint32 Color,float Alpha=1){
        const auto Col=Ink112(Color,Alpha);
        Batch.Fan(Col,4);
        Batch.Add(Pt(A,B));Batch.Add(Pt(A+W,B));Batch.Add(Pt(A+W,B+H));Batch.Add(Pt(A,B+H));
    }
    void Line(float A,float B,float U,float V,uint32 Color,float Width=2,float Alpha=1){
        const auto Col=Ink112(Color,Alpha);
        FVector2D P=Pt(A,B),Q=Pt(U,V),N=FVector2D(V-B,A-U).GetSafeNormal()*(Scale*Width*.5);
        Batch.Fan(Col,4);
        Batch.Add(P-N);Batch.Add(P+N);Batch.Add(Q+N);Batch.Add(Q-N);
    }
    void Disc(float A,float B,float Radius,uint32 Color,float Alpha=1){
        const auto Col=Ink112(Color,Alpha);
        const int N=FMath::Clamp(int(Radius*.52f)+9,10,110);
        // Only the radius and centre change between frames, not the angles.
        struct FRings11 {
            FVector2f Unit[110*111/2];
            FRings11(){
                for(int I=1;I<=110;++I)for(int J=1;J<=I;++J){
                    const float Angle=2*PI*J/I;
                    Unit[I*(I-1)/2+J-1]=FVector2f(FMath::Cos(Angle),FMath::Sin(Angle));
                }
            }
        };
        static const FRings11 Rings;
        Batch.Fan(Col,N+2);
        Batch.Add(Pt(A,B));Batch.Add(Pt(A+Radius,B));
        for(int J=1;J<=N;J++){
            const auto Unit=Rings.Unit[N*(N-1)/2+J-1];
            Batch.Add(Pt(A+Radius*Unit.X,B+Radius*Unit.Y));
        }
    }
    void Poly(std::initializer_list<FVector2D> Points,uint32 Color,float Alpha=1){
        if(Points.size()<3)return;
        Batch.Fan(Ink112(Color,Alpha),int32(Points.size()));
        for(const auto P:Points)Batch.Add(Pt(P.X,P.Y));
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
        const bool Pushed=On && Down;
        if(Pushed) {B+=3;H-=3;}
        Rect(A,B,W,H,On?0xffda86:Selected?0x359991:0x506D82);
        A+=2;B+=2;W-=4;H-=Pushed?4:7;
        Rect(A,B,W,H,On?(Down?0x86DFC1:0xB8F3DB):Selected?0x66E4C7:0x203849);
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
        int J=Vertices.Num();
        // The round end caps of limbs and wheels are triangles. The old
        // duplicate vertex produced an invisible second triangle per cap.
        if(A==Z||Q==Z){
            Vertices.Append({A,B,Q});Colors.Append({Col,Col,Col});
            Indices.Append({J,J+1,J+2});
            return;
        }
        Vertices.Append({A,B,Q,Z});Colors.Append({Col,Col,Col,Col});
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
    // Weld only identical positions and colours. A hash collision is a cache
    // miss, never an approximation. Used once when the trees and terrain load.
    void CompactTerrain(){
        constexpr int32 Slots=16384;
        TArray<int32> Cache,Remap;
        Cache.Init(INDEX_NONE,Slots);
        Remap.SetNumUninitialized(Vertices.Num());
        int32 N=0;
        for(int32 I=0;I<Vertices.Num();++I){
            const auto& P=Vertices[I];
            const auto& K=Colors[I];
            const uint32 Hash=HashCombineFast(GetTypeHash(P),GetTypeHash(K));
            int32& Slot=Cache[Hash&(Slots-1)];
            if(Slot<0||Vertices[Slot]!=P||Colors[Slot]!=K){
                Slot=N++;
                Vertices[Slot]=P;Colors[Slot]=K;
            }
            Remap[I]=Slot;
        }
        int32 Out=0;
        for(int32 I=0;I+2<Indices.Num();I+=3){
            const int32 A=Remap[Indices[I]],B=Remap[Indices[I+1]],C0=Remap[Indices[I+2]];
            if(A==B||A==C0||B==C0)continue;
            Indices[Out++]=A;Indices[Out++]=B;Indices[Out++]=C0;
        }
        Indices.SetNum(Out,EAllowShrinking::No);
        Vertices.SetNum(N,EAllowShrinking::No);
        Colors.SetNum(N,EAllowShrinking::No);
    }
    void Upload(UProceduralMeshComponent* Target){
        auto* S=Target->GetProcMeshSection(0);
        const bool Same=S&&S->ProcVertexBuffer.Num()==Vertices.Num()
            &&S->ProcIndexBuffer.Num()==Indices.Num()
            &&FMemory::Memcmp(S->ProcIndexBuffer.GetData(),Indices.GetData(),Indices.Num()*sizeof(int32))==0;
        if(Same)Target->UpdateMeshSection(0,Vertices,{},{},Colors,{});
        else Target->CreateMeshSection(0,Vertices,Indices,{},{},Colors,{},false);
        Vertices.Reset();Indices.Reset();Colors.Reset();
    }
    void BakeWoods(bool Fixed){
        for(auto& Shade:Colors){
            auto Grade=[](int Q){return uint8((Q*(Q+700))>>10);};
            Shade.R=Grade(Shade.R);Shade.G=Grade(Shade.G);Shade.B=Grade(Shade.B);
        }
        if(Fixed)CompactTerrain();
        Upload(Fixed?Terrain10:Foliage10);
        if(Fixed){Vertices.Empty();Indices.Empty();Colors.Empty();}
    }
    void PublishMesh(){
        if(!UsingWoods&&Terrain10->GetNumSections()){
            Terrain10->ClearAllMeshSections();Foliage10->ClearAllMeshSections();
        }
        if(Vertices.Num())Upload(Mesh);
        else if(!KeepActors&&Mesh->GetNumSections())Mesh->ClearAllMeshSections();
        UsingWoods=false;KeepActors=false;
    }
#include "ArcadeCore.inl"
    // The pointer may cross the board and be released between two HUD draws.
    // Take the start in viewport pixels when the native event arrives.
    FVector2D Stroke09{-1,-1};
    bool StrokePending09=false,StrokeStart09=false;
    void OnBoardPress09(const FInputKeyEventArgs& Args){
        if((Mode!=6&&Mode!=3)||Page!=EPage::Playing||Replay||!Args.Viewport||Args.Key!=EKeys::LeftMouseButton)return;
        if(Args.Event==IE_Pressed||Args.Event==IE_DoubleClick){
            Stroke09={(Args.Viewport->GetMouseX()-OX)/Scale,(Args.Viewport->GetMouseY()-OY)/Scale};
            StrokePending09=true;
        }
    }
    // Optional repeatable rehearsal, driven through the same per-frame controls.
    TArray<FString> Steps;
    TSet<FString> Held,Prior;
    int Step=0,Frames=0;
    bool Snapshot=false,PrintFrame=false;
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
        static const FKey Keys[]={EKeys::A,EKeys::B,EKeys::C,EKeys::D,EKeys::Down,EKeys::E,EKeys::Enter,EKeys::Escape,EKeys::F,EKeys::Five,EKeys::Four,EKeys::H,EKeys::L,EKeys::Left,EKeys::LeftMouseButton,EKeys::N,EKeys::V,EKeys::Z,EKeys::X,EKeys::G,EKeys::I,EKeys::J,EKeys::K,EKeys::U,EKeys::Y,EKeys::Seven,EKeys::Eight,EKeys::Nine,EKeys::Zero,EKeys::BackSpace,EKeys::Tab,EKeys::LeftShift,EKeys::MouseScrollUp,EKeys::MouseScrollDown,EKeys::M,EKeys::O,EKeys::One,EKeys::P,EKeys::Q,EKeys::R,EKeys::Right,EKeys::RightMouseButton,EKeys::S,EKeys::Six,EKeys::SpaceBar,EKeys::T,EKeys::Three,EKeys::Two,EKeys::Up,EKeys::W};
        LastKeys.Reset();
        for(const auto& K:Keys)if(PC->IsInputKeyDown(K)) LastKeys.Add(K);
    }
    void Input(){
        Snapshot=false;PrintFrame=false;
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
        StrokeStart09=StrokePending09;StrokePending09=false;
        if(StrokeStart09&&(Mode==6||Mode==3)&&Page==EPage::Playing)Press=true;
        Tip.Reset();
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
    int LastGroveSeed=0;
    void RollGrove11(){
        const FString Path=FPaths::ProjectSavedDir()/TEXT("SaveGames/LastGrove11.txt");
        if(!LastGroveSeed&&!GIsEditor){
            FString Old;
            if(FFileHelper::LoadFileToString(Old,*Path))
                LastGroveSeed=FMath::Clamp(FCString::Atoi(*Old),0,9999);
        }
        // Within twelve successive seeds there are three sites and four
        // assignments. Never repeat either one on consecutive expeditions.
        if(LastGroveSeed)for(int I=0;I<12;++I){
            if(Seed%3!=LastGroveSeed%3&&(Seed/3)%4!=(LastGroveSeed/3)%4)break;
            Seed=Seed%9999+1;
        }
        LastGroveSeed=Seed;
        if(!GIsEditor){
            IFileManager::Get().MakeDirectory(*FPaths::GetPath(Path),true);
            FFileHelper::SaveStringToFile(FString::FromInt(Seed),*Path);
        }
    }
    void Start(int Index,bool Explain,bool Roll){
        if(Index==0){SelectedCard=Mode; ArrowMode=false;}
        Challenge(false,false);Strategy.Reset();BoardFocus=false;HoldDir=0;
        BoardRow=2;BoardCol=3;
        Sound(-1);Mode=Index;Time=0;PageAge=0;
        World.WoodSound.Stop();World=FWorlds{};Plan=FPlans{};Optics=FOptics{};
        Page=Explain ? EPage::Intro : EPage::Playing;
        if(Mode&&Roll){
            if(Replay){int32 First=1469;FParse::Value(FCommandLine::Get(),TEXT("PlaySeed="),First);
                Seed=Seed==0?FMath::Clamp(First,1,9999):(Seed+2376)%9999+1;}
            else {
                Seed=(Seed+FMath::RandRange(0,9997))%9999+1;
                if(Mode==3)RollGrove11();
            }
        }
        if(auto* G=Cast<ALiveStudioMode>(PC->GetWorld()->GetAuthGameMode())){
            static_cast<FArcadeRules&>(*this) = G->Rules;
            if(Replay && Mode)UE_LOG(LogTemp,Display,TEXT("WORKSHOP|%d|StartFuel=%d|SkipCount=%d|InitialZoom=%g|TimeLimit=%d|DriveScale=%g|DashDelay=%g|WalkSpeed=%d|AlertScale=%g|LampWarm=%d|TurnBudget=%d|StartOverlap=%d|HintCost=%d|ExtraSeconds=%d|FastBonus=%d|FastPercent=%d|ExtraWork=%d|StormFront=%d|DikeHeight=%g"),Mode,
                int(StartFuel), int(SkipCount), double(InitialZoom), int(TimeLimit), double(DriveScale), double(DashDelay), int(WalkSpeed), double(AlertScale), int(LampWarm), int(TurnBudget), int(StartOverlap), int(HintCost), int(ExtraSeconds), int(FastBonus), int(FastPercent), int(ExtraWork), int(StormFront), double(DikeHeight));
        }
        Fx(EFeel::Snap,.69f,Index?.97f+Index*.08f:.79f);
        UE_LOG(LogTemp,Display,TEXT("ARCADE|open|%d|seed=%d|intro=%d"),Mode,Seed,int(Explain));
    }
    // The mirror grid uses one path for focus and click. Never feed the virtual
    // cursor back into mouse deltas or a held key into the next screen.
    int BoardCol=0,BoardRow=0,HoldDir=0;
    float RepeatAt=0;
    bool BoardFocus=false;
    void FocusCell(){
        if(Press||FMath::Abs(DX)+FMath::Abs(DY)>2.f)BoardFocus=false;
        int Dir=0;
        static const FKey Arrows[]={EKeys::Right,EKeys::Down,EKeys::Left,EKeys::Up};
        for(int I=0;I<4;I++)if(Hit(Arrows[I])){Dir=I+1;break;}
        if(Dir){HoldDir=Dir;RepeatAt=ClockUI+.32f;}
        else if(HoldDir&&!Key(Arrows[HoldDir-1]))HoldDir=0;
        else if(HoldDir && ClockUI>=RepeatAt){Dir=HoldDir;RepeatAt=ClockUI+.112f;}
        if(Press)return;

        const float StartX=130.f,StartY=195.f;
        const float StepX=132.f,StepY=132.f;
        if(!BoardFocus && (Dir||Hit(EKeys::Enter))){
            int Cx=FMath::RoundToInt((X-StartX)/StepX),Cy=FMath::RoundToInt((Y-StartY)/StepY);
            if(Cx>=0&&Cx<7&&Cy>=0&&Cy<5){BoardCol=Cx;BoardRow=Cy;}
            BoardFocus=true;
        }
        if(Dir==1||Dir==3)BoardCol=(BoardCol+(Dir==1?1:6))%7;
        if(Dir==2||Dir==4){
            int Stride=1,Rows=5;
            BoardRow=Stride*((BoardRow/Stride+Rows+(Dir==2?1:-1))%Rows);
        }
        if(!BoardFocus)return;
        X=StartX+StepX*BoardCol;Y=StartY+StepY*BoardRow;
        Press=Hit(EKeys::Enter);
    }
    void DrawFocus(){
        const float L=58.f;
        for(int A:{-1,1})for(int B:{-1,1}){
            float U=X+A*L,V=Y+B*L;
            for(int I=0;I<2;I++){
                uint32 Color=I?0xFFF7D2:0x102035;
                Line(U+A*2,V,U-A*24,V,Color,I?5:10);
                Line(U,V+B*2,U,V-B*24,Color,I?5:10);
            }
        }
    }
    void Frame(){
        Input();
        ClockUI+=Dt;PageAge+=Dt;
        for(float& Gap:Cooldown) Gap=FMath::Max(0.f,Gap-Dt);
        if(Hit(EKeys::M)||(Press&&((!Mode&&Over(1395,18,171,50))||(Mode&&Page==EPage::Pause&&Over(811,556,324,55))))){
            Muted=!Muted;Sound(-1);if(Muted)World.WoodSound.Stop();if(!Muted) Fx(EFeel::Snap,.62f);SaveProfile();
        }
        if(Hit(EKeys::V)||(Press&&((!Mode&&Over(1220,18,160,50))||(Mode&&Page==EPage::Pause&&Over(465,556,324,55))))){
            Music=!Music;if(Music)Muted=false;SaveProfile();
        }
        if(!Mode){
            if(Hit(EKeys::Escape)&&PC->GetWorld()->WorldType==EWorldType::Game)FPlatformMisc::RequestExit(false);
            const int Selected=ArcadeHome(*this);
            if(Selected>0){
                Start(Selected,Selected<=4&&Selected!=3,true);
                if(Selected>=5||Selected==3)UE_LOG(LogTemp,Display,TEXT("ARCADE|play|%d|seed=%d|time=0"),Mode,Seed);
            }
        }else{
            const bool WasPlaying=Page==EPage::Playing;
            const bool Escape=Hit(EKeys::Escape);
            const bool TopMenu=Press&&Over(1332,14,234,56);
            const bool OnPause=Page==EPage::Pause;
            const bool TopPause=TopMenu&&(WasPlaying||OnPause);
            const bool GoBack=Hit(EKeys::H)||(TopMenu&&!WasPlaying&&!OnPause)||(OnPause&&Press&&Over(964,643,288,65))||(Escape&&!WasPlaying&&Page!=EPage::Pause);
            const bool ForcePause=!Replay && PC->GetWorld()->WorldType==EWorldType::Game &&
                PC->GetWorld()->GetGameViewport() && PC->GetWorld()->GetGameViewport()->Viewport &&
                !PC->GetWorld()->GetGameViewport()->Viewport->IsForegroundWindow();
            const bool Retry=Hit(EKeys::R)||(OnPause&&Press&&Over(348,643,288,65));
            const bool Shuffle=Hit(EKeys::N)||(OnPause&&Press&&Over(656,643,288,65));
            bool Consume=false;
            if(GoBack) { Start(0,true,false); }
            else if(Retry||Shuffle){Start(Mode,false,Shuffle);Consume=true;}
            else if(WasPlaying&&(Escape||TopPause||ForcePause)){
                Page=EPage::Pause;PageAge=0;Sound(-1);World.WoodSound.Stop();Fx(EFeel::Snap,.55f,.86f);Consume=true;
            }
            if(!Mode) ArcadeHome(*this);
            else{
                if(Page==EPage::Playing){
                    if(Consume){Press=false;Release=false;Down=false;}
                    else Time+=Dt;
                    const float MouseX=X,MouseY=Y;
                    if(!Consume&&Mode==4)FocusCell();
                    switch(Mode){
                        case 1:Optics.Map(*this);break;
                        case 2:World.Robot(*this);break;
                        case 3:World.Show(*this);break;
                        case 4:Optics.Light(*this);break;
                        case 5:Plan.Dispatch(*this);break;
                        case 6:Plan.Garden(*this);break;
                    }
                    if(BoardFocus&&Page==EPage::Playing)DrawFocus();
                    X=MouseX;Y=MouseY;
                }else if(Mode==3 && Page==EPage::Results && World.Winner>=0){
                    // The winning composition is the result screen. Browsing does not
                    // submit the round again, alter its score or start another timer.
                    World.Show(*this);
                    if(!PrintFrame){
                        Rect(1230,102,284,61,0x0E1F30,.91f);
                        for(int I=0;I<3;++I){
                            const float Age=PageAge-.11f-I*.16f;
                            const bool Lit=I<LastStars && Age>=0;
                            const float Peak=FMath::Sin(PI*FMath::Clamp(Age/.29f,0.f,1.f));
                            ArcadeStar(*this,1300+I*71,132,23+6*Peak,Lit,Peak);
                            if(Lit&&Age<Dt)Tone(3+I*2);
                        }
                        if(PageAge>.35f && Press){
                            if(Over(997,747,221,66))Start(3,false,true);
                            else if(Over(1231,747,312,66))Start(0,true,false);
                        }
                    }
                }else{
                    const int Action=ArcadePanel(*this);
                    if(!Consume){
                        if(Page==EPage::Results){
                            if(Action==3)Start(0,true,false);
                            else if(Action==1||Action==2)Start(Mode,false,Action==2);
                        }else if(Action==1||(Page==EPage::Pause&&(Escape||TopPause))){
                            Page=EPage::Playing;PageAge=0;Fx(EFeel::Chime,.58f);
                            UE_LOG(LogTemp,Display,TEXT("ARCADE|play|%d|seed=%d|time=%.2f"),Mode,Seed,Time);
                        }
                    }
                }
                if(Mode&&!PrintFrame)ArcadeBar(*this);
            }
        }
        if(Snapshot)UE_LOG(LogTemp,Display,TEXT("ARCADE|state|%d|%d|%.3f|seed=%d"),Mode,int(Page),Time,Seed);
        if(OX>0){Rect(-OX/Scale-1,0,OX/Scale+1,900,0x08141C);Rect(1600,0,OX/Scale+1,900,0x08141C);}
        if(OY>0){Rect(0,-OY/Scale-1,1600,OY/Scale+1,0x08141C);Rect(0,900,1600,OY/Scale+1,0x08141C);}
        UpdateTheme();UpdateLayer();RememberKeys();PublishMesh();Flush();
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
    auto NewLayer=[&](){
        auto* M=NewObject<UProceduralMeshComponent>(Scene);
        M->SetupAttachment(D.Mesh);
        M->SetCollisionEnabled(ECollisionEnabled::NoCollision);
        M->SetCanEverAffectNavigation(false);
        M->SetCastShadow(false);
        M->SetMaterial(0,D.Mesh->GetMaterial(0));
        M->RegisterComponent();
        return M;
    };
    D.Terrain10=NewLayer();D.Foliage10=NewLayer();
    D.Print.Reset(LoadObject<UTexture2D>(nullptr,TEXT("/Game/Live/Print07.Print07")));
    const TCHAR* Clips[]={TEXT("door"),TEXT("relief"),TEXT("window")};
    for(int I=0;I<3;I++)D.Effects[I].Reset(LoadObject<USoundBase>(nullptr,*FString::Printf(TEXT("/Game/Studio/Media/show/%s.%s"),Clips[I],Clips[I])));
    for(int I=0;I<8;I++)D.Bells[I].Reset(LoadObject<USoundBase>(nullptr,*FString::Printf(TEXT("/Game/Live/Bell%d.Bell%d"),I,I)));
    D.LoadFeel();
    D.Font=GEngine->GetLargeFont();
    FString Demo;
    if(FParse::Value(FCommandLine::Get(),TEXT("LessonReplay="),Demo)&&FParse::Param(FCommandLine::Get(),TEXT("unattended"))){
        D.Replay=FFileHelper::LoadFileToStringArray(D.Steps,*Demo);
        IFileManager::Get().MakeDirectory(*FPaths::Combine(FPaths::ProjectSavedDir(),TEXT("Screenshots")),true);
    }
    if(!D.Replay)if(auto* VC=GetWorld()->GetGameViewport())
        VC->OnInputKey().AddSP(Desk.ToSharedRef(),&FDesk::OnBoardPress09);
    D.HeadlessTest=D.Replay&&FParse::Param(FCommandLine::Get(),TEXT("BudgetTest"));
    D.Eco=FParse::Param(FCommandLine::Get(),TEXT("YeoulEco"));
    D.LimitFrames=!GIsEditor&&GetWorld()->WorldType==EWorldType::Game&&GEngine&&(!D.Replay||D.HeadlessTest);
    if(D.LimitFrames){
        D.PriorLimit=GEngine->GetMaxFPS();
        if(auto* VC=GetWorld()->GetGameViewport())D.PreviousDisableWorld=VC->bDisableWorldRendering;
    }
    D.ReadProfile();
    if(D.LimitFrames&&!D.Replay&&FParse::Param(FCommandLine::Get(),TEXT("YeoulFox")))
        static_cast<FWorkshopDesk&>(D).Start(3,false,true);
    UE_LOG(LogTemp,Display,TEXT("LIVE|home|%s|replay=%d"),*GetWorld()->GetAuthGameMode()->GetClass()->GetName(),D.Replay);
}
// Tick still runs with a minimized window. Frame caps are local to the
// standalone game, never the editor or the regular frame-by-frame verifier.
void ALiveStudioHUD::Tick(float DeltaSeconds){
    Super::Tick(DeltaSeconds);
    if(!Desk||!Desk->LimitFrames||!GEngine||!GetWorld())return;
    auto& D=static_cast<FWorkshopDesk&>(*Desk);
    auto* VC=GetWorld()->GetGameViewport();
    if(!VC||!VC->Viewport)return;
    const auto Win=VC->GetWindow();
    const bool Background=!D.HeadlessTest&&(!VC->Viewport->IsForegroundWindow()||(Win.IsValid()&&Win->IsWindowMinimized()));
    const bool Active=D.Mode&&D.Page==FDesk::EPage::Playing;
    const bool Photo=D.Mode==3&&(D.World.Hold10||D.Page==FDesk::EPage::Results);
    const bool WorldVisible=(D.Mode==2&&Active)||(D.Mode==3&&(Active||D.Page==FDesk::EPage::Results));
    VC->bDisableWorldRendering=D.PreviousDisableWorld||!WorldVisible;
    const bool Settled=D.PageAge>.85f&&(!Photo||D.World.Review10>.65f);
    const float Idle=Settled?(D.Eco?12.f:15.f):24.f;
    const bool Watching=Active&&D.Mode==3&&D.Time-D.World.LastMotion11>.85f;
    const float Goal=Background?3.f:!Active||Photo?Idle:Watching?(D.Eco?15.f:24.f):D.Eco?30.f:60.f;
    const float Limit=D.PriorLimit>0?FMath::Min(Goal,D.PriorLimit):Goal;
    if(D.AppliedLimit!=Limit||GEngine->GetMaxFPS()!=Limit){
        GEngine->SetMaxFPS(Limit);
        D.AppliedLimit=Limit;
    }
}
void ALiveStudioHUD::EndPlay(const EEndPlayReason::Type Reason){
    if(Desk&&Desk->LimitFrames){
        if(GEngine&&Desk->AppliedLimit==GEngine->GetMaxFPS())GEngine->SetMaxFPS(Desk->PriorLimit);
        if(GetWorld())if(auto* VC=GetWorld()->GetGameViewport())VC->bDisableWorldRendering=Desk->PreviousDisableWorld;
    }
    if(Desk&&GetWorld())if(auto* VC=GetWorld()->GetGameViewport())VC->OnInputKey().RemoveAll(Desk.Get());
    if(Desk){static_cast<FWorkshopDesk&>(*Desk).World.WoodSound.Stop();if(Desk->Backing.IsValid())Desk->Backing->Stop();Desk->Sound(-1);if(Desk->Layer.IsValid())Desk->Layer->Stop();}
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
