# 스마트 콘텐츠 제작실

김인권 지음, 아이스큐브랩 발행 《게임엔진을 활용한 스마트 콘텐츠 제작 및 프로젝트 가이드》 전면개정판의 언리얼 엔진 5.8 실습 프로젝트입니다. 기록관에서 빗물 정원까지 여섯 작품을 한 실행본에서 체험하고, 제작 프로젝트에서 그림과 소리, 장면 사이의 연결을 고칠 수 있습니다.

[Windows 실행본 다운로드](https://github.com/ingunbi/smart-content-studio/releases/download/v1.0.0/SmartStudio-Windows-x64.zip) · [UE 제작 프로젝트 다운로드](https://github.com/ingunbi/smart-content-studio/releases/download/v1.0.0/SmartStudio-UE5.8-Source.zip) · [책과 같은 버전의 배포 자료](https://github.com/ingunbi/smart-content-studio/releases/tag/v1.0.0)

## 위젯 실습

[실습 순서와 문제 해결](WidgetLab/README.md) · [WidgetLab-UE5.9.zip 받기](https://github.com/ingunbi/smart-content-studio/releases/download/v1.0.0/WidgetLab-UE5.9.zip)

직접 만든 위젯을 비교할 때는 **UE 5.9**용 예제를 엽니다. 압축을 풀고 `WidgetLab/P021/BookLab.uproject`에서 **Play → 판독 시작**을 누르세요. ‘버튼 연결 성공’이 뜨면 첫 실습을 마친 것입니다. 24쪽 제목 전환, 47쪽 지도 비교, 86쪽 운반 로봇과 175쪽 빛 혼합도 각각 독립된 폴더에 있습니다.

여섯 작품 전체를 편집하거나 `Works`의 원자료를 고칠 때는 위의 **UE 5.8.4**용 제작 프로젝트를 사용하세요. 두 버전의 프로젝트는 별도 폴더에 둡니다.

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

## 제작 프로젝트 열기

1. 제작 프로젝트의 압축을 푼 뒤 Windows용 Unreal Engine 5.8.4에서 `SmartStudio/SmartStudio.uproject`를 엽니다.
2. 콘텐츠 브라우저에서 `/Game/Studio/L_Studio` 레벨을 열고 Play를 누릅니다.
3. [Works](SmartStudio/Works)에서 작품을 고르고 `project.py`의 장면과 `assets`의 그림·음원을 확인합니다. 수정은 별도의 작업 사본에서 시작하세요.
4. 에디터에서 Play를 종료한 뒤 Output Log의 Cmd 입력란에 아래 명령을 입력합니다. 예시의 경로는 실제 압축을 푼 위치로 바꿉니다. 에디터가 바뀐 자료를 가져오면 Play로 다시 확인합니다.

```text
py "C:/StudioCourse/SmartStudio/Tools/RebuildExhibits.py"
```

일반 Python에서 연결을 점검하려면 `SmartStudio.uproject`가 있는 폴더에서 `python Tools/CheckExhibits.py`를 실행합니다. 배포 버전에는 도달 가능한 장면 422개와 경로 23개, 경로 안의 전환 273개가 있습니다. 기본 프로젝트는 편집을 마친 상태여서 자료 가져오기는 원본을 바꾼 경우에만 필요합니다. [프로젝트 사용 안내](SmartStudio/사용안내.txt)

## 크레디트

저자 김인권 · 발행처 아이스큐브랩. 화면에 사용한 나눔고딕의 저작권과 이용 조건은 [SIL Open Font License 1.1 전문](SmartStudio/ThirdPartyNotices/NanumGothic-OFL.txt)에서 확인할 수 있습니다. Unreal Engine은 Epic Games의 제품입니다.
