# 여울 아케이드 11 · Unreal Engine 5.9

[게임별 심화 제작 가이드](../docs/arcade11/README.md) · [편집용 프로젝트 ZIP](https://github.com/ingunbi/smart-content-studio/releases/download/v1.2.0/YeoulArcade11-UE5.9.zip) · [Windows 실행본](https://github.com/ingunbi/smart-content-studio/releases/download/v1.2.0/YeoulArcade11-Windows.zip)

**LiveStudio**는 블루프린트에서 18개 입력을 바꿀 수 있는 여섯 게임입니다. **PracticeLab**은 조건식과 키 입력을 직접 조립해 보는 블루프린트 예제 모음입니다. 편집용 ZIP을 풀면 두 프로젝트가 함께 들어 있습니다. 책 본문의 `LiveStudio`와 폴더를 합치지 마세요.

- 규칙을 바꾸려면 `LiveStudio/LiveStudio.uproject`에서 **Content → Live → BP_LiveStudio → 이벤트 그래프**를 엽니다. 01 Start Fuel을 24로 바꿔 컴파일하고 저장한 다음 **플레이 → 1 → 게임 시작**으로 확인합니다. 처음 값은 18입니다. 세부 동작을 담당하는 C++은 [Source/LiveStudio](LiveStudio/Source/LiveStudio/)에 있습니다.
- 작은 예제로 시작하려면 `PracticeLab/PracticeLab.uproject`의 **Content → Practice**에서 레벨 하나를 엽니다. 처음에는 L_01에서 플레이를 누르세요. 검은 배경 위에 ‘다시 시도’가 뜹니다. 정지한 뒤 BP_CatchTest의 CatchWidth를 1.5로 바꾸고 컴파일하면 다음 플레이에서 ‘인양 성공’이 뜹니다. 나머지 예제와 키는 [레벨별 안내](../docs/arcade11/README.md#완성된-연습-예제-열기)를 참고하세요.

## 편집기 모듈이 필요할 때

PracticeLab은 블루프린트만 사용합니다. LiveStudio 편집용 ZIP에는 Windows 64비트 UE 5.9.0 빌드 61469031용 모듈이 포함됩니다. 저장소를 직접 복제했거나 엔진 빌드가 달라 모듈을 다시 만들라는 안내가 보이면 다음 절차로 LiveStudio를 빌드하세요.

1. Windows에서 UE 5.9, Visual Studio 2022의 C++ 빌드 도구와 Windows SDK를 준비합니다.
2. `YeoulArcade11/LiveStudio`에서 PowerShell을 엽니다. 편집용 ZIP을 받았다면 압축을 푼 위치의 `LiveStudio` 폴더입니다.
3. 첫 줄의 엔진 경로를 설치 위치에 맞춰 실행합니다.

```powershell
$UE = 'C:\Program Files\Epic Games\UE_5.9'
$project = (Resolve-Path -LiteralPath '.\LiveStudio.uproject').Path
& "$UE\Engine\Build\BatchFiles\Build.bat" LiveStudioEditor Win64 Development "-Project=$project" -WaitMutex
if ($LASTEXITCODE -eq 0) {
    & "$UE\Engine\Binaries\Win64\UnrealEditor.exe" $project
}
```
