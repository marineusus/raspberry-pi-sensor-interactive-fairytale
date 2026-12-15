/* 수업의 센서 읽기와 기능 스위치 읽기: 센서 3개 + 보드 Func 1. */
#include <stdio.h>
#include <stdlib.h>
#include <wiringPi.h>
#include "OutputCtrl.h"
#include "common.h"

/* 이 파일에서 이전 값을 계속 기억한다. */
static int before_knock, before_light, before_magnet;
static int before_finish;
/* 순간적으로 읽은 값과, 그 값으로 바뀐 시각을 따로 기억한다. */
static int light_value, magnet_value, finish_value;
static unsigned int light_changed, magnet_changed, finish_changed;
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
    light_value = before_light;
    magnet_value = before_magnet;
    light_changed = millis();
    magnet_changed = light_changed;
    last_light = millis() - 300;
    printf("시작 값: 노크=%d 조도=%d 자석=%d\n",
           before_knock, before_light, before_magnet);

    /* 수업의 스위치 읽기: 줄 0 = Func 1~4. 누르면 LOW. */
    OC_SelectKey(0);
    pullUpDnControl(FINISH_SWITCH_PIN, PUD_UP);
    before_finish = digitalRead(FINISH_SWITCH_PIN);
    finish_value = before_finish;
    finish_changed = millis();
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

    /* 노크는 신호가 짧으므로 바로 전달한다. main.c는 첫 입장만 처리한다. */
    if (knock != before_knock) {
        printf("노크 값: %d\n", knock);
        if (knock == KNOCK_ACTIVE)
            event.knock = 1;
        before_knock = knock;
    }

    /* 값이 다시 바뀌면 50ms를 처음부터 센다. delay로 기다리지 않는다. */
    if (light != light_value) {
        light_value = light;
        light_changed = now;
    }
    if (now - light_changed >= SENSOR_STABLE_MS) {
        if (light_value != before_light) {
            printf("조도 안정 값: %d\n", light_value);
            if (light_value == LIGHT_ACTIVE) {
                if (now - last_light >= 300) {
                    event.light = 1;
                    last_light = now;
                }
            }
            before_light = light_value;
        }
    }

    if (magnet != magnet_value) {
        magnet_value = magnet;
        magnet_changed = now;
    }
    if (now - magnet_changed >= SENSOR_STABLE_MS) {
        if (magnet_value != before_magnet) {
            printf("자석 안정 값: %d\n", magnet_value);
            if (magnet_value == MAGNET_ACTIVE)
                event.magnet = 1;
            before_magnet = magnet_value;
        }
    }

    /* 같은 GPIO 19에서 기능 스위치를 읽기 위해 입력 경로를 바꾼다. */
    OC_SelectKey(0);
    pullUpDnControl(FINISH_SWITCH_PIN, PUD_UP);
    finish = digitalRead(FINISH_SWITCH_PIN);
    if (finish != finish_value) {
        finish_value = finish;
        finish_changed = now;
    }
    if (now - finish_changed >= SENSOR_STABLE_MS) {
        if (finish_value != before_finish) {
            printf("Func 1 안정 값: %d\n", finish_value);
            if (finish_value == LOW)
                event.finish = 1;
            before_finish = finish_value;
        }
    }
    pullUpDnControl(FINISH_SWITCH_PIN, PUD_OFF);
    OC_SelectInput(2);
    return event;
}
