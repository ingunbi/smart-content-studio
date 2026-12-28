# 언리얼 엔진 5.9에서 만드는 세 작품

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
