/* 수업의 센서 읽기와 기능 스위치 읽기: 센서 3개 + 보드 Func 1. */
#include <stdio.h>
#include <stdlib.h>
#include <wiringPi.h>
#include "OutputCtrl.h"
#include "common.h"

/* 이 파일에서 이전 값을 계속 기억한다. */
static int before_knock, before_light, before_magnet;
static int before_finish;
static unsigned int last_light;

void InitSensors(void)
{
    if (wiringPiSetupGpio() == -1) {
        printf("GPIO 초기화 실패\n");
        exit(1);
    }
    OC_Init();
    OC_SelectInput(2);                /* 입력 그룹 C */
    pinMode(KNOCK_PIN, INPUT);
    pinMode(LIGHT_PIN, INPUT);
    pinMode(MAGNET_PIN, INPUT);

    before_knock = digitalRead(KNOCK_PIN);
    before_light = digitalRead(LIGHT_PIN);
    before_magnet = digitalRead(MAGNET_PIN);
    last_light = millis() - 300;
    printf("시작 값: 노크=%d 조도=%d 자석=%d\n",
           before_knock, before_light, before_magnet);

    /* 수업의 스위치 읽기: 줄 0 = Func 1~4. 누르면 LOW. */
    OC_SelectKey(0);
    pullUpDnControl(FINISH_SWITCH_PIN, PUD_UP);
    before_finish = digitalRead(FINISH_SWITCH_PIN);
    pullUpDnControl(FINISH_SWITCH_PIN, PUD_OFF);
    OC_SelectInput(2);                 /* 외부 센서 그룹 C로 복귀 */
    printf("Func 1 시작 값: %d\n", before_finish);
}

SensorEvent ReadSensors(void)
{
    int knock, light, magnet, finish;
    unsigned int now;
    SensorEvent event = {0, 0, 0, 0};

    /* 먼저 외부 센서 그룹 C를 읽는다. */
    OC_SelectInput(2);
    knock = digitalRead(KNOCK_PIN);
    light = digitalRead(LIGHT_PIN);
    magnet = digitalRead(MAGNET_PIN);
    now = millis();

    /* 수업처럼 값이 바뀌었는지 먼저 확인한다. */
    if (knock != before_knock) {
        printf("노크 값: %d\n", knock);
        if (knock == KNOCK_ACTIVE)
            event.knock = 1;
        before_knock = knock;
    }

    if (light != before_light) {
        printf("조도 값: %d\n", light);
        if (light == LIGHT_ACTIVE) {
            if (now - last_light >= 300) {
                event.light = 1;
                last_light = now;
            }
        }
        before_light = light;
    }

    if (magnet != before_magnet) {
        printf("자석 값: %d\n", magnet);
        if (magnet == MAGNET_ACTIVE)
            event.magnet = 1;
        before_magnet = magnet;
    }

    /* 같은 GPIO 19에서 기능 스위치를 읽기 위해 입력 경로를 바꾼다. */
    OC_SelectKey(0);
    pullUpDnControl(FINISH_SWITCH_PIN, PUD_UP);
    finish = digitalRead(FINISH_SWITCH_PIN);
    if (finish != before_finish) {
        printf("Func 1 값: %d\n", finish);
        if (finish == LOW)
            event.finish = 1;
        before_finish = finish;
    }
    pullUpDnControl(FINISH_SWITCH_PIN, PUD_OFF);
    OC_SelectInput(2);
    return event;
}
