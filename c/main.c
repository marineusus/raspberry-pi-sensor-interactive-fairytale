/* 수업의 argc/argv, 함수 호출, if문을 이용한 동화 진행. */
#include <stdio.h>
#include <wiringPi.h>
#include "common.h"

int main(int argc, char *argv[])
{
    SensorEvent input;
    int state = WAIT_KNOCK;
    int table_checked = 0;
    int star_found = 0;
    int table_reaction = 0;
    unsigned int now, entered = 0, reaction_time = 0;

    /* 수업의 실행 인자 예제: 로그 파일 이름과 동화 파일 이름을 받는다. */
    if (argc != 3) {
        printf("사용법: %s 로그파일 동화파일\n", argv[0]);
        printf("예: ./bakery log01.txt story01.txt\n");
        return 1;
    }
#ifdef LCD_OUTPUT
    InitDisplay();
#endif
    InitRecord(argv[1], argv[2]);
    InitSensors();
    Show(state, table_checked, star_found,
         "normal", "여기는 숲속 고양이 빵가게예요. 똑똑! 문을 두드려 주세요.");

    while (state != SUCCESS && state != FINISH) {
#ifdef LCD_OUTPUT
        CheckDisplay();
#endif
        input = ReadSensors();
        now = millis();

        if (state == WAIT_KNOCK && input.knock) {
            state = INTRO;
            entered = now;
            Log(ENTER_EVENT);
            Show(state, table_checked, star_found,
                 "surprised", "안녕! 나는 모카예요. 별빵이 안 보여요. 같이 찾아줄래요?");
        }
        if (state == INTRO && now - entered >= 8000) {
            state = SEARCH;
            Show(state, table_checked, star_found,
                 "waiting", "여기저기 살펴보며 별빵을 찾아봐요! 찾으면 빵 상자에 쏙 놓아 주세요.");
        }

        /* 설명 중 행동도 감지한다. 어떤 장소를 먼저 확인해도 된다. */
        if (state == INTRO || state == SEARCH) {
            if (input.light) {
                state = SEARCH;
                table_checked = 1;
                table_reaction = 1;
                reaction_time = now;
                Log(TABLE_EVENT);
                Show(state, table_checked, star_found,
                     "sad", "어라? 여기에는 별빵이 없네요. 다른 곳도 한 번 찾아보아요!");
            }

            /* 발견과 마무리 버튼이 겹치면 발견이 우선이다. */
            if (input.magnet) {
                state = SUCCESS;
                star_found = 1;
                Log(FOUND_EVENT);
                SaveStory();
                Show(state, table_checked, star_found,
                     "happy", "우와, 별빵이다! 반짝반짝 별빵을 찾았어요! 도와줘서 고마워요!");
            } else if (input.finish) {
                state = FINISH;
                Log(FINISH_EVENT);
                SaveStory();
                Show(state, table_checked, star_found,
                     "normal", "오늘은 여기까지! 같이 찾아줘서 고마워요. 다음에 또 놀러 와요!");
            } else if (state == SEARCH && table_reaction) {
                if (now - reaction_time >= 3000) {
                    table_reaction = 0;
                    Show(state, table_checked, star_found,
                         "waiting", "별빵이 어디에 꼭꼭 숨었을까요? 다른 곳도 살펴봐요!");
                }
            }
        }
        delay(5);
    }
#ifdef LCD_OUTPUT
    FinishDisplay(star_found);
#endif
    printf("체험 종료. 새 파일 이름으로 실행하면 다시 체험할 수 있습니다.\n");
    return 0;
}
