# 숲속 고양이 빵가게 — 별빵 보물찾기

Raspberry Pi 실습 키트 기반 센서 반응형 인터랙티브 동화 시스템입니다.
노크·조도·자석 센서와 보드 Func 1을 읽고, 실제 행동 순서를 동화 파일로 저장합니다.
**최종 구현은 5인치 DSI LCD에 JPG 9장을 fbi로 직접 출력하는 C 프로그램입니다.**

## 바로 실행

Raspberry Pi Linux에 WiringPi와 fbi가 설치된 환경에서 실행합니다.

```sh
cd c
make bakery_lcd
sudo ./bakery_lcd log18.txt story18.txt
```

반드시 `make bakery_lcd`를 사용합니다. `make`만 실행하면 LCD 출력을 포함하지 않는 `bakery`가 빌드됩니다.
이미 있는 로그·동화 파일 이름은 거부하므로 다음 체험은 새 이름으로 실행합니다.

- [최종 소스 ZIP — C/H·Makefile·JPG 9장](submission/2024140041_정수현_텀프로젝트_소스.zip)
- [센서 연결·파일 구성·빌드 안내](c/README.md)
- [LCD 실행 안내](c/LCD_실행방법.md)
- [실제 Pi에서 생성한 성공·미발견 결과](examples/real_pi/)
- [검증 내용과 범위](c/검증기록.txt)
- [개발 회고](docs/DEVELOPMENT_RETROSPECTIVE.md)
- [포트폴리오 정리](docs/PORTFOLIO.md)
- [시연 영상 (YouTube)](https://www.youtube.com/watch?v=mKrs_rOQTf0)

## 구성

```text
c/                  최종 C 소스·헤더·Makefile
  lcd/              최종 LCD용 800×480 JPG 9장
submission/         실행에 필요한 18개 파일만 담은 소스 ZIP
examples/real_pi/   실제 로그·완성 동화 예시
frontend/           초기 HTML 화면과 이미지 제작 자료 (최종 LCD 실행에는 불필요)
docs/               개발 회고·포트폴리오·실물 사진·장면 미리보기
```

센서·Func 1 → C의 상태 판단 → JPG 화면 전환 + 행동 로그·동화 저장 순서로 동작합니다.
최종 실행에는 Chromium, Python 웹 서버, frontend/가 필요하지 않습니다.

## 동작

노크 → 입장 인사 → 자유 탐색 → 별빵 발견 또는 Func 1 마무리.
식탁보를 들추면 탐색 반응과 문장을 추가합니다. 식탁보를 건너뛰거나 반복해서 확인할 수 있습니다.
실물 모형에서는 **별빵을 자석 센서에서 떼면 발견 입력(1)** 으로 처리합니다.
발견과 Func 1이 동시에 감지되면 발견을 우선합니다.

입장 인사는 약 8초, 식탁보 반응은 약 3초입니다. 정상 엔딩에서는 동화를 저장하고 인사 5초 뒤 끝 그림을 표시합니다.
C 프로그램은 터미널로 복귀하며 끝 그림은 유지합니다. 다음 실행에서 새 시작 그림으로 바뀝니다.
정상 마무리는 Func 1을 사용합니다. Ctrl+C는 정상 엔딩이 아니므로 완성 동화가 없을 수 있습니다.

아래는 장면 제작에 사용한 PNG 원본 미리보기입니다. 실제 LCD 실행에는 `c/lcd/`의 JPG를 사용합니다.

![시작 화면](docs/lcd-preview/wait.png)

| 입장 | 탐색 | 발견 | 끝 |
|---|---|---|---|
| ![](docs/lcd-preview/intro.png) | ![](docs/lcd-preview/sad.png) | ![](docs/lcd-preview/success.png) | ![](docs/lcd-preview/end_success.png) |

## 실제 결과와 확인 범위

`log16.txt`는 입장→식탁보→발견(1·2·3), `log17.txt`는 입장→미발견 마무리(1·4)를 기록합니다.
각 완성 동화가 `story16.txt`, `story17.txt`에 보존되어 있습니다.

최종 main.c·Sensor.c·Record.c·OutputCtrl.c에 가상 GPIO·LCD를 연결한 PC 시험 28개를 통과했습니다.
LCD용 C 소스 5개는 ARM64 Linux 대상으로 `-Wall -Werror` 컴파일을 확인했습니다.
이 점검은 PC 검증입니다. 실제 Pi에서 생성한 결과는 examples/real_pi/에 별도로 보존했으며, PC 점검 과정에서 센서·LCD를 새로 재시험한 것은 아닙니다.

## 개발 과정에서 겪은 어려움과 회고

청소년의집 봉사활동에서 얻은 장난감 아이디어를, 직접 탐색한 행동이 동화의 내용이 되는 장치로 발전시켰습니다.
초기에는 분리한 리깅 에셋을 HTML에서 움직이고 표정을 크로스페이드·모핑하도록 준비했지만,
실제 LCD와 C 상태 파일을 연결하는 과정을 안정적으로 마무리하지 못해 JPG 직접 출력으로 변경했습니다.

개발 과정에서는 센서별 감지값과 중복 입력, GPIO19 공유, 자유 탐색과 동시 입력의 처리 규칙,
끝 그림을 유지하면서 터미널로 돌아오는 종료 처리와 다음 회차의 기록 보존을 해결해야 했습니다.
준비했던 애니메이션을 최종 장치에 적용하지 못한 아쉬움과, 실제 행동과 일부 대사 표현이 다른 점도 기록했습니다.

- [상세 개발 회고 — 기획·시도·문제 해결·남은 과제](docs/DEVELOPMENT_RETROSPECTIVE.md)
- [포트폴리오 정리 — 구조·구현 판단·실물 결과·검증 근거](docs/PORTFOLIO.md)

### 실제 제작 모습

| 실물 모형과 LCD | 식탁보와 조도 센서 |
|---|---|
| ![모형과 LCD](docs/project/model-and-lcd.jpg) | ![센서 탐색 모습](docs/project/cloth-sensor.jpg) |

개별 기능이 동작하는 것과 전체 체험이 안정적으로 이어지는 것은 달랐습니다.
구현 환경에 맞춰 방식을 조정하고, 입력부터 저장·종료·재실행까지 확인하는 과정의 중요성을 배웠습니다.
