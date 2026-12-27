# 위젯 실습 | Unreal Engine 5.9 · v1.2.2

《게임엔진을 활용한 스마트 콘텐츠 제작 및 프로젝트 가이드》의 UE 5.9 실습 프로젝트 일곱 개입니다. 처음에는 P021에서 버튼을 눌러 보세요. 지도 실습은 24쪽에서 만든 프로젝트를 복사해 시작합니다.

## 쪽수에 맞는 프로젝트 열기

1. [WidgetLab-UE5.9.zip](https://github.com/ingunbi/smart-content-studio/releases/download/v1.2.2/WidgetLab-UE5.9.zip)의 압축을 모두 풉니다.
2. `WidgetLab` 안에서 아래 표의 폴더를 골라 `BookLab.uproject`를 Unreal Engine 5.9로 엽니다. 예를 들어 47쪽은 `WidgetLab/P047/BookLab.uproject`입니다.
3. 열린 맵 이름을 확인하고 **Play**를 누릅니다. 다른 맵이 열렸다면 콘텐츠 브라우저의 **Content → Studio**에서 표에 적힌 맵을 더블클릭하세요.

| 책에서 따라 할 부분 | 폴더 | 기본 맵 | 눌러 볼 버튼과 결과 |
| --- | --- | --- | --- |
| 19~21쪽 · 첫 클릭 | `P021` | `L_Studio` | **판독 시작**을 누르면 왼쪽 위에 ‘버튼 연결 성공’이 잠깐 뜹니다. |
| 24쪽 · 제목 바꾸기 | `P024` | `L_Studio` | **판독 시작**을 세 번 누릅니다. 봉투 앞면 → 봉투 뒷면 → 표찰 초안 → 봉투 앞면 순으로 바뀝니다. |
| 44~45쪽 · 지도 배치 | `P045` | `L_Studio` | **지도 바꾸기**를 한 번 누르면 ‘봉투 앞면’이 ‘봉투 뒷면’으로 바뀝니다. 지도는 원도입니다. |
| 47~48쪽 · 지도 전환 | `P047` | `L_Studio` | 지도를 클릭해 창에 초점을 두고 키보드 윗줄의 **1**을 누릅니다. 사본이 뜨면 **지도 바꾸기**를 클릭합니다. 제목과 그림이 함께 원도로 돌아옵니다. |
| 85~86쪽 · 목적지 선택 | `P086` | `L_Exercise` | **동측 E**를 누르면 ‘현재 E 지정 거절’이 뜹니다. **작업표 다시 열기 → 서측 W**를 누르면 ‘W 기록 완료’가 뜹니다. |
| 175쪽 · 두 빛 비교 | `P175` | `L_Exercise` | **B 보기 → A 보기**를 누릅니다. 중앙색이 A `#C7734B` → B `#C9B2CB` → A `#C7734B`로 바뀝니다. |
| 224~225쪽 · 배차 시간 | `P225` | `L_Exercise` | **Play**를 누르면 `39 42 0 0 8`이 뜹니다. 아래의 다섯 핀 그림과 비교하세요. |

19~21쪽과 24쪽의 두 프로젝트는 UE 5.9의 빈 블루프린트 프로젝트에서 차례로 만들어 저장했습니다. **각 사본을 열 때는 폴더 이름을 확인하세요.** 파일 이름은 모두 `BookLab.uproject`입니다.

| 지금 하고 싶은 일 | 열 프로젝트 |
| --- | --- |
| 21쪽의 첫 클릭 확인 | `WidgetLab/P021/BookLab.uproject` |
| 22~23쪽 인화 뒤집기와 제목 수정 | 별도 제작 파일의 `SmartStudio/SmartStudio.uproject` |
| 24쪽을 직접 만들기 | 21쪽에 만든 프로젝트 또는 `P021`을 복사한 작업 폴더 |
| 24쪽의 완성 결과 비교 | `WidgetLab/P024/BookLab.uproject` |
| 25쪽의 Media와 배열 확인 | BookLab을 저장하고 닫은 뒤 `SmartStudio/SmartStudio.uproject`를 엽니다. **Content → Studio → Media**와 **WBP_Studio → Class Defaults → Plates·Cues·Keys**를 확인합니다. `P024`에는 Media와 Plates·Cues가 없습니다. |
| 44쪽부터 지도 넣기 | 24쪽을 끝낸 프로젝트 또는 `P024` 사본 |
| 45쪽 배치 결과 확인 | `WidgetLab/P045/BookLab.uproject` |
| 45쪽 확대 시험과 46쪽 배열 | `SmartStudio/SmartStudio.uproject` |
| 47쪽 직접 연결하기 | 45쪽에서 저장한 사본 또는 `P045`를 복사한 작업 폴더 |
| 47~48쪽 마우스와 숫자 1의 전환 결과 비교 | `WidgetLab/P047/BookLab.uproject` |

48쪽의 숫자 1 연결까지 확인하려면 v1.2.2의 **P047**을 엽니다. 85쪽은 이 프로젝트의 사본에서 시작합니다. `P086`은 별도 완성 예제로 `L_Exercise`와 `WBP_RobotLab`이 이미 들어 있습니다.

**224쪽에서 P175를 이어 쓸 때**는 빈 레벨을 만들고 `L_Dispatch`로 저장합니다. 이 레벨에서 **Window → World Settings → GameMode Override**를 `GameModeBase`로 지정하고 저장하세요. Play에서 지도와 숫자가 겹치면 지금 열린 레벨과 이 설정을 확인합니다. 기존 `L_Exercise`의 빛 위젯은 그대로 둡니다. 완성 예제 `P225`는 위 표대로 바로 실행하세요.

## 직접 만든 위젯과 비교하기

**Play를 멈춘 뒤** 예제의 설정을 확인하세요. `P021`·`P024`·`P045`·`P047`의 위젯은 **Content → Studio → WBP_Studio**에 있습니다.

- **19쪽** · [맵과 모드 설정](Figures/MapsModes.png)에서 기본 게임 모드는 `BP_StudioMode`, 에디터 시작 맵과 게임 기본 맵은 모두 `L_Studio`입니다. 위젯을 만들기 전에는 검은 화면이 정상입니다.
- **20쪽** · [디자이너 계층](Figures/WidgetTree.png)에서 Canvas Panel 안에 Vertical Box를 놓습니다. 앵커를 가운데에 두고 Alignment는 `(0.5, 0.5)`, Position은 `(0, 0)`으로 맞춥니다. Size To Content를 켜고 `TitleText`와 `StartButton`의 **변수 여부**를 켭니다. `StartLabel`은 버튼 안에 둡니다. 회색 버튼 위에서 글자가 잘 보이도록 **Color and Opacity**에서 짙은 글자색을 고르세요.
- **21쪽** · [BP_StudioController 전체 연결](Figures/ControllerPins.png)에서 **Set Studio의 파란 출력 → Add to Viewport의 Target**을 확인하세요. Create Widget의 Owning Player와 Set Input Mode Game and UI의 Player Controller에는 각각 Self를 잇습니다. WBP_Studio의 디자이너에서 `StartButton`을 고르고 **클릭 시** 옆 +를 누릅니다. [On Clicked → Print String 설정](Figures/StartClick.png)을 따라 연결하고 컴파일한 뒤 저장하세요. [버튼 연결 성공 화면](Figures/ButtonSuccess.png)을 놓쳤다면 Output Log에서 같은 문구를 찾습니다.
- **24쪽** · Graph의 My Blueprint → Variables 옆 +로 `CurrentRow`(Integer, 기본 0), `Titles`(Text), `Next1`(Integer)을 만듭니다. 뒤의 두 변수만 Array로 바꾸고 Compile을 누른 뒤 기본값에 세 칸씩 추가합니다. 아래에서 각 행의 제목과 다음 행 번호를 확인하세요.
- **44~48쪽** · [지도 바꾸기](#지도-바꾸기)에서 설정과 실행 화면을 비교하세요.
- **85~86쪽** · [로봇 목적지 선택](#로봇-목적지-선택)에서 세 행과 두 번의 복귀를 확인하세요.

### 로봇 목적지 선택

**직접 만들 때**는 P047 사본을 열고 새 빈 레벨을 `Content/Studio/L_Exercise`로 저장합니다. 로봇 위젯 **완성본**은 [P086](P086)입니다. 지도에서 숫자 1을 누르는 실습은 P047에서 확인하세요. P086을 열면 바로 L_Exercise로 시작합니다. 사본이 L_Studio로 열리면 L_Exercise를 더블클릭하세요. 지도까지 겹쳐 보이면 이 레벨의 **World Settings → GameMode Override**만 **GameModeBase**로 바꿉니다.

디자이너의 계층은 다음과 같습니다. 처음에는 제목과 버튼 자리에 ‘텍스트 블록’이 보여도 됩니다. 실행할 때 ShowTestRow가 내용을 채웁니다.

```text
Vertical Box
├─ Title
├─ Body
├─ Choice1
│  └─ Label1
└─ Choice2
   └─ Label2
```

1. **User Widget**을 부모로 `WBP_RobotLab`을 만듭니다. Vertical Box의 바로 아래에 Title과 Body(Text Block), Choice1과 Choice2(Button)를 넣습니다. Label1과 Label2(Text Block)는 각 버튼 안에 하나씩 둡니다. 여섯 요소는 Is Variable을 켜고 슬롯 패딩을 12로 맞춥니다. 글자 크기는 네 곳 모두 36으로 맞추고 버튼 글자는 짙게 합니다. Body에는 ‘17번 꼬리표의 목적지는 서측 W다’를 입력합니다.
2. **ShowTestRow**의 정수 입력 Row에서 두 선을 끌어 정수 변수 ‘현재행’과 Switch on Int의 Selection에 잇습니다. ‘핀 추가’로 0, 1, 2를 만듭니다. 각 실행선의 Set Text에서 Title과 Label1을 바꿉니다. 0번만 Label2에 ‘동측 E’도 씁니다. 세 줄 끝에 Set Visibility를 하나씩 두고 Target은 모두 Choice2로 지정합니다. [함수 연결 전체](Figures/RobotSwitch.png)
3. 이벤트 그래프의 Event Construct에서 ShowTestRow(0)을 부릅니다. 각 버튼의 **OnClicked → Branch**에서 Get 현재행의 정수 핀을 끌어 `==`를 찾고 다른 입력은 0으로 둡니다. 비교 결과를 Condition에 잇습니다. Choice1이 참이면 1, 거짓이면 0을 넣어 함수를 호출합니다. Choice2는 참일 때만 2를 넣어 호출합니다. [두 버튼과 비교 노드](Figures/RobotClick.png)
4. **그래프 → 클래스 디폴트 → 상호작용 → 포커스 가능 여부**를 켜고 컴파일한 뒤 저장합니다. 'Non-Focusable widget'이 보이면 WBP_RobotLab 자체의 설정인지 확인하세요.
5. L_Exercise의 **블루프린트 → 레벨 블루프린트 열기**에서 BeginPlay → Create Widget → Add to Viewport → Set Show Mouse Cursor(켜기) → Set Input Mode UI Only 순으로 잇습니다. Class는 WBP_RobotLab입니다. [레벨 배선 전체](Figures/RobotLevel.png)

| 출발 핀 | 연결할 핀 |
| --- | --- |
| Create Widget의 Return Value | Add to Viewport의 Target, UI Only의 In Widget to Focus |
| Get Player Controller(0)의 Return Value | Owning Player, 커서 표시의 Target, UI Only의 Player Controller |

컴파일하고 저장한 뒤 Play를 누릅니다. **동측 E → 작업표 다시 열기 → 서측 W → 작업표 다시 열기** 순서로 누르면 0 → 2 → 0 → 1 → 0입니다. 첫 버튼의 글자가 바뀔 뿐 새 버튼을 만들 필요는 없습니다. 돌아온 뒤 동측 E가 사라졌다면 0번 끝의 Visible을 확인하세요.

| 행 | 제목 | 첫 버튼 | Choice2 |
| --- | --- | --- | --- |
| [0](Figures/RobotSelect.png) | 목적지 선택 | 서측 W | Visible |
| [1](Figures/RobotWest.png) | W 기록 완료 | 작업표 다시 열기 | Collapsed |
| [2](Figures/RobotEast.png) | 현재 E 지정 거절 | 작업표 다시 열기 | Collapsed |

**본편으로 돌아가기** · SmartStudio의 L_Studio에서 작품 목록부터 **2 → 1 → 1 → 1 → 1**을 누르면 ‘작업표의 빈칸’입니다. 기본 자료의 장면 번호는 아래와 같습니다. 71쪽에서 기록관 전표를 추가했다면 번호가 네 칸씩 늘어나므로 키로 찾습니다.

| 행과 키 | 첫 버튼 → 목적지 | 둘째 버튼 → 목적지 |
| --- | --- | --- |
| 39 · a_manifest | 서측 W 지정 → 41 | 동측 E 지정 → 40 |
| 40 · a_wrong | 꼬리표 다시 읽기 → 39 | 없음 |
| 41 · a_fixed | 빈 차 출발 → 43 | 먼저 시료 적재 → 42 |
| 46 · a_loaded | 서측 접수대로 운반 → 47 | 없음 |

원자료는 `SmartStudio/Works/robot/project.py`에 있습니다. SmartStudio 폴더에서 `python Tools/CheckExhibits.py`를 실행하면 위 네 장면의 버튼 개수·순서·글자·도착 키를 검사합니다. 87쪽에서 시료를 적재한 직후에는 숫자 2·3·4를 눌러도 그대로이고 1을 눌러야 출발합니다.

### 두 빛을 바꾸는 위젯

175쪽을 직접 만들 때는 `P086`을 복사하세요. 완성본은 `P175`에서 확인합니다. 두 프로젝트를 동시에 열었다면 폴더 이름부터 확인하세요.

1. `Content/Studio`에 **User Widget**을 부모로 하는 `WBP_LightLab`을 만듭니다. Vertical Box에 Text Block 둘(`Letter`, `RGB`), Scale Box, 버튼 둘(`Choose1`, `Choose2`)을 넣습니다. 각 버튼 안의 Text Block에 **B 보기**, **A 보기**를 쓰고 글씨색을 짙게 지정합니다.
2. Scale Box는 **Fill 1**, **Scale To Fit**으로 두고 안에 Image(`LightDiagram`)를 넣습니다. 위쪽 글 두 개와 Image의 **Is Variable**을 켭니다. [P175/SourceArt](P175/SourceArt)의 **light-edit-110.png**와 **light-edit-111.png** 두 장을 콘텐츠 브라우저로 가져옵니다.
3. **Graph → 내 블루프린트 → 변수 +**에서 Boolean `bShowB`를 만들고 Compile을 누릅니다. 기본값은 꺼 둡니다. **함수 +**로 입력 없는 `DisplayBoard`를 만듭니다. 함수의 흰 실행 핀을 Branch로, `bShowB`의 Get을 Condition으로 잇습니다. 그래프에는 **Show B**로 보일 수 있습니다.
4. 두 갈래 모두 **Set Text → Set Text → Set Brush from Texture** 순서입니다. Target은 각각 `Letter`, `RGB`, `LightDiagram`입니다. 마지막 노드의 **Match Size**를 켭니다.

| Branch | 첫 글 | 둘째 글 | Texture |
| --- | --- | --- | --- |
| False | A | #C7734B | light-edit-110 |
| True | B | #C9B2CB | light-edit-111 |

[실제 DisplayBoard 함수 확대](Figures/DisplayBoard.png)

5. EventGraph에서 **Event Construct → Display Board**를 잇습니다. **B 보기**의 OnClicked에서 `bShowB`를 참으로, **A 보기**에서는 거짓으로 설정합니다. 두 실행선은 각각 Display Board 호출로 끝납니다. [버튼과 함수 연결 확대](Figures/LightButtons.png)
6. WBP_LightLab의 **클래스 디폴트 → 포커스 가능 여부**를 켜고 Compile과 Save를 누릅니다.
7. 작업 중인 **P086 사본**의 `Content/Studio/L_Exercise`를 엽니다. **블루프린트 → 레벨 블루프린트 열기**에서 [86쪽에 연결한 Create Widget](Figures/RobotLevel.png)을 찾습니다. **Class를 WBP_RobotLab에서 WBP_LightLab으로 바꿉니다.** [175쪽 레벨 블루프린트에서 바꾼 Class와 핀 확인](Figures/LightLevel.png) 앞서 연결한 핀과 GameModeBase는 유지하고 레벨 블루프린트를 컴파일한 뒤 레벨을 저장합니다.
8. Play에서 **B 보기 → A 보기**를 누르면 A → B → A 순서로 글과 그림이 함께 바뀝니다. **로봇이 계속 보이면** Play를 멈추고 지금 연 사본의 `L_Exercise`에서 7번의 Class를 다시 확인하세요. [P175](P175)는 이 변경을 마친 비교용 프로젝트입니다.


## 여섯 작품을 열거나 원자료를 고칠 때

[SmartStudio-UE5.9-Source.zip](https://github.com/ingunbi/smart-content-studio/releases/download/v1.2.2/SmartStudio-UE5.9-Source.zip)을 별도 폴더에 풀고 `SmartStudio/SmartStudio.uproject`를 엽니다. **Content → Studio → L_Studio → Play**에서 작품 목록을 확인하세요. `BookLab`에도 같은 이름의 맵이 있습니다. 목록이 보이지 않으면 프로젝트 이름을 확인하세요. `Works`를 고친 뒤에만 281쪽 검사와 277쪽 가져오기를 차례로 실행합니다. 검사 명령은 일반 터미널에서, 277쪽의 `py` 명령은 Play를 마친 에디터의 **Output Log → Cmd**에서 실행합니다.

| 쪽 | SmartStudio에서 확인할 내용 |
| --- | --- |
| 22쪽 | **물길 기록관 → 자료 서랍 열기 → P-07 사진 → 인화 뒤집기 → 자료 크게 보기**를 고릅니다. 숫자 1을 눌러도 뒷면이 그대로입니다. **자료 닫기** 후 다시 1을 눌러 앞면으로 돌아옵니다. |
| 23쪽 | 앞면에서 4번 **P-07을 첫 근거로**를 누르면 1번이 ‘인화 뒤집기’에서 ‘지도를 곁들임’으로 바뀝니다. Play를 멈추고 `Works/archive/project.py`의 `desk`에서 제목에만 ‘(시험)’을 붙입니다. 277쪽대로 검사하고 가져온 뒤 제목과 1번의 목적지를 확인하세요. 표식을 지운 뒤에도 검사와 가져오기를 반복합니다. |
| 45~48쪽 | **물길 기록관 → 자료 서랍 열기 → M-12 지도**에서 **자료 크게 보기 → 자료 닫기**를 누릅니다. 1번은 원도에서 ‘1984년 덧표 비교’, 사본에서 ‘원도 다시 보기’입니다. |
| 51쪽 | `Works/archive/project.py`에서 원도 `map`의 4번 ‘M-12를 첫 근거로’만 `pick_p`로 바꾸고 검사합니다. 오류를 확인한 뒤 `pick_m`으로 돌립니다. 같은 이름의 사본 `map_sheet` 3번도 검사하므로 두 곳 모두 `pick_m`이어야 합니다. |
| 78쪽 | 작품 목록에서 **2 → 2 → 1 → 2**로 복귀표를 덮어쓴 뒤 **1 전방 입력 읽기**를 눌러 ON과 55 cm를 확인합니다. |
| 83쪽·87쪽 | **운반 로봇 정비소 → 청색 시료 17**을 엽니다. 88~92쪽 순서로 빈 차 시험을 마치고 **17번 시료 적재**를 누릅니다. ‘시료 17 · 차체에 고정’에서 키보드 윗줄의 2·3·4는 화면을 바꾸지 않고 1을 누르면 운반이 시작됩니다. |
| 88쪽 | 작품 목록에서 **2 → 1 → 3 → 1**로 구동 시험을 마칩니다. **1 감지구역 확인 → 1 작업표와 꼬리표 대조**를 눌러 작업표를 엽니다. |
| 175쪽 | 직접 고친 값을 계산할 때는 `SmartStudio/Works/light`에서 `python check_mix.py`를 실행합니다. 두 버튼으로 색을 비교할 때는 위 표의 `P175`를 엽니다. |
| 229쪽 | 205쪽에서 창고와 인쇄소 사이 이동 시간을 고쳤다면 12분으로 돌려놓고 `Works/dispatch`에서 `python art.py`를 실행합니다. 검사와 가져오기를 마친 뒤 **응용 제작실 → 이동 전시 배차실 → 배차표 작성**에서 서가 설치 시간을 기본 3분으로 둡니다. **출발 확정** 뒤 화면마다 1번을 한 번씩, 모두 다섯 번 누릅니다. 인쇄소부터 가면 두 단체 24명이 관람하고 차는 10시 37분에 복귀합니다. |
| 277쪽 | 원자료를 고친 뒤 Play를 멈춥니다. `SmartStudio.uproject`가 있는 폴더의 터미널에서 `python Tools/CheckExhibits.py`를 실행합니다. 통과하면 277쪽 순서로 에디터의 Output Log에서 `Tools/RebuildExhibits.py`를 실행하고 다시 Play를 누릅니다. |

## 핀과 버튼을 크게 보기

화면을 누르면 원본 크기로 볼 수 있습니다. 아래 그래프에서는 실행 순서를 잇는 흰 선과 값을 넘기는 선을 따로 확인하세요.

### 24쪽 · 화면에 제목 쓰기

| CurrentRow | Titles | Next1 |
| --- | --- | --- |
| 0 | [봉투 앞면](Figures/Row0.png) | 1 |
| 1 | [봉투 뒷면](Figures/Row1.png) | 2 |
| 2 | [표찰 초안](Figures/Row2.png) | 0 |

Functions 옆 +로 `ShowRow`를 만들고 정수 입력 `Row`를 추가합니다. In Range (Integer)는 0과 2를 모두 포함합니다. 흰 실행선은 **ShowRow → Branch**, 이어서 **True → Set CurrentRow → Set Text** 순입니다. 마지막 선이 빠지면 행 번호가 바뀌어도 제목은 ‘첫 판독’에 머뭅니다.

![ShowRow의 In Range와 Branch부터 Set Text까지](Figures/ShowRow.png)

`Select1`에서 `Next1`의 Get에 `CurrentRow`를 Index로 넣고 출력을 **Show Row → Row**에 잇습니다. EventGraph에서 **Event Construct → Show Row(0)**을 연결하세요. 21쪽의 Print String을 떼고 **On Clicked (StartButton) → Select1**을 잇습니다. 컴파일하고 저장한 뒤 Play에서 버튼을 세 번 누르세요. 세 번째에 ‘봉투 앞면’이 다시 뜹니다.

![Select1 시작과 Show Row를 잇는 흰 선, Next1과 CurrentRow를 받는 Get](Figures/Select1.png)

### 지도 바꾸기

**44쪽 · 세로 상자 배치**

`P024`를 복사합니다. WBP_Studio의 [계층](Figures/MapHierarchy.png)에서 VerticalBox를 고릅니다. [캔버스 패널 슬롯](Figures/MapAnchorValues.png)에서 콘텐츠 크기에 맞춤을 끄고 [앵커의 맨 아래 오른쪽](Figures/MapAnchors.png)을 선택합니다. 정렬은 X와 Y 모두 0, 네 방향 여백은 각각 32로 둡니다.

TitleText → BodyText → ScaleBox → StartButton 순으로 둡니다. [ScaleBox의 세로 상자 슬롯](Figures/MapScale.png)만 채우기(Fill) 1이고 나머지는 Auto입니다. BodyText를 ‘원도와 사본을 비교하자’, StartButton 안의 StartLabel을 ‘지도 바꾸기’로 고칩니다.

**45쪽 · 첫 지도**

`P045/SourceArt` 또는 `P047/SourceArt`에서 archive-map.png와 archive-copy.png를 선택해 [콘텐츠 → Studio로 임포트](Figures/MapFiles.png)합니다. [SmartStudio의 원본](https://github.com/ingunbi/smart-content-studio/tree/v1.2.2/SmartStudio/Works/archive/assets)과 같은 파일입니다. ScaleBox의 Stretch를 Scale To Fit으로 설정하고 그 안에 Image를 하나 넣습니다. 이름을 MapImage로 바꾸고 변수 여부를 켭니다. **외형 → 브러시 → 이미지**에서 [archive-map](Figures/Brush.png)을 고릅니다. Compile하고 저장한 뒤 Play에서 한 번 누르세요. [제목만 봉투 뒷면으로 바뀌고 지도는 원도인 화면](Figures/MapIntermediate.png)이 정상입니다.

**45쪽 후반과 46쪽 · SmartStudio로 이동**

Play를 멈추고 저장합니다. 별도 제작 ZIP의 `SmartStudio/SmartStudio.uproject`를 여세요. 두 프로젝트 모두 맵이 L_Studio이고 위젯이 WBP_Studio입니다. 창 제목을 먼저 확인합니다. **물길 기록관 → 자료 서랍 열기 → M-12 지도 → 자료 크게 보기 → 자료 닫기**로 원도에 돌아옵니다.

`SmartStudio/Works/archive/project.py`에서 `"photo": page(`를 찾고 다음 줄을 읽습니다. 첫 쌍은 `("인화 뒤집기","reverse")`입니다. Play를 멈춘 뒤 Class Defaults에서 [Keys](Figures/StudioKeys.png)와 [Next1](Figures/StudioNext.png)을 펼칩니다. 새 제작 사본에서 지도는 6 → 7 → 6, 사진은 [8행 앞면](Figures/StudioPhoto.png) → [9행 뒷면](Figures/StudioReverse.png)입니다. 장면을 추가했다면 Keys에서 키를 먼저 찾으세요. `python Tools/CheckExhibits.py`는 이 세 연결을 검사합니다.

**47쪽 · BookLab으로 돌아오기**

1. 45쪽에 저장한 프로젝트나 `P045`의 사본을 엽니다. Titles와 Next1에서 끝 칸을 지웁니다. **Next1의 1번 칸도 2에서 0으로 바꿉니다.** Plates를 Texture2D 오브젝트 참조 배열로 만들고 Compile한 뒤 두 칸을 추가합니다. [배열 세 개와 기본값](Figures/MapArrays.png)

   | 행 | Titles | Plates | Next1 |
   | --- | --- | --- | --- |
   | 0 | 원도 | archive-map | 1 |
   | 1 | 사본 | archive-copy | 0 |

2. ShowRow의 In Range (Integer)에서 Max를 1로 바꾸고 양쪽 Inclusive를 유지합니다. 기존 Titles의 Get은 그대로 둡니다. MapImage를 Get으로 꺼내 파란 핀에서 Set Brush from Texture를 찾습니다. Target은 MapImage입니다.
3. Set Text의 흰 출력 핀을 새 노드의 흰 입력에 잇습니다. Plates에서 새 Get (a copy)을 꺼내 Index에 CurrentRow를, 결과를 Texture 핀에 잇습니다. [연결 확대](Figures/MapBrush.png) · [ShowRow 전체](Figures/MapShowRow.png)
4. Compile하고 저장합니다. [원도](Figures/MapOriginal.png)에서 한 번 누르면 [‘돌턱?’이 표시된 사본](Figures/MapCopy.png), 두 번 누르면 원도입니다. 그림 안의 ‘복사본’과 위젯 제목 ‘사본’은 같은 상태입니다.

| 보이는 증상 | 비교할 곳 |
| --- | --- |
| [제목은 사본, 지도는 원도](Figures/MapNoWire.png) | Set Text 다음 흰 선, MapImage → Target, Plates의 Get → Texture를 확인합니다. |
| [두 번 눌러도 사본](Figures/MapStuck.png) | Next1이 [1, 2]이면 2행은 범위 검사에서 멈춥니다. 두 칸을 [1, 0]으로 바꿉니다. |
| 세로 창에서 지도 위아래가 비어 있음 | 16:9를 유지하는 정상 여백입니다. 지도가 늘어나면 Scale To Fit을, 단추가 가려지면 VerticalBox의 자동 크기와 ScaleBox의 Fill을 확인합니다. |

**48쪽 · 숫자 1과 지도 버튼 연결하기**

1. 방금 만든 `WBP_Studio`에서 **On Clicked (StartButton) → Select1**이 연결돼 있는지 봅니다. `Select1`은 `Next1[CurrentRow]`를 읽어 `ShowRow`를 호출합니다. 컴파일하고 저장합니다.
2. **Content → Studio → BP_StudioController**를 열고 **이벤트 그래프**로 갑니다. 21쪽의 BeginPlay에서 만든 위젯을 `Studio` 변수에 저장하고, **Set Input Mode Game and UI**까지 실행하는지 확인합니다.
3. 그래프의 빈 곳을 오른쪽 클릭한 뒤 **키보드 이벤트 → 1**을 추가합니다. 숫자 패드의 Num 1과 구별합니다. 왼쪽 변수 목록의 `Studio`를 그래프로 끌어 **Get Studio**를 선택합니다.
4. Get Studio의 파란 출력에서 선을 끌어 `Select1`을 검색하고 선택합니다. 노드 이름은 **Select 1**, 아래에는 **Target is WBP Studio**가 표시됩니다. 파란 선은 Target에, 숫자 1 이벤트의 **Pressed**는 흰 실행 입력에 연결합니다. Released는 비워 둡니다.

![BP_StudioController의 1 이벤트, Studio 변수와 Select 1 연결](Figures/MapKey.png)

5. 컴파일하고 저장합니다. `L_Studio`에서 **Play**를 누르고 지도 한가운데를 클릭합니다. 키보드 윗줄의 **1**을 눌렀다 떼면 사본, 다시 누르면 원도입니다. **지도 바꾸기** 버튼도 두 번 누릅니다. 마지막으로 1을 한 번 누르고 버튼을 한 번 클릭하면 원도로 돌아옵니다.

클릭만 된다면 게임 화면 안을 한 번 클릭하고 다시 시도하세요. 계속 반응이 없으면 현재 프로젝트가 `P047`인지, 컨트롤러에서 키보드 이벤트의 Pressed가 연결됐는지, 입력 모드가 **Game and UI**인지 확인합니다. 85쪽의 `L_Exercise`는 별도 위젯을 쓰는 연습 맵입니다.

### 175쪽 · 중앙색을 계산으로 확인하기

압축을 푼 `WidgetLab/Examples` 폴더에서 터미널을 열고 `python check_mix.py`를 실행하세요. [check_mix.py](Examples/check_mix.py)가 읽는 [project.py](Examples/project.py)를 함께 넣었습니다. 제작 원본에서 값을 고쳤다면 `SmartStudio/Works/light` 안에서 같은 명령으로 다시 계산하세요. 첫 줄에 `110 #C7734B`, 둘째 줄에 `111 #C9B2CB`가 표시됩니다.

### 224~225쪽 · 시간 계산 확인하기

`WidgetLab/P225/BookLab.uproject`를 열고 **Play**를 누릅니다. `39 42 0 0 8`을 확인하고 Play를 멈춥니다. `L_Exercise`에서 **Blueprints → Open Level Blueprint**를 열고 `EvaluateStop`의 SetupMin을 3에서 4로 바꿔 보세요. Compile 후 다시 Play를 누르면 `39 43 0 1 0`이 뜹니다. 계산식은 **Content → DispatchPractice → BFL_DispatchTime → EvaluateStop**에 있습니다.

![왼쪽 EvaluateStop에서 오른쪽 Format Text로 잇는 다섯 핀](Figures/EvaluateStop.png)

직접 만들 때는 흰 실행 선을 Event BeginPlay → EvaluateStop → Print String 순으로 연결합니다. 서가의 입력값은 Arrive 39, OpenAt 20, SetupMin 3, GroupAt 42, Seats 8입니다. 아래 줄을 **Format Text**의 Format 칸에 넣고 이름이 같은 출력과 입력을 이으세요.

```text
{Start} {Ready} {WaitMin} {LateMin} {Admitted}
```

**Result → To String (Text) → Print String의 In String**으로 잇습니다. Print to Log를 켜고 Output Log에서 다섯 수를 확인하세요.

| SetupMin | Start | Ready | WaitMin | LateMin | Admitted |
| --- | --- | --- | --- | --- | --- |
| 3분 | 39 | 42 | 0 | 0 | 8 |
| 4분 | 39 | 43 | 0 | 1 | 0 |

214쪽에서 **광장 우선 최종표**를 보고 있다면 **3 배차실 처음 → 1 배차표 작성 → 3 서가 1분 조건 전환 → 4 출발 확정**을 누릅니다. 이미 **1 같은 배차 다시 편집**을 눌렀다면 그 편집표에서 **1 → 1 → 3 → 4**를 누릅니다. 출발 후 1을 다섯 번 누르면 16명, 10시 38분입니다.

229쪽을 따라 할 때는 서가 설치 시간을 기본 3분으로 맞추세요. 221쪽에서 4분으로 바꿨다면 먼저 3분으로 되돌립니다. 인쇄소부터 가는 같은 경로의 결과가 3분일 때 24명·10시 37분, 4분일 때 16명·10시 38분으로 달라집니다.

## 쪽별 실행 화면 비교

각 링크에서 실제 화면을 크게 볼 수 있습니다. 175쪽은 BookLab, 나머지는 SmartStudio입니다. 214쪽 두 그림은 228쪽의 반납 문구까지 추가한 사본입니다. 아직 추가하기 전이라면 인원과 복귀 시각만 대조하세요.

| 쪽 | 먼저 볼 화면 | 이어서 비교할 화면 |
| --- | --- | --- |
| 78 | [복귀표 덮어쓰기 직후 · 전방 입력 검사 전](Figures/UE59-78-after.png) | [1 전방 입력 읽기 · ON, 55 cm](Figures/UE59-78-read.png) |
| 88 | [구동 시험 뒤 · 감지구역 확인](Figures/UE59-88-01.png) | [두 측정값 대조 · 작업표와 꼬리표 대조](Figures/UE59-88-02.png) |
| 145 | [1.25초 · 첫 컷인 청색 창에 자막 표시](Figures/UE59-145-subtitle.png) | [4초 · 둘째 컷인 부조](Figures/UE59-145-cut2.png) |
| 175 | [L_Exercise에서 WBP_LightLab 지정](Figures/LightLevel.png) | [B 보기 클릭 뒤 · B #C9B2CB](Figures/UE59-175-fixed.png) |
| 214 | [광장 우선 유지 · 24명, 10시 27분](Figures/UE59-214-trap.png) | [인쇄소 우선 · 16명, 10시 38분](Figures/UE59-214-right.png) |
| 267 | [잔류수 실험 추가 뒤 저장 유지 · 230 L 남음](Figures/UE59-p267-hold.png) | [청소통 인계 · 0 L 남음](Figures/UE59-p267-draw.png) |
