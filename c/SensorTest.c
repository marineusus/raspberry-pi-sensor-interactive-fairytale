/* 실물 센서 하나만 시험하는 별도 프로그램. 동화 프로그램과 따로 빌드한다. */
#include <stdio.h>
#include <stdlib.h>
#include <wiringPi.h>
#include "OutputCtrl.h"

int main(int argc, char *argv[])
{
    int pin, now, before = -1;

    if (argc != 2) {
        printf("사용법: %s GPIO번호\n", argv[0]);
        printf("In.C0=19, In.C1=16, In.C2=20, In.C3=26\n");
        return 1;
    }
    pin = atoi(argv[1]);
    if (pin != 19 && pin != 16 && pin != 20 && pin != 26) {
        printf("입력 그룹 C의 GPIO 19, 16, 20, 26 중 하나를 입력하세요.\n");
        return 1;
    }
    if (wiringPiSetupGpio() == -1) {
        printf("GPIO 초기화 실패\n");
        return 1;
    }
    OC_Init();
    OC_SelectInput(2);
    pinMode(pin, INPUT);
    printf("In.C의 GPIO %d 시험. Ctrl+C로 종료합니다.\n", pin);
    while (1) {
        now = digitalRead(pin);
        if (now != before) {
            printf("센서 값: %d\n", now);
            before = now;
        }
        delay(50);
    }
}
