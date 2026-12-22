#pragma once
#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "GameFramework/HUD.h"
#include "LiveStudio.generated.h"

// The six Blueprint calls write these rules once on BeginPlay.
// Every new round reads a fresh copy. One player's changes never enter a save.
struct FArcadeRules
{
    int32 StartFuel = 18;
    int32 SkipCount = 2;
    float InitialZoom = 1.0f;
    int32 TimeLimit = 55;
    float DriveScale = 1.0f;
    float DashDelay = 1.55f;
    int32 WalkSpeed = 463;
    float AlertScale = 1.0f;
    bool LampWarm = false;
    int32 TurnBudget = 22;
    bool StartOverlap = false;
    int32 HintCost = 2;
    int32 ExtraSeconds = 0;
    int32 FastBonus = 100;
    int32 FastPercent = 50;
    int32 ExtraWork = 0;
    bool StormFront = false;
    float DikeHeight = 2.35f;
};

UCLASS()
class ALiveStudioMode : public AGameModeBase
{
    GENERATED_BODY()
public:
    ALiveStudioMode();
    FArcadeRules Rules;

    /** 01 안개섬 인양대의 입력값을 바꾸고 컴파일한 다음 다시 플레이하세요.
     * @param StartFuel 출발할 때 배에 실린 연료  (기본 18, 범위 18~30)
     * @param SkipCount 두 칸을 건너뛰는 급류의 초기 사용 횟수  (기본 2, 범위 1~5)
     * @param CatchWidth 값을 높이면 인양에 성공하는 초록 영역이 넓어진다  (기본 1.0, 범위 1.0~1.7)
     */
    UFUNCTION(BlueprintCallable, Category="Yeoul|Arcade", meta=(DisplayName="01 안개섬 인양대"))
    void SetSalvageRules(
        UPARAM(DisplayName="Start Fuel") int32 StartFuel = 18,
        UPARAM(DisplayName="Skip Count") int32 SkipCount = 2,
        UPARAM(DisplayName="Catch Width") float CatchWidth = 1.0f)
    {
        Rules.StartFuel = FMath::Clamp(StartFuel, 18, 30);
        Rules.SkipCount = FMath::Clamp(SkipCount, 1, 5);
        Rules.InitialZoom = FMath::Clamp(CatchWidth, 1.0f, 1.7f);
    }

    /** 02 번개 배송 로봇의 입력값을 바꾸고 컴파일한 다음 다시 플레이하세요.
     * @param TimeLimit 첫 이동부터 세는 배달 제한 시간(초)  (기본 55, 범위 45~120)
     * @param SpeedScale 로봇 주행 속도와 가속 배율  (기본 1.0, 범위 0.6~1.5)
     * @param DashDelay 돌진을 다시 쓰기까지 걸리는 기본 시간(초)  (기본 1.55, 범위 0.5~3.0)
     */
    UFUNCTION(BlueprintCallable, Category="Yeoul|Arcade", meta=(DisplayName="02 번개 배송 로봇"))
    void SetDeliveryRules(
        UPARAM(DisplayName="Time Limit") int32 TimeLimit = 55,
        UPARAM(DisplayName="Speed Scale") float SpeedScale = 1.0f,
        UPARAM(DisplayName="Dash Delay") float DashDelay = 1.55f)
    {
        Rules.TimeLimit = FMath::Clamp(TimeLimit, 45, 120);
        Rules.DriveScale = FMath::Clamp(SpeedScale, 0.6f, 1.5f);
        Rules.DashDelay = FMath::Clamp(DashDelay, 0.5f, 3.0f);
    }

    /** 03 야생동물 탐험대의 입력값을 바꾸고 컴파일한 다음 다시 플레이하세요.
     * @param WalkSpeed 일반 보행 속도(cm/s). 달리기와 낮은 자세는 별도  (기본 463, 범위 250~630)
     * @param AlertScale 여우의 경계심이 높아지는 속도의 배율  (기본 1.0, 범위 0.25~2.0)
     * @param WarmSunset 체크하면 각 탐험의 날씨를 노을로 고정한다  (기본 false)
     */
    UFUNCTION(BlueprintCallable, Category="Yeoul|Arcade", meta=(DisplayName="03 야생동물 탐험대"))
    void SetExpeditionRules(
        UPARAM(DisplayName="Walk Speed") int32 WalkSpeed = 463,
        UPARAM(DisplayName="Alert Scale") float AlertScale = 1.0f,
        UPARAM(DisplayName="Warm Sunset") bool WarmSunset = false)
    {
        Rules.WalkSpeed = FMath::Clamp(WalkSpeed, 250, 630);
        Rules.AlertScale = FMath::Clamp(AlertScale, 0.25f, 2.0f);
        Rules.LampWarm = WarmSunset;
    }

