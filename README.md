# 스마트 콘텐츠 제작실

김인권 지음 · 아이스큐브랩 발행 《게임엔진을 활용한 스마트 콘텐츠 제작 및 프로젝트 가이드》의 실습 자료입니다. 처음이라면 Windows 실행본을 열고 **물길 기록관 → 의뢰서 읽기 → 두 지점 보기 → 지도 펼치기**를 누르세요. 지도에서 ‘버들굽 나루’ 옆의 원을 찾으면 첫 실습을 시작할 수 있습니다.

## 필요한 파일 하나부터 받기

[수정 실습 자료 v1.0.3](https://github.com/ingunbi/smart-content-studio/releases/tag/v1.0.3) · [파일별 SHA-256](https://github.com/ingunbi/smart-content-studio/releases/download/v1.0.3/SHA256SUMS.txt) · [이전 자료 보관함](https://github.com/ingunbi/smart-content-studio/releases/tag/v1.0.0)

| 원하는 작업 | 내려받을 ZIP | 압축을 푼 뒤 열 파일 |
| --- | --- | --- |
| 에디터 없이 체험하기 | [Windows x64 실행본](https://github.com/ingunbi/smart-content-studio/releases/download/v1.0.3/SmartStudio-Windows-x64.zip) | `Windows/SmartStudio.exe` |
| UE 5.8.4에서 여섯 작품 고치기 | [SmartStudio 5.8 제작 원본](https://github.com/ingunbi/smart-content-studio/releases/download/v1.0.3/SmartStudio-UE5.8-Source.zip) | `SmartStudio/SmartStudio.uproject` · 처음 한 번 아래의 가져오기 실행 |
| UE 5.9에서 여섯 작품 고치기 | [SmartStudio 5.9 호환 사본](https://github.com/ingunbi/smart-content-studio/releases/download/v1.0.3/SmartStudio-UE5.9-Source.zip) | `SmartStudio/SmartStudio.uproject` · 바로 Play |
| 직접 만든 버튼과 핀을 비교하기 | [WidgetLab 5.9 완성 예제](https://github.com/ingunbi/smart-content-studio/releases/download/v1.0.3/WidgetLab-UE5.9.zip) | `WidgetLab/P021/BookLab.uproject` |

각 ZIP을 **서로 다른 폴더**에 모두 풀고, 연습할 때는 폴더를 한 벌 더 복사합니다. 두 제작 파일의 폴더 이름이 같습니다. 엔진이 맞지 않거나 플러그인을 찾지 못하면 원본을 변환하기 전에 파일명과 엔진 버전을 확인하세요. 이 저장소의 `SmartStudio`와 GitHub가 자동으로 만드는 Source code에는 5.8 제작 원본이 들어 있습니다. 5.9에서는 위 표의 호환 사본을 받으세요.

## 위젯과 배차 실습

[쪽별 안내와 문제 해결](WidgetLab/README.md) · [핀 연결과 설정 확대 그림](WidgetLab/Figures)

- **19~25쪽** · 처음부터 만들 때는 빈 프로젝트 `BookLab`을 만듭니다. 21쪽의 완성 예제 `P021`에서 Play → 판독 시작을 눌러 ‘버튼 연결 성공’을 확인하세요. 22~23쪽은 `SmartStudio`에서 진행하고 24쪽은 다시 직접 만든 `BookLab`이나 `P021`의 사본에서 이어 갑니다. 제목이 바뀌는 결과는 `P024`와 비교합니다.
- **44~47쪽, 85~86쪽, 175쪽** · 각각 `P047`, `P086`, `P175`에서 지도 전환과 목적지 선택, 빛 혼합을 확인합니다. 책에서 `SmartStudio`를 쓰는 단계와 헷갈릴 때는 맵 이름보다 프로젝트 파일 이름을 보세요.
- **224~225쪽** · 완성 예제 `P225`에서는 그대로 Play를 누릅니다. `P175`를 이어 쓴다면 새 빈 레벨 `L_Dispatch`에서만 **World Settings → GameMode Override → GameModeBase**로 바꾸고 저장합니다. 지도와 숫자가 겹치지 않는지 봅니다. 화면 왼쪽 위의 숫자를 놓치면 Output Log에서 `39 42 0 0 8`을 찾으세요. [레벨 블루프린트에서 다섯 핀 연결 보기](WidgetLab/Figures/EvaluateStop.png)
- **UE 5.8.4 사용자** · `WidgetLab`의 프로젝트는 5.9용입니다. `Figures` 안의 PNG는 에디터 없이 열 수 있습니다.

## 작품별 자료

| 작품 | 수행하는 일 | 원본 자료와 예제 코드 |
| --- | --- | --- |
| 물길 기록관 | 지도·인화·구술을 비교해 근거가 남는 전시 표찰을 씁니다. | [기록관](SmartStudio/Works/archive) |
| 운반 로봇 정비소 | 두 작업표의 고장 원인을 찾아 로봇으로 시료를 인계합니다. | [정비소](SmartStudio/Works/robot) |
| 야간 개관 연출실 | 컷 순서·조명·자막 시점을 골라 열두 초 상영과 큐시트를 만듭니다. | [연출실](SmartStudio/Works/show) |
| 빛 혼합 공방 | 두 광원의 세기·위치와 글씨색을 바꾸어 포스터를 교정합니다. | [빛 혼합](SmartStudio/Works/light) |
| 이동 전시 배차실 | 적재와 방문 순서를 바꿔 관람 인원과 복귀 시각을 비교합니다. | [배차실](SmartStudio/Works/dispatch) |
| 빗물 정원 설계대 | 포장·정원·강우를 정하고 유출량, 비용과 남는 면적을 비교합니다. | [정원](SmartStudio/Works/garden) |

## 직접 체험하기

Windows x64 실행본의 압축을 모두 푼 뒤 `Windows/SmartStudio.exe`를 엽니다. 첫 화면의 1~3번에서 기본 작품을, 4번 **응용 제작실**에서 나머지 작품을 고릅니다. 마우스 또는 숫자 1~4로 선택하고 H로 작품 목록에 돌아옵니다. 결과물을 남기려면 작품을 떠나기 전에 화면을 캡처하세요.

실행할 때 Visual C++ 런타임이 필요하다는 안내가 뜨면 [Microsoft 공식 다운로드 안내](https://learn.microsoft.com/ko-kr/cpp/windows/latest-supported-vc-redist?view=msvc-170)에서 최신 지원 버전의 **X64** 패키지를 설치한 후 다시 실행합니다. Windows ZIP에는 설치 파일이 없습니다.

## 제작 프로젝트 열기

1. 받은 엔진 버전에 맞춰 작업 사본의 `SmartStudio.uproject`를 엽니다. **Content → Studio → L_Studio**가 열리는지 확인하세요.
2. 5.8.4용은 기존 에셋을 보존했습니다. 지도·사진·배차의 교정 문구와 새 도로도를 화면에 반영할 때 처음 한 번 3~4번을 실행하세요. 5.9용은 반영해 두었습니다. 이후 [Works](SmartStudio/Works)의 `project.py`나 그림·음원을 바꿀 때도 같은 절차를 반복합니다.
3. 일반 터미널에서 `SmartStudio.uproject`가 있는 폴더로 이동해 `python Tools/CheckExhibits.py`를 실행합니다. 기본 결과는 422개 장면, 23개 경로, 273회 전환입니다. 오류가 있으면 수정한 줄을 먼저 확인하세요.
4. 에디터의 Play를 멈추고 **Output Log → Cmd**에 아래 명령을 붙여 넣습니다. 따옴표 안의 경로를 실제 사본의 경로로 바꿉니다.

```text
py "C:/StudioCourse/SmartStudio/Tools/RebuildExhibits.py"
```

기본 사본은 `STUDIO imported 422 scenes and 273 media assets`가 뜨면 Play를 누릅니다. 물길 기록관에서 **의뢰서 읽기 → 두 지점 보기 → 지도 펼치기**를 눌러 M-12 원도 설명이 ‘북안의 원(○)’으로 시작하는지 봅니다. 가져오기 로그의 273은 그림과 음원의 수입니다. 앞의 연결 검사에서 센 전환 횟수와 우연히 같습니다. 에디터에서 고친 내용은 이미 받은 Windows 실행본에 반영되지 않습니다. [프로젝트 사용 안내](SmartStudio/사용안내.txt)

## 책의 코드 실습

| 쪽 | 작업 사본에서 확인할 내용 |
| --- | --- |
| 25~29 | Keys를 확인한 뒤 Play를 다시 누릅니다. 1938년은 **물길 기록관**의 첫 질문에 나옵니다. 1번을 누르면 의뢰서로 넘어갑니다. |
| 33~34, 54 | 원도의 원은 나루, 네모는 창고입니다. ‘돌턱?’ 표시는 1984년 사본에만 있습니다. 사본에서 1번 **원도 다시 보기**를 누릅니다. **사진과 포개기 → M-12와 P-07 채택 → 촬영 위치 미확정**을 고르면 촬영 시점과 장소를 모두 보류합니다. 원도의 4번은 첫 근거 M-12로 이어집니다. |
| 40~41, 49 | 문답에서 **자료 크게 보기 → 자료 닫기 → 면담 카드 → 사진과 나란히**로 이동합니다. 근거 두 장을 이미 채택했다면 4번 **근거 교체**로 돌아가 지도부터 고릅니다. 다시 4번으로 돌아가 이번에는 사진부터 고릅니다. |
| 58, 69~70 | `check_route.py`는 `Works/archive`에 저장하고 그 폴더의 Windows 터미널에서 실행합니다. 기본 전표 그림을 쓰면 `make_assets.py`를 건너뜁니다. 실행하면 직접 고친 그림까지 다시 그립니다. |
| 71~73 | 전표를 추가하면 426개 장면입니다. 4번이 `ledger_fix`로 잘못 이어지면 검사가 멈춥니다. `ledger`로 고친 뒤 가져오고 **새 기증품 L-04**에서 2 → 1, 1 → 1을 차례로 확인합니다. 게시 화면에서 2번으로 돌아왔다면 4 → 1 → 1로 다시 게시한 뒤 3번 **작품 목록**을 누릅니다. 목적지는 `@home`입니다. |
| 78, 103~104 | 청색 시료 17에서 H를 눌러 목록으로 나간 뒤 **운반 로봇 정비소 → 황색 시료 24 → 작업표 검사 → 복귀표 덮어쓰기 → 전방 입력 읽기**를 누릅니다. 타이머는 빈 차가 M에 왔을 때 수동 도착 직후 H로 나가서 1.8초 뒤에도 목록이 남는지 확인합니다. |
| 97, 110~113 | M에서 **도착 장면 보기**를 누르거나 1.8초 기다립니다. 31번을 추가할 때 입구 본문도 아래처럼 바꿉니다. 다시 가져와 31번에서 1번과 2 → 1이 모두 `c_check`에 닿는지 확인합니다. |
| 119~120, 140~141 | 재상영은 첫 컷부터 12초입니다. 늦춤판은 컷마다 첫 1.25초 동안 자막이 없습니다. 편집대와 상영이 끝난 검토 화면에서 각각 4번을 눌러 Next4를 비교합니다. |
| 129, 149 | `Works/show`에서 `python sample.py`로 밝기를 비교합니다. `python make_ticket.py`는 `assets/ticket_click.wav`를 씁니다. 원음이 필요하면 사본에 보관하세요. |
| 150~151 | 도판 세 장과 효과음을 준비하고 150쪽 코드는 한 번만 붙입니다. 입구의 3번으로 시사합니다. **다시 시사**로 빈 관람권이 뜨는지, **시사 취소**로 입구가 열리는지 봅니다. 검인 컷은 147쪽 표에 직접 시간을 기록하고 277쪽대로 다시 가져옵니다. |
| 165, 182, 185 | `Works/light`에서 `python encode_channel.py`, `python points.py`, `python crop.py`를 각각 실행합니다. 뒤의 두 파일에는 Pillow가 필요합니다. 세 번째 명령은 같은 폴더에 `night-entry-111-navy.png`를 저장합니다. |
| 170, 175 | `Works/light`에서 `python light_field.py`를 실행하면 중앙색은 `(201, 178, 203)`입니다. `python check_mix.py`로 두 색을 비교합니다. `sample.py`와 `light_field.py`는 먼저 `python -m pip install Pillow`를 실행하세요. |
| 188~193 | 빛 세기나 잉크를 바꿀 때마다 `Works/light`에서 `python make_assets.py`로 다시 그립니다. 세기가 0.35와 0.70이면 111 중앙색은 (185, 164, 188)입니다. 잉크만 복원해도 이 값은 그대로입니다. |
| 205, 208~211 | `Works/dispatch/project.py`의 VENUES에서 P 이름을 ‘판화관’으로 바꾸고 같은 폴더에서 `python art.py`를 실행합니다. 검사하고 가져와 **차량·도로 자료**의 안내와 도로도를 대조합니다. 서가 도착 후 1번을 세 번 더 누르면 최종 운행표입니다. 다음 실습 전 이름을 ‘인쇄소’로 복원하고 다시 그려 가져옵니다. |
| 228~229 | 228쪽 코드를 추가한 뒤 `HANDOFF_DUE`를 86으로 바꿔 10시 26분 정시 반납을 시험합니다. 90으로 복원하고 다시 가져옵니다. 서가 설치 3분에서 인쇄소부터 가면 7분 지연, 광장부터 가면 4분 여유입니다. |
| 230~233 | 기본값을 검사한 뒤 230쪽의 `for`부터 마지막 두 `assert`까지 지웁니다. 228쪽 반납 코드는 남깁니다. 광장 인수 시각을 26분에서 27분으로 바꿨다면 `Works/dispatch`에서 `python art.py`를 실행하세요. 광장 우선 기본 운행의 복귀 시각은 10시 27분입니다. |
| 264~267, 271 | 기본값에서 **투수 포장 → 중앙 정원 → 앞집중 비**를 고르면 끝 저장량은 290 L입니다. 4번 ‘잔류수 실험’은 `Works/garden`에서 `python after_rain_lab.py`를 실행하고 266쪽 코드를 추가해 가져온 `hand_pcf`에만 나타납니다. 비를 바꿀 때는 5분씩 네 칸을 0 이상의 정수로 입력하고 합계 12 mm를 지키세요. `(6, 4, 2, 0)`으로 바꾸면 끝 저장량은 340 L입니다. |
| 274~275 | 시험으로 `BP_StudioController`의 Held1 기본값을 켰다면 끄고 Compile → Save를 누릅니다. 첫 입력으로 작품이 열려야 합니다. |

### 111쪽에서 31번 일감을 추가할 때

110쪽 코드를 붙인 작업 사본에서만 진행합니다. 111쪽의 `insert` 바로 아래, `WALKTHROUGHS.append` 앞에 다음 문장을 한 번 넣으세요. 기본 사본에는 17번과 24번만 있습니다.

```python
NODES["dispatch"]["body"] = (
    "왼쪽은 17번과 24번의 출발 상태다. "
    "31번은 W에 도착한 뒤 봉인과 수령표를 대조한다."
)
```

### 그림과 글을 함께 바꿀 때

그림을 직접 만들 때는 일반 터미널에서 `python -m pip install Pillow numpy`로 준비합니다. 빗물 정원에서 비를 바꿨다면 `Works/garden`에서 `python make_media.py`를 실행합니다. **잔류수 실험을 연결한 사본은 이어서 `python after_rain_lab.py`도 실행**합니다. 266쪽을 건너뛰었으면 20분 결과에서 마칩니다. 6·4·2·0 조건에서 25분까지 보려면 `after_rain_lab.py`의 OPTIONS를 먼저 확인하세요. 요청량이 230 L이면 50 L가 남습니다. 271쪽과 맞추려면 260으로 복원한 뒤 두 명령을 다시 실행하세요. 20 L가 남습니다. 두 경우 모두 25분 누적 총유출은 650 L입니다.

다시 `SmartStudio` 폴더에서 검사하고 에디터로 가져옵니다. 검사기는 그림을 만들 때 저장한 `assets/*_inputs.json`과 현재 설정을 대조합니다. 파일을 손으로 고치지 마세요. 직접 덧그린 그림이나 편집한 글은 Play에서 눈으로 비교하세요.

## 크레디트

저자 김인권 · 발행처 아이스큐브랩. 화면에 사용한 나눔고딕의 저작권과 이용 조건은 [SIL Open Font License 1.1 전문](SmartStudio/ThirdPartyNotices/NanumGothic-OFL.txt)에서 확인할 수 있습니다. Unreal Engine은 Epic Games의 제품입니다.
