# 스마트 콘텐츠 제작실

김인권 지음 · 아이스큐브랩 발행 《게임엔진을 활용한 스마트 콘텐츠 제작 및 프로젝트 가이드》의 실습 자료입니다. **책 18쪽에서 시작하면 [SmartStudio 실행본](https://github.com/ingunbi/smart-content-studio/releases/download/v1.2.0/SmartStudio-Windows-x64.zip) 하나만** 받으세요. 새 폴더에 압축을 모두 풀고 `Windows/SmartStudio.exe`를 여세요.

| 원하는 실습 | 어디서 시작할까요? |
| --- | --- |
| 책의 선택지와 위젯을 그대로 따라가기 | **SmartStudio**에서 물길 기록관을 엽니다. 빈 프로젝트부터 만든 위젯은 [WidgetLab](WidgetLab/)에서 쪽수별로 비교합니다. |
| 완성된 작품 직접 움직이기 | 아래 [LiveStudio](LiveStudio/README.md)에서 로봇을 몰거나 전시장에 들어가 12초 상영을 만듭니다. |
| 여섯 게임의 규칙 바꾸기 | **[여울 아케이드 11 심화 제작 가이드](docs/arcade11/README.md)**에서 게임을 고릅니다. [편집용 ZIP](https://github.com/ingunbi/smart-content-studio/releases/download/v1.2.0/YeoulArcade11-UE5.9.zip)에는 규칙을 바꿀 수 있는 게임과 블루프린트만으로 만든 연습 예제가 함께 있습니다. |

## 여울 아케이드 11 · 선택 실습

책 64·106·152·177·213·239쪽에서 이어집니다. [Windows 체험판](https://github.com/ingunbi/smart-content-studio/releases/download/v1.2.0/YeoulArcade11-Windows.zip)에서는 여섯 게임을 플레이할 수 있습니다. 게임 규칙을 바꾸려면 **편집용 ZIP**의 `LiveStudio/LiveStudio.uproject`를 엽니다. 기존 LiveStudio와 이름이 같으므로 별도 폴더에 압축을 푸세요.

[01 인양 범위](docs/arcade11/01.md) · [02 로봇 돌진](docs/arcade11/02.md) · [03 여우 촬영](docs/arcade11/03.md) · [04 거울 연결](docs/arcade11/04.md) · [05 주문 보너스](docs/arcade11/05.md) · [06 둑과 물길](docs/arcade11/06.md)

[![여섯 게임의 블루프린트 입력 위치](docs/arcade11/images/board.png)](docs/arcade11/README.md)

## LiveStudio · 책 속 작품을 직접 움직여 보기

[![여섯 작품의 첫 화면](LiveStudio/Examples/Live0.png)](LiveStudio/README.md)

첫 화면에서 작품을 클릭하거나 숫자를 누르세요. **H**는 목록으로, **R**은 처음으로 돌아갑니다. [작품별 첫 성공과 재도전, 블루프린트 실험 순서](LiveStudio/README.md)

| 키와 쪽수 | 실습 화면 | 먼저 해 볼 일 |
| --- | --- | --- |
| 1 · 64쪽 | [물길 기록관](LiveStudio/Examples/Live1.png) | 인화를 두 원에 각각 옮겨 놓고 O로 증언을 읽습니다. |
| 2 · 106쪽 | [운반 로봇 정비소](LiveStudio/Examples/Live2.png) | W로 서측을 지정하고 A와 D로 빈 차를 왕복시킨 뒤 F로 싣습니다. |
| 3 · 152쪽 | [야간 개관 연출실](LiveStudio/Examples/Live3.png) | WASD로 걷고 F로 구도를 저장한 뒤 Space로 상영합니다. |
| 4 · 177쪽 | [빛 혼합 공방](LiveStudio/Examples/Live4.png) | A로 보관하고 푸른빛을 끌어 B로 바뀐 색을 비교합니다. |
| 5 · 213쪽 | [이동 전시 배차실](LiveStudio/Examples/Live5.png) | 지도에 D → P → S를 그린 뒤 Space로 차를 보냅니다. |
| 6 · 239쪽 | [빗물 정원 설계대](LiveStudio/Examples/Live6.png) | 끌어서 심거나 지운 뒤 Space로 비를 내립니다. |

**본문의 번호와 선택지를 그대로 따라갈 때**는 아래 SmartStudio를 엽니다. **물길 기록관 → 의뢰서 읽기 → 두 지점 보기 → 지도 펼치기** 순서로 첫 지도를 찾습니다. 두 실행본은 각각 다른 폴더에 풉니다.

## 필요한 파일 하나부터 받기

[수정 실습 자료 v1.2.0](https://github.com/ingunbi/smart-content-studio/releases/tag/v1.2.0) · [파일별 SHA-256](https://github.com/ingunbi/smart-content-studio/releases/download/v1.2.0/SHA256SUMS.txt) · [이전 자료 보관함](https://github.com/ingunbi/smart-content-studio/releases/tag/v1.1.0)

| 원하는 작업 | 내려받을 ZIP | 압축을 푼 뒤 열 파일 |
| --- | --- | --- |
| 여섯 작품 직접 조작하기 | [LiveStudio Windows 실행본](https://github.com/ingunbi/smart-content-studio/releases/download/v1.2.0/LiveStudio-Windows-x64.zip) | `Windows/LiveStudio.exe` |
| 조작형 게임의 블루프린트와 C++ 편집 | [LiveStudio UE 5.9 소스](https://github.com/ingunbi/smart-content-studio/releases/download/v1.2.0/LiveStudio-UE5.9-Source.zip) | [빌드 방법](LiveStudio/README.md) · `LiveStudio/LiveStudio.uproject` |
| 본문 선택지 따라가기 | [Windows x64 실행본](https://github.com/ingunbi/smart-content-studio/releases/download/v1.2.0/SmartStudio-Windows-x64.zip) | `Windows/SmartStudio.exe` |
| UE 5.9에서 여섯 작품 고치기 | [SmartStudio 5.9 제작 프로젝트](https://github.com/ingunbi/smart-content-studio/releases/download/v1.2.0/SmartStudio-UE5.9-Source.zip) | `SmartStudio/SmartStudio.uproject` · 바로 Play |
| 첫 버튼·세 행·지도·로봇·빛·배차 실습 | [WidgetLab 5.9 쪽별 프로젝트](https://github.com/ingunbi/smart-content-studio/releases/download/v1.2.0/WidgetLab-UE5.9.zip) | `WidgetLab`에서 쪽수에 맞는 폴더를 고른 뒤 `BookLab.uproject` 열기 |
| 여울 아케이드 11 플레이 | [여섯 게임 Windows 실행본](https://github.com/ingunbi/smart-content-studio/releases/download/v1.2.0/YeoulArcade11-Windows.zip) | `Windows/LiveStudio.exe` |
| 여울 아케이드 11 규칙 바꾸기 | [UE 5.9 편집용 ZIP](https://github.com/ingunbi/smart-content-studio/releases/download/v1.2.0/YeoulArcade11-UE5.9.zip) | `LiveStudio/LiveStudio.uproject` 또는 `PracticeLab/PracticeLab.uproject` |

각 ZIP을 **서로 다른 폴더**에 풀고 실습할 폴더를 한 벌 더 복사하세요. 이 저장소의 프로젝트는 모두 **Unreal Engine 5.9**용입니다. `Source code`에는 Windows 실행본이 없습니다.

**이어서 실습할 때** · 71쪽에서 만든 장면이나 110~111쪽의 작업표를 남기려면 같은 작업 사본을 계속 쓰세요. 새 ZIP에는 직접 추가한 장면이 없습니다. 112쪽에서 검사 수치가 다르면 어떤 실습을 마쳤는지부터 확인하세요.

**이전 자료가 있다면** · 작업하던 폴더는 그대로 두고 새 ZIP은 별도 폴더에 풉니다. 새 Windows 실행본과 제작 프로젝트의 첫 그림에서 UE 5.9를 확인하세요. 위젯 실습은 새 P086과 P175를 사용하세요. 본편에서 이미 전표나 일감을 추가했다면 작업 사본에 새 `SmartStudio/Tools/CheckExhibits.py`를 복사해 검사할 수 있습니다.

## 위젯과 배차 실습

[쪽별 안내와 문제 해결](WidgetLab/README.md) · [핀 연결과 설정 확대 그림](WidgetLab/Figures)

- **19~21쪽** · 처음부터 만들 때는 빈 프로젝트 `BookLab`을 만듭니다. 첫 버튼을 비교하려면 [P021](WidgetLab/P021)에서 `BookLab.uproject`를 열고 **Play → 판독 시작**을 누르세요. 왼쪽 위에 ‘버튼 연결 성공’이 뜹니다.
- **22~23쪽** · `SmartStudio/SmartStudio.uproject`로 바꿔 물길 기록관을 엽니다. 맵 이름은 두 프로젝트 모두 `L_Studio`입니다. 창 제목으로 구별하세요.
- **24쪽** · 직접 만든 `BookLab` 또는 `P021` 사본에서 이어 갑니다. [P024](WidgetLab/P024)는 완성본입니다. **판독 시작**을 세 번 누르면 봉투 앞면 → 봉투 뒷면 → 표찰 초안 → 봉투 앞면 순서로 돌아옵니다. 25쪽에서는 다시 `SmartStudio`를 엽니다.
- **44~45쪽** · `P024`를 복사해 지도를 넣습니다. [P045](WidgetLab/P045)는 제목만 바뀌는 중간본입니다. 45쪽 뒤의 확대와 46쪽은 **SmartStudio**로 옮겨 실습합니다.
- **47쪽** · 앞에서 저장한 BookLab 또는 `P045` 사본으로 돌아갑니다. [P047](WidgetLab/P047)의 **지도 바꾸기**를 두 번 눌러 원도 → 사본 → 원도로 돌아오는지 비교하세요. [실제 핀 연결과 오류별 화면](WidgetLab/README.md#지도-바꾸기)
- **84쪽** · SmartStudio의 작품 목록에서 **2 → 1 → 1 → 1 → 1**을 누르면 ‘작업표의 빈칸’이 열립니다. ‘동측 E 지정’을 거절한 뒤 ‘꼬리표 다시 읽기 → 서측 W 지정’으로 기록하면 첫 버튼이 ‘빈 차 출발’로 바뀝니다.
- **85~86쪽** · [직접 만든 로봇 위젯](WidgetLab/P086)에서 **동측 E → 작업표 다시 열기 → 서측 W → 작업표 다시 열기**를 눌러 보세요. 두 번 모두 선택지가 돌아옵니다. [계층과 포커스, 실제 그래프와 실행 화면](WidgetLab/README.md#로봇-목적지-선택)
- **175쪽** · [P175](WidgetLab/P175)에서 빛을 비교합니다. 위젯의 클래스 디폴트에서 포커스 가능 여부를 켜세요.
- **224~225쪽** · 완성 예제 `P225`에서는 그대로 Play를 누릅니다. `P175`를 이어 쓴다면 새 빈 레벨 `L_Dispatch`에서만 **World Settings → GameMode Override → GameModeBase**로 바꾸고 저장합니다. 지도와 숫자가 겹치지 않는지 봅니다. 화면 왼쪽 위의 숫자를 놓치면 Output Log에서 `39 42 0 0 8`을 찾으세요. [레벨 블루프린트에서 다섯 핀 연결 보기](WidgetLab/Figures/EvaluateStop.png)
- 에디터 없이 핀을 확인하려면 `WidgetLab/Figures`에서 PNG를 열어 확대하세요.

## 작품별 자료

| 작품 | 수행하는 일 | 원본 자료와 예제 코드 |
| --- | --- | --- |
| 물길 기록관 | 지도·인화·구술을 비교해 근거가 남는 전시 표찰을 씁니다. | [기록관](SmartStudio/Works/archive) |
| 운반 로봇 정비소 | 두 작업표의 고장 원인을 찾아 로봇으로 시료를 인계합니다. | [정비소](SmartStudio/Works/robot) |
| 야간 개관 연출실 | 컷 순서·조명·자막 시점을 골라 열두 초 상영과 큐시트를 만듭니다. | [연출실](SmartStudio/Works/show) |
| 빛 혼합 공방 | 두 광원의 세기·위치와 글씨색을 바꾸어 포스터를 교정합니다. | [빛 혼합](SmartStudio/Works/light) |
| 이동 전시 배차실 | 적재와 방문 순서를 바꿔 관람 인원과 복귀 시각을 비교합니다. | [배차실](SmartStudio/Works/dispatch) |
| 빗물 정원 설계대 | 포장·정원·강우를 정하고 유출량, 비용과 남는 면적을 비교합니다. | [정원](SmartStudio/Works/garden) |

## SmartStudio에서 본문 선택지 따라가기

Windows x64 실행본의 압축을 모두 푼 뒤 `Windows/SmartStudio.exe`를 엽니다. 첫 화면의 1~3번에서 기본 작품을, 4번 **응용 제작실**에서 나머지 작품을 고릅니다. 마우스 또는 숫자 1~4로 선택하고 H로 작품 목록에 돌아옵니다. 결과물을 남기려면 작품을 떠나기 전에 화면을 캡처하세요.

실행할 때 Visual C++ 런타임이 필요하다는 안내가 뜨면 [Microsoft 공식 다운로드 안내](https://learn.microsoft.com/ko-kr/cpp/windows/latest-supported-vc-redist?view=msvc-170)에서 최신 지원 버전의 **X64** 패키지를 설치한 후 다시 실행합니다. Windows ZIP에는 설치 파일이 없습니다.

## SmartStudio 제작 프로젝트 열기

1. UE 5.9에서 작업 사본의 `SmartStudio.uproject`를 엽니다. **Content → Studio → L_Studio → Play**에서 여섯 작품의 목록이 보이면 준비가 끝났습니다.
2. 처음 열 때는 가져오기 과정을 건너뜁니다. [Works](SmartStudio/Works)의 `project.py`나 그림·음원을 **바꾼 뒤**에는 3~4번을 차례로 실행하세요. 3번은 오류를 찾는 검사이고 4번이 에디터에 반영하는 단계입니다.
3. 일반 터미널에서 `SmartStudio.uproject`가 있는 폴더로 이동해 `python Tools/CheckExhibits.py`를 실행합니다. 기본 결과는 422개 장면, 23개 경로, 273회 전환입니다. 검사기는 물길 기록관의 원도 → 사본 → 원도와 인화 앞면 → 뒷면의 1번 목적지도 대조합니다. BookLab의 지도는 별도로 두 번 눌러 확인하세요. 오류가 있으면 수정한 줄을 먼저 확인하세요.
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
| 44~47, 51 | BookLab의 `P045`에서는 제목만, `P047`에서는 제목과 그림이 함께 바뀝니다. SmartStudio에서 1번을 추적할 때는 `Select1`에 중단점을 둡니다. |
| 52~56 | 사진이나 구술 교정지에서는 1번으로 돌아갑니다. 이미 문답이나 인화 뒷면을 열었다면 **2번 비교 → 3번 채택**을 누르세요. 지도 사본에서는 **원도 다시 보기 → 다른 서랍 → P-07 사진**을 누릅니다. |
| 58, 69~70 | `check_route.py`는 `Works/archive`에 저장하고 그 폴더의 Windows 터미널에서 실행합니다. 기본 전표 그림을 쓰면 `make_assets.py`를 건너뜁니다. 실행하면 직접 고친 그림까지 다시 그립니다. |
| 71~73 | 전표를 추가하면 426개 장면입니다. 4번이 `ledger_fix`로 잘못 이어지면 검사가 멈춥니다. `ledger`로 고친 뒤 가져오고 **새 기증품 L-04**에서 2 → 1, 1 → 1을 차례로 확인합니다. 게시 화면에서 2번으로 돌아왔다면 4 → 1 → 1로 다시 게시한 뒤 3번 **작품 목록**을 누릅니다. 목적지는 `@home`입니다. |
| 78, 103~104 | 청색 시료 17에서 H를 눌러 목록으로 나간 뒤 **운반 로봇 정비소 → 황색 시료 24 → 작업표 검사 → 복귀표 덮어쓰기 → 전방 입력 읽기**를 누릅니다. 타이머는 빈 차가 M에 왔을 때 수동 도착 직후 H로 나가서 1.8초 뒤에도 목록이 남는지 확인합니다. |
| 85~86, 97~101 | 목적지 위젯을 직접 만들 때는 `P047`을 복사하세요. `P086`에는 이미 위젯이 있습니다. 24번 접수 뒤 1번으로 17번을 열고 두 검사를 마칩니다. E에서 먼저 **17번 시료 적재**를 눌러야 서측으로 운반할 수 있습니다. |
| 97, 110~113 | M에서 **도착 장면 보기**를 누르거나 1.8초 기다립니다. 31번을 추가할 때 입구 본문도 아래처럼 바꿉니다. 다시 가져와 31번에서 1번과 2 → 1이 모두 `c_check`에 닿는지 확인합니다. |
| 119~120, 140~141 | 재상영은 첫 컷부터 12초입니다. 늦춤판은 컷마다 첫 1.25초 동안 자막이 없습니다. 편집대와 상영이 끝난 검토 화면에서 각각 4번을 눌러 Next4를 비교합니다. |
| 120~127 | **선택 유지**를 누른 뒤 편집대에서 4번을 눌러 상영합니다. 검토 화면에서 2번으로 돌아오면 이전 조건이 남습니다. 123쪽은 **컷 순서 → 문턱부터**, **조명 → 작품 강조**, **자막 시점 → 1.25초 뒤**로 맞추세요. 124쪽은 자막을 **소리와 함께**로 되돌립니다. |
| 130, 145 | 자막 시점은 큐시트에 표시됩니다. 글자와 바닥선은 [자막이 있는 부조](SmartStudio/Works/show/assets/frame_relief_a_cap.png)를 열어 보세요. |
| 129, 149 | `Works/show`에서 `python sample.py`로 밝기를 비교합니다. `python make_ticket.py`는 `assets/ticket_click.wav`를 씁니다. 원음이 필요하면 사본에 보관하세요. |
| 150~151 | 도판 세 장과 효과음을 준비하고 150쪽 코드는 한 번만 붙입니다. 입구의 3번으로 시사합니다. **다시 시사**로 빈 관람권이 뜨는지, **시사 취소**로 입구가 열리는지 봅니다. 검인 컷은 147쪽 표에 직접 시간을 기록하고 277쪽대로 다시 가져옵니다. |
| 165, 182, 185 | `Works/light`에서 `python encode_channel.py`, `python points.py`, `python crop.py`를 각각 실행합니다. 뒤의 두 파일에는 Pillow가 필요합니다. 세 번째 명령은 같은 폴더에 `night-entry-111-navy.png`를 저장합니다. |
| 170, 175 | `Works/light`에서 `python light_field.py`를 실행하면 중앙색은 `(201, 178, 203)`입니다. `python check_mix.py`로 두 색을 비교합니다. `sample.py`와 `light_field.py`는 먼저 `python -m pip install Pillow`를 실행하세요. |
| 175~181 | [표시 함수와 두 버튼의 연결](WidgetLab/README.md#두-빛을-바꾸는-위젯)을 확인하세요. 179쪽 야간 안내판 게시 후에는 **3번 새 작업 → 혼합 시작**으로 000에서 다시 시작합니다. |
| 188~193 | 빛 세기나 잉크를 바꿀 때마다 `Works/light`에서 `python make_assets.py`로 다시 그립니다. 세기가 0.35와 0.70이면 111 중앙색은 (185, 164, 188)입니다. 잉크만 복원해도 이 값은 그대로입니다. |
| 205, 208~211 | `Works/dispatch/project.py`의 VENUES에서 P 이름을 ‘판화관’으로 바꾸고 같은 폴더에서 `python art.py`를 실행합니다. 검사하고 가져와 **차량·도로 자료**의 안내와 도로도를 대조합니다. 서가 도착 후 1번을 세 번 더 누르면 최종 운행표입니다. 다음 실습 전 이름을 ‘인쇄소’로 복원하고 다시 그려 가져옵니다. |
| 214~217 | 최종 운행표에서 **3번 배차실 처음 → 1번 배차표 작성**으로 돌아옵니다. 인쇄소부터 출발하는 조건에서 서가 설치만 4분으로 바꾸면 16명, 복귀 시각은 10:38입니다. ‘같은 배차 다시 편집’은 방문 순서도 유지합니다. |
| 228~229 | 228쪽 코드를 추가한 뒤 `HANDOFF_DUE`를 86으로 바꿔 10시 26분 정시 반납을 시험합니다. 90으로 복원하고 다시 가져옵니다. 서가 설치 3분에서 인쇄소부터 가면 7분 지연, 광장부터 가면 4분 여유입니다. |
| 230~233 | 기본값을 검사한 뒤 230쪽의 `for`부터 마지막 두 `assert`까지 지웁니다. 228쪽 반납 코드는 남깁니다. 광장 인수 시각을 26분에서 27분으로 바꿨다면 `Works/dispatch`에서 `python art.py`를 실행하세요. 광장 우선 기본 운행의 복귀 시각은 10시 27분입니다. |
| 241~244, 259 | 한 칸은 1 m²입니다. 침투 한도 90 L는 투수 포장 전체에 적용되는 5분당 상한입니다. 편집 중에는 비교용 그림을 보여 줍니다. 실제 조합은 설계 평면에서 보세요. 앞집중 비를 다시 내리려면 결과표에서 **1번 두 비 비교 → 2번 앞집중 비 재생**을 누르세요. |
| 264~267, 271 | 기본값에서 **투수 포장 → 중앙 정원 → 앞집중 비**를 고르면 끝 저장량은 290 L입니다. 4번 ‘잔류수 실험’은 `Works/garden`에서 `python after_rain_lab.py`를 실행하고 266쪽 코드를 추가해 가져온 `hand_pcf`에만 나타납니다. 비를 바꿀 때는 5분씩 네 칸을 0 이상의 정수로 입력하고 합계 12 mm를 지키세요. `(6, 4, 2, 0)`으로 바꾸면 끝 저장량은 340 L입니다. |
| 274~275 | 시험으로 `BP_StudioController`의 Held1 기본값을 켰다면 끄고 Compile → Save를 누릅니다. 첫 입력으로 작품이 열려야 합니다. |
| 285~286 | 지도와 인화의 보류 표찰을 게시한 뒤 **다른 조합으로 → 사진부터 → 구술을 곁들임 → 큰물 때 돌턱 승선 → 이 문장 제출** 순으로 진행합니다. |
| 288~289 | 기본 상영 후 **2번 다시 편집**으로 돌아가 **창부터 · 주변광 유지 · 소리와 함께**로 맞춥니다. 4번으로 상영한 뒤 1번을 누르면 큐시트가 열립니다. |

### 검사에서 멈췄을 때

로봇 실습은 `Works/robot/project.py`의 작업표, 거절, 기록, 적재 화면을 검사합니다. 버튼 글자와 목적지 키를 한 쌍으로 확인하세요. 버튼 수나 순서가 다르면 84~87쪽의 [실습 안내](WidgetLab/README.md#로봇-목적지-선택)에 있는 표와 대조합니다. 이 검사는 본편의 원자료를 확인합니다. 별도 위젯은 P086에서 직접 눌러 확인하세요.

`SmartStudio` 폴더에서 `python Tools/CheckExhibits.py`를 실행합니다. 오류가 나면 마지막 줄의 장면 이름과 버튼 번호를 찾으세요.

- **113쪽**　31번 작업의 중복 서명 화면에서 1번 ‘접수 결과 보기’는 `c_signed`로 돌아갑니다.
- **151쪽**　검인 컷 세 구간은 합계 5초입니다. 첫 구간을 1.5초로 늘렸다면 마지막 구간을 1초로 줄입니다. 가운데는 2.5초입니다.
- **160~193쪽**　공방은 다른 장면으로 잘못 이어져도 오류가 납니다. 예를 들어 000의 1번은 호박빛만 바뀐 100으로 갑니다. 193쪽 `check_light.py`만으로는 버튼마다 올바른 조합을 골랐는지 확인할 수 없습니다.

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
