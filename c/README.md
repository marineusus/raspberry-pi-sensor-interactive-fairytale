# 최종 C 프로그램 — JPG LCD 출력

## 파일

| 파일 | 역할 |
|---|---|
| main.c | 상태·진행 조건·발견 우선순위 판단 |
| Sensor.c | 외부 센서·Func 1 읽기, 변화 감지와 입력 안정화 |
| Record.c | 행동 로그·동화 작성·저장, 상태 기록과 LCD 호출 |
| Display.c | fbi 장면 전환, 5초 인사 뒤 끝 그림 유지 |
| common.h | 핀·감지 기준·상태·함수 선언 |
| OutputCtrl.c / OutputCtrl.h | 제공받은 키트 입출력 제어 라이브러리 |
| Makefile | bakery_lcd / bakery / sensor_test 빌드 |
| SensorTest.c | 선택 사항: 센서 단독 확인용 별도 main 프로그램 |
| lcd/*.jpg | 최종 장면 이미지 9장 |

## 연결 (BCM GPIO 기준)

| 장치 | 연결·그룹 | GPIO | 입력 기준 |
|---|---|---|---|
| 노크 | In.C0 / 그룹 C | 19 | 감지 0 |
| 조도 DO | In.C1 / 그룹 C | 16 | 밝음 0 |
| 자석 | In.C2 / 그룹 C | 20 | 발견 1 |
| Func 1 | 그룹 A / 기능 스위치 줄 0 | 19 | 누름 0 |
| 5인치 LCD | DSI 커넥터 / 800×480 | 미사용 | JPG 출력 |

DIP: **Enable C ON / Select 0 OFF / Select 1 OFF**. 센서 신호는 Din, 조도는 AO 대신 DO를 사용합니다.
노크와 Func 1은 GPIO19를 공유하므로 OC_SelectInput(2), OC_SelectKey(0)으로 입력 경로를 전환합니다.
조도·자석·Func 1은 50ms 안정화, 조도는 추가 300ms 간격을 적용합니다. 노크는 짧은 신호를 즉시 처리합니다.
실물 모형에서 별빵을 자석 센서에서 떼면 발견됩니다. 시작부터 활성화된 입력은 새로운 행동으로 인정하지 않으므로 해제·재감지가 필요합니다.

## 빌드·실행

Raspberry Pi Linux, GCC·Make, WiringPi, fbi 환경이 필요합니다.
저장소 루트에서 다음 명령을 실행합니다.

```sh
cd c
make bakery_lcd
sudo ./bakery_lcd log18.txt story18.txt
cat log18.txt
cat story18.txt
```

JPG 경로는 현재 디렉터리의 lcd/를 기준으로 하므로 반드시 c 폴더 안에서 실행합니다.
첫 인자는 로그, 둘째 인자는 완성 동화 이름입니다. 기존 파일은 덮어쓰지 않습니다.
다음 회차는 log19.txt story19.txt처럼 새 이름으로 실행합니다.

직접 빌드하려면 다음과 같습니다.

```sh
gcc -Wall -DLCD_OUTPUT -o bakery_lcd main.c Sensor.c Record.c Display.c OutputCtrl.c -lwiringPi
```

`make`만 실행하면 LCD 기능이 없는 bakery를 빌드합니다. SensorTest.c에도 main()이 있으므로 `gcc *.c`를 사용하지 않습니다.

선택 사항: 센서 단독 확인

```sh
make sensor_test
sudo ./sensor_test 16
```

## 진행·저장

노크 대기 → 인사 → 자유 탐색 → 성공 또는 미발견 마무리로 진행합니다.
식탁보 확인은 선택 사항이며 반복 확인도 기록합니다. 발견과 Func 1이 동시에 입력되면 발견을 우선합니다.
마지막 행동을 Log()로 기록한 뒤 SaveStory()를 호출해 종료 행동도 완성 동화에 포함합니다.

- log*.txt: 시각과 행동 번호 (1 입장 / 2 식탁보 / 3 발견 / 4 마무리)
- story*.txt: 회차별 완성 동화
- story_work.txt: 작성 중인 동화
- state.txt: 상태·표정·대사 등 기존 8줄 상태 기록
- .lcd.lock: 실행 중 중복 LCD 프로그램을 막는 잠금 파일

state.txt를 기록하는 코드는 유지하지만 JPG LCD 출력은 이 파일을 브라우저로 읽지 않습니다.
frontend/와 웹 서버는 최종 LCD 실행에 필요하지 않습니다.
인사 5초 후 끝 그림을 유지한 채 C가 종료됩니다. 정상 마무리는 Func 1을 사용하며 Ctrl+C에서는 완성 동화가 없을 수 있습니다.
소스 대사와 동화의 기존 빵 상자 문구는 원본 그대로 보존했습니다. 실제 발견 입력은 자석 센서에서 별빵을 떼는 동작입니다.
