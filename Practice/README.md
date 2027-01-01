# 실습 자료

## 여울 아케이드 11 · 언리얼 엔진 5.9 블루프린트

| 실습 | 받을 파일 |
| --- | --- |
| 본문 12쪽과 297쪽에서 시작하는 세 작품 | [Yeoul11-Core-UE59.zip](https://github.com/ingunbi/smart-content-studio/raw/main/Practice/Yeoul11-Core-UE59.zip) |
| 세 작품을 더 고쳐 보는 심화 과정 | [Yeoul11-Advanced-UE59.zip](https://github.com/ingunbi/smart-content-studio/raw/main/Practice/Yeoul11-Advanced-UE59.zip) |

압축을 모두 풀고 **먼저_읽기.txt**를 엽니다. 여섯 작품은 각각 독립된 5.9 프로젝트입니다. C++ 컴파일을 요구하지 않습니다. 첫 실습에서는 Art/00의 그림 세 장만 가져옵니다. 연습 프로젝트는 예제와 다른 폴더에 만드세요.

Core 파일에 로봇의 도로와 차량, 숲과 충돌 상자를 배치한 준비 레벨이 있습니다. `Graphs/단계별_실습.html`에서 실제 편집기 화면을 눌러 크게 보세요.

### 빈 프로젝트에서 시작하기

같은 이름의 프로젝트를 구별하기 위해 압축을 푸는 곳은 `D:/Files`, 직접 만드는 곳은 `D:/Lab`으로 나눕니다. 다른 드라이브를 사용해도 됩니다. 편집기에서 직접 조립한 뒤 막힌 부분이 있을 때만 완성본의 해당 이벤트를 펼쳐 비교하세요.

| 쪽 | 작품과 폴더 | 내 프로젝트에서 쓸 자료 |
| --- | --- | --- |
| 13~47 | 첫 항해 · FogHarbor에서 G00/L_Pier 열기 | Art/00의 PNG 세 장과 Graphs/00 |
| 48~106 | 안개섬 인양대 · FogHarbor | Art/01의 그림과 효과음, 연결표.html, Graphs/01 |
| 107~184 | 번개 배송 로봇 · BoltRun | Art/02의 G02 전체, WAV, BoltRun_연결표.html |
| 185~267 | 야생동물 탐험대 · FoxTrail | Art/03의 G03 전체와 조립과_핀배선.html |

### 준비 레벨로 시작하기

1. 언리얼 엔진 5.9에서 게임 → 기본 → 블루프린트를 골라 빈 프로젝트를 만들고 편집기를 닫습니다. 각 작품은 새 프로젝트에서 시작합니다.
2. 로봇은 `D:/Files/Art/02/G02`를 통째로 `D:/Lab/BoltRun/Content` 아래에 복사합니다. `G02/L_Dispatch.umap` 옆에 `Paint`가 있어야 합니다. 레벨에는 도로와 로봇, 카메라가 있고 조작판은 아직 없습니다. 효과음은 따로 가져옵니다.
3. 숲은 `D:/Files/Art/03/G03`을 통째로 `D:/Lab/FoxTrail/Content` 아래에 복사합니다. `G03/L_Trail.umap` 옆에 `Art`가 있어야 합니다. 숲과 충돌 상자는 배치되어 있습니다. 여우와 촬영 동작을 직접 만드세요. 처음부터 숲을 배치하려면 새 프로젝트에 `G03/Art`만 같은 구조로 복사합니다.
4. 내가 만든 프로젝트를 다시 열고 해당 레벨을 더블클릭합니다. 준비 레벨에는 게임 블루프린트가 없습니다. 파일을 덮어쓰겠느냐는 창이 뜨면 취소하고, 이미 작업한 프로젝트나 완성본에 복사하고 있는지 확인하세요.

### 심화 실습

Advanced 파일을 풀고 원하는 작품 폴더에서 .uproject를 엽니다. 플레이 메뉴에서 새 에디터 창을 고릅니다. 에디터에서 돌아올 때는 Esc를 누릅니다. 가이드의 그림까지 보려면 Guide 폴더 전체를 유지하세요.

- [04 쌍둥이 광선](../docs/yeoul11-bp/04/README.md)에서 연동 거울과 분기 보석을 만져 봅니다. 재현할 수 있는 세 방의 경로를 미리 정의했습니다.
- [05 그림을 찾아줘!](../docs/yeoul11-bp/05/README.md)에서 손님의 주문 순서와 연속 점수를 바꿔 봅니다.
- [06 범람하는 마을](../docs/yeoul11-bp/06/README.md)에서 물길과 둑의 높이를 바꿉니다.

### 내려받은 파일을 검사하려면

[검사기](https://github.com/ingunbi/smart-content-studio/raw/main/Practice/check_yeoul11.py)와 [체크섬 목록](https://github.com/ingunbi/smart-content-studio/raw/main/Practice/Yeoul11-SHA256SUMS.txt)을 ZIP 옆에 두고 Python 3에서 `python check_yeoul11.py`를 실행하세요. 선택 사항입니다. 파일 구성과 버전, 해시를 확인하며 게임을 대신 플레이하지 않습니다.

---

## 블루프린트로 만드는 세 전시 · UE 5.9

## 스피커를 만드는 책의 12쪽과 297쪽

**[Studio-Lab-UE59.zip 내려받기](https://github.com/ingunbi/smart-content-studio/raw/main/Practice/Studio-Lab-UE59.zip)**

파일 탐색기에서 모두 압축 풀기를 선택하세요. 먼저_읽기.txt 옆에 Art, Map, Stage, Room이 보이면 맞습니다. D:/Files에 풀고 D:/Lab에 작업합니다. 필요한 경우 두 경로 모두 C 드라이브로 바꿔도 됩니다.

| 책 | 직접 만들 때 준비할 것 | 비교할 프로젝트 |
| --- | --- | --- |
| 13~35쪽 · 첫 버튼 | Map/Click 폴더를 Lab/Try 아래에 복사합니다. | Map/Click/BookLab.uproject |
| 36~90쪽 · 물길 기록관 | Art/Map의 PNG 두 장을 가져옵니다. 사본의 원은 창고 오른쪽에 있습니다. | Map/BookLab/BookLab.uproject |
| 91~155쪽 · 야간 개관 연출실 | Art/Stage의 door, relief, window 순으로 WAV를 넣습니다. | Stage/ShowLab/ShowLab.uproject |
| 156~275쪽 · 인터랙티브 쇼룸 | 기본 도형으로 조립합니다. 재생 후 화면을 클릭하고 W 세 번, E 한 번을 누릅니다. | Room/RoomLab/RoomLab.uproject |

세 작품은 각각 새 프로젝트에서 만듭니다. 비교할 때는 작업을 저장하고 에디터를 닫으세요. 처음부터 따라 만든 파일은 별도 폴더에 보관합니다. 258쪽의 각도 변경과 269쪽의 배열 검사는 262쪽의 사본에서 진행하세요. 294쪽의 보폭 실험은 원래 쇼룸을 다시 복사해 시작합니다.

- 70쪽에서 사본의 붉은 원 중심은 (960, 324)입니다. 원이 그림 가운데 있으면 ZIP 이름을 확인하세요.
- 134쪽에서 Clips는 배열이고 PlayingSound는 단일 오디오 컴포넌트입니다.
- 269쪽에서 Component Class를 바꾸기 전에 Return Value에서 나온 두 선과 Array Element에서 나온 한 선을 끊습니다. 바꾸고 나서 Array, Target Array, Object 순으로 잇습니다.
- 선택 사항으로 [파일 검사기](https://github.com/ingunbi/smart-content-studio/raw/main/Practice/check_studio_lab.py)를 ZIP 옆에 저장해 Python 3.9 이상에서 `python check_studio_lab.py`를 실행할 수 있습니다. 압축을 풀지 않고 파일 구성, 누락과 손상, 프로젝트 설정, 그림과 효과음의 일치를 확인합니다. 별도 설치 없이 실습하려면 ZIP만 받으세요.

## 운반 로봇 정비소를 만드는 책의 실습 자료

지도 이름이 같아도 붉은 원의 위치가 다릅니다. 운반 로봇이 두 번째 작품인 경우에만 아래 자료를 쓰세요.

김인권 지음 · 아이스큐브랩 발행 《게임엔진을 활용한 스마트 콘텐츠 제작 및 프로젝트 가이드》 실습 자료

**[ThreeWorks-UE59.zip 내려받기](https://github.com/ingunbi/smart-content-studio/raw/main/Practice/ThreeWorks-UE59.zip)**

Windows에서 압축을 전부 푼 다음 새 작업 폴더를 따로 만드세요. Games → Blank → Blueprint로 시작합니다. 직접 가져올 PNG와 WAV는 **Art**에 있습니다. 막힐 때만 비교 프로젝트를 복사해 열어 보세요. 같은 이름의 프로젝트를 한 폴더에 합치면 작업한 내용이 바뀔 수 있습니다.

| 작품 | 원본 | 단계별 비교 폴더 | 첫 시험 |
| --- | --- | --- | --- |
| 물길 기록관 | Art/Map | Map 아래 Click → Titles → OneMap → Basic → Desk | Basic에서 지도를 두 번 바꿔 원도로 돌아옵니다. |
| 운반 로봇 정비소 | Art/Robot | Robot 아래 Basic → Depot → Confirm | 동측 E에서 거절된 뒤 작업표로 돌아와 서측 W를 누릅니다. |
| 야간 개관 연출실 | Art/Show | Show 아래 Basic → Screen | 순서와 조명, 자막을 바꿉니다. Screen에서 상영 중 취소하고 다시 틀어 봅니다. |

지도와 로봇은 BookLab.uproject, 연출실은 ShowLab.uproject를 엽니다. OneMap은 제목만 바뀌고 그림은 한 장으로 남는 중간 단계입니다. Confirm에는 마지막 서명 직전의 확인 화면이 들어 있습니다.

## 추가 실습 세 편

**[55쪽 별책 PDF](https://github.com/ingunbi/smart-content-studio/raw/main/Practice/Bonus-UE59.pdf)** · **[Bonus-UE59.zip 실습 자료](https://github.com/ingunbi/smart-content-studio/raw/main/Practice/Bonus-UE59.zip)**

각 실습은 18쪽입니다. 별책 첫 쪽에서 배우고 싶은 작품을 누르세요. 본책을 끝내기 전에도 원하는 편부터 시작할 수 있습니다. 아래 쪽수는 별책 기준입니다.

| 별책 | 직접 해 볼 일 | 결과를 비교하는 방법 |
| --- | --- | --- |
| 2~19쪽 · 빛 혼합 공방 | 두 빛의 겹침을 바꾸고 중앙색을 표시합니다. | A에서 #C7734B, B에서 #C9B2CB가 보입니다. |
| 20~37쪽 · 이동 전시 배차실 | 설치 완료 시각과 입장 인원을 계산합니다. | 37쪽에서 매번 Play 후 ‘늦은 인수’를 누릅니다. OpenAt이 40이면 0명, 39이면 8명입니다. |
| 38~55쪽 · 빗물 정원 설계대 | 같은 양의 비를 네 구간으로 다르게 나눕니다. | 앞집중 비와 고른 비의 누적 넘침은 각각 460 L와 260 L입니다. |

1. ZIP 안의 WidgetLab/P086을 작품마다 새로 복사하세요. 복사한 폴더를 LightLab, DispatchLab, RainLab으로 구분합니다. 처음 로봇 화면이 뜨면 입력 설정이 정상입니다.
2. 사본 안의 BookLab.uproject를 열어 L_Exercise에서 시작합니다. 배차의 첫 계산은 L_Dispatch에서 합니다. P175와 P225는 중간 비교 예제입니다.
3. 각 완성 단계는 Answers 안의 해당 폴더에서 엽니다. L_Exercise를 실행하세요. 빗물 실습의 시작 배열은 700, 400, 100, 0입니다.

각 ZIP의 SHA256SUMS.txt는 압축을 풀었을 때의 파일 목록입니다. [다운로드 파일의 SHA-256](SHA256SUMS.txt)도 함께 제공합니다.