    /** 04 쌍둥이 광선의 입력값을 바꾸고 컴파일한 다음 다시 플레이하세요.
     * @param TurnBudget 세 방을 통틀어 쓸 수 있는 회전 횟수  (기본 22, 범위 22~36)
     * @param StartAligned 체크하면 첫 방에서 일부 거울이 정답 방향으로 시작한다  (기본 false)
     * @param HintCost F로 거울 하나를 자동 조정할 때 쓰는 횟수  (기본 2, 범위 1~3)
     */
    UFUNCTION(BlueprintCallable, Category="Yeoul|Arcade", meta=(DisplayName="04 쌍둥이 광선"))
    void SetMirrorRules(
        UPARAM(DisplayName="Turn Budget") int32 TurnBudget = 22,
        UPARAM(DisplayName="Start Aligned") bool StartAligned = false,
        UPARAM(DisplayName="Hint Cost") int32 HintCost = 2)
    {
        Rules.TurnBudget = FMath::Clamp(TurnBudget, 22, 36);
        Rules.StartOverlap = StartAligned;
        Rules.HintCost = FMath::Clamp(HintCost, 1, 3);
    }

    /** 05 그림을 찾아줘!의 입력값을 바꾸고 컴파일한 다음 다시 플레이하세요.
     * @param ExtraSeconds 각 막의 두 번째 손님부터 추가되는 시간(초)  (기본 0, 범위 0~5)
     * @param FastBonus 실수 없이 빨리 맞혔을 때 더하는 점수  (기본 100, 범위 0~300)
     * @param FastPercent 제한 시간 중 빠른 성공으로 인정하는 비율(%)  (기본 50, 범위 25~80)
     */
    UFUNCTION(BlueprintCallable, Category="Yeoul|Arcade", meta=(DisplayName="05 그림을 찾아줘!"))
    void SetPictureRules(
        UPARAM(DisplayName="Extra Seconds") int32 ExtraSeconds = 0,
        UPARAM(DisplayName="Fast Bonus") int32 FastBonus = 100,
        UPARAM(DisplayName="Fast Percent") int32 FastPercent = 50)
    {
        Rules.ExtraSeconds = FMath::Clamp(ExtraSeconds, 0, 5);
        Rules.FastBonus = FMath::Clamp(FastBonus, 0, 300);
        Rules.FastPercent = FMath::Clamp(FastPercent, 25, 80);
    }

    /** 06 범람하는 마을의 입력값을 바꾸고 컴파일한 다음 다시 플레이하세요.
     * @param ExtraWork 처음부터 추가로 공사할 수 있는 칸 수  (기본 0, 범위 0~5)
     * @param EarlyStorm 체크하면 폭우의 전반부에 비가 집중된다  (기본 false)
     * @param DikeHeight 빈 땅에 세우는 둑의 높이  (기본 2.35, 범위 1.0~4.0)
     */
    UFUNCTION(BlueprintCallable, Category="Yeoul|Arcade", meta=(DisplayName="06 범람하는 마을"))
    void SetFloodRules(
        UPARAM(DisplayName="Extra Work") int32 ExtraWork = 0,
        UPARAM(DisplayName="Early Storm") bool EarlyStorm = false,
        UPARAM(DisplayName="Dike Height") float DikeHeight = 2.35f)
    {
        Rules.ExtraWork = FMath::Clamp(ExtraWork, 0, 5);
        Rules.StormFront = EarlyStorm;
        Rules.DikeHeight = FMath::Clamp(DikeHeight, 1.0f, 4.0f);
    }
};

UCLASS()
class ALiveStudioHUD : public AHUD
{
    GENERATED_BODY()
public:
    virtual void BeginPlay() override;
    virtual void Tick(float DeltaSeconds) override;
    virtual void DrawHUD() override;
    virtual void EndPlay(const EEndPlayReason::Type Reason) override;
    TSharedPtr<struct FDesk> Desk;
};
