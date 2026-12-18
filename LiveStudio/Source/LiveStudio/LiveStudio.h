#pragma once
#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "GameFramework/HUD.h"
#include "LiveStudio.generated.h"

UCLASS()
class ALiveStudioMode : public AGameModeBase
{
    GENERATED_BODY()
public:
    ALiveStudioMode();
    // Pins on BP_LiveStudio's BeginPlay graph are the six student experiments.
    UFUNCTION(BlueprintCallable,Category="Workshop")
    void ArchiveLens(float InitialZoom=1.0f) { Zoom=FMath::Clamp(InitialZoom,1.f,1.7f); }
    UFUNCTION(BlueprintCallable,Category="Workshop")
    void RobotDrive(float SpeedScale=1.0f) { Drive=FMath::Clamp(SpeedScale,.6f,1.5f); }
    UFUNCTION(BlueprintCallable,Category="Workshop")
    void GalleryTint(bool WarmAccent=false){Warm=WarmAccent;}
    UFUNCTION(BlueprintCallable,Category="Workshop")
    void LightRig(bool StartOverlapped=false){Overlap=StartOverlapped;}
    UFUNCTION(BlueprintCallable,Category="Workshop")
    void TruckSchedule(bool AddOneMinute=false){Minute=AddOneMinute;}
    UFUNCTION(BlueprintCallable,Category="Workshop")
    void RainProfile(bool FrontLoaded=false){Front=FrontLoaded;}
    float Zoom=1,Drive=1;
    bool Warm=false,Overlap=false,Minute=false,Front=false;

};

UCLASS()
class ALiveStudioHUD : public AHUD
{
    GENERATED_BODY()
public:
    virtual void BeginPlay() override;
    virtual void DrawHUD() override;
    virtual void EndPlay(const EEndPlayReason::Type Reason) override;
    TSharedPtr<struct FDesk> Desk;
};
