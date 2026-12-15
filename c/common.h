#ifndef COMMON_H
#define COMMON_H

/* 연결안: 노크 In.C0 / 조도 In.C1 / 자석 In.C2. BCM GPIO 번호 사용. */
#define KNOCK_PIN 19
#define LIGHT_PIN 16
#define MAGNET_PIN 20

/* 보드의 Func 1: 입력 그룹 A, 기능 스위치 줄 0의 첫째 칸.
 * 노크와 GPIO 19를 공유하지만 OC_SelectKey / OC_SelectInput으로 구분한다. */
#define FINISH_SWITCH_PIN 19

/* 감지 기준: 노크 0, 밝음 0, 자석 1 (최근 실습 요청으로 반전). */
#define KNOCK_ACTIVE 0
#define LIGHT_ACTIVE 0
#define MAGNET_ACTIVE 1

/* 조도·자석·Func 1은 같은 값이 50ms(0.05초) 유지되면 인정한다. */
#define SENSOR_STABLE_MS 50

/* 현재 동화 상태 */
#define WAIT_KNOCK 0
#define INTRO 1
#define SEARCH 2
#define SUCCESS 3
#define FINISH 4

/* 기록할 행동 이름 */
#define ENTER_EVENT 1
#define TABLE_EVENT 2
#define FOUND_EVENT 3
#define FINISH_EVENT 4

typedef struct {
    int knock;
    int light;
    int magnet;
    int finish;
} SensorEvent;

void InitSensors(void);
SensorEvent ReadSensors(void);
void InitRecord(const char *log_name, const char *story_name);
void Log(int action);
void SaveStory(void);
void Show(int state, int table_checked, int star_found,
          const char *face, const char *text);

/* LCD 전용 빌드에서만 사용하는 화면 출력 함수. */
#ifdef LCD_OUTPUT
void InitDisplay(void);
void CheckDisplay(void);
void DisplayScene(int state, const char *face, const char *text);
void FinishDisplay(int star_found);
#endif

#endif
