/* 수업의 파일 입출력과 sensorlog.c를 이용한 기록·동화·화면 정보 저장. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "common.h"

static const char *log_file;
static const char *story_file;
static int table_count = 0;
static int revision = 0;

/* fopen 실패 확인을 여러 번 쓰지 않도록 함수로 묶었다. */
static FILE *OpenFile(const char *name, const char *mode)
{
    FILE *fp = fopen(name, mode);
    if (fp == NULL) {
        printf("파일을 열 수 없습니다: %s\n", name);
        exit(1);
    }
    return fp;
}

static void CloseFile(FILE *fp)
{
    if (fclose(fp) != 0) {
        printf("파일 닫기/저장 실패\n");
        exit(1);
    }
}

/* 기록 출력이 실패했다면 완성 동화를 저장했다고 처리하지 않는다. */
static void WriteLine(FILE *fp, const char *line)
{
    if (fputs(line, fp) == EOF) {
        printf("파일 쓰기 실패\n");
        exit(1);
    }
}

/* 이전 체험의 파일을 덮어쓰지 않는다. */
static void CheckNewFile(const char *name)
{
    FILE *fp = fopen(name, "r");
    if (fp != NULL) {
        CloseFile(fp);
        printf("이미 있는 파일입니다. 다른 이름을 사용하세요: %s\n", name);
        exit(1);
    }
}

void InitRecord(const char *log_name, const char *story_name)
{
    FILE *fp;
    const char *reserved[] = {"state.txt", "story_work.txt"};
    int i;

    /* 출력 파일은 현재 폴더의 파일 이름만 받는다. 예약 파일과의 충돌을 피한다. */
    for (i = 0; log_name[i] != '\0'; i++) {
        if (log_name[i] == '/' || log_name[i] == '\\') {
            printf("로그는 경로 없이 파일 이름만 입력하세요.\n");
            exit(1);
        }
    }
    for (i = 0; story_name[i] != '\0'; i++) {
        if (story_name[i] == '/' || story_name[i] == '\\') {
            printf("동화는 경로 없이 파일 이름만 입력하세요.\n");
            exit(1);
        }
    }
    if (log_name[0] == '\0' || story_name[0] == '\0' || strcmp(log_name, story_name) == 0) {
        printf("로그와 동화는 서로 다른 파일 이름을 입력하세요.\n");
        exit(1);
    }
    for (i = 0; i < 2; i++) {
        if (strcmp(log_name, reserved[i]) == 0 || strcmp(story_name, reserved[i]) == 0) {
            printf("프로그램이 사용하는 이름입니다: %s\n", reserved[i]);
            exit(1);
        }
    }

    CheckNewFile(log_name);
    CheckNewFile(story_name);
    log_file = log_name;
    story_file = story_name;
    fp = OpenFile(log_file, "w");
    CloseFile(fp);
    fp = OpenFile("story_work.txt", "w");
    WriteLine(fp, "숲속 고양이 빵가게 - 티노의 별빵 보물찾기\n\n");
    CloseFile(fp);
}

void Log(int action)
{
    FILE *fp;
    time_t now = time(NULL);
    char when[16];

    /* 수업의 sensorlog.c처럼 시각과 값을 덧붙인다. */
    strftime(when, sizeof(when), "%H:%M:%S", localtime(&now));
    fp = OpenFile(log_file, "a");
    if (fprintf(fp, "%s %d\n", when, action) < 0) {
        printf("행동 기록 실패\n");
        exit(1);
    }
    CloseFile(fp);
    printf("[기록] %s 행동=%d\n", when, action);

    /* 같은 행동에 해당하는 동화 문장도 순서대로 덧붙인다. */
    fp = OpenFile("story_work.txt", "a");
    switch (action) {
    case ENTER_EVENT:
        WriteLine(fp, "똑똑! 티노는 숲속 작은 빵가게의 문을 두드렸어요.\n");
        WriteLine(fp, "고양이 모카가 반갑게 맞아 주었어요. 반짝반짝 별빵을 함께 찾아 달라고 했지요.\n");
        break;
    case TABLE_EVENT:
        if (table_count == 0)
            WriteLine(fp, "살짝! 티노는 검은 식탁보를 들춰 보았어요. 어라? 별빵은 보이지 않았어요.\n");
        else
            WriteLine(fp, "한 번 더! 식탁보 아래를 다시 살펴보았지만, 별빵은 보이지 않았어요.\n");
        table_count++;
        break;
    case FOUND_EVENT:
        WriteLine(fp, "찾았다! 티노가 별빵을 빵 상자에 쏙 놓았어요.\n");
        WriteLine(fp, "모카가 활짝 웃었어요. 티노 덕분에 반짝반짝 별빵이 돌아왔답니다.\n");
        break;
    case FINISH_EVENT:
        WriteLine(fp, "오늘 별빵 찾기는 여기까지예요. 모카가 티노에게 다정하게 인사했어요.\n");
        WriteLine(fp, "함께 찾아줘서 고맙다며 다음에 또 놀러 오라고 했지요.\n");
        break;
    }
    CloseFile(fp);
}

void SaveStory(void)
{
    FILE *in;
    FILE *out;
    char line[256];

    /* 수업의 줄 단위 입출력처럼 작업 동화를 읽어 완성 파일로 저장한다. */
    CheckNewFile(story_file);
    in = OpenFile("story_work.txt", "r");
    out = OpenFile(story_file, "w");
    while (fgets(line, sizeof(line), in) != NULL)
        WriteLine(out, line);
    if (feof(in) == 0) {
        printf("작업 동화를 읽는 중 오류가 발생했습니다.\n");
        exit(1);
    }
    CloseFile(in);
    CloseFile(out);
    printf("완성 동화 저장: %s\n", story_file);
}

void Show(int state, int table_checked, int star_found,
          const char *face, const char *text)
{
    FILE *fp = OpenFile("state.txt", "w");
    revision++;
    /* 화면은 이 8줄을 읽는다. 마지막 END가 없으면 다음에 다시 읽는다. */
    if (fprintf(fp, "%d\n%d\n%s\n%s\n%d\n%d\n",
                revision, state, face, text, table_checked, star_found) < 0) {
        printf("화면 정보 저장 실패\n");
        exit(1);
    }
    if (state == SUCCESS || state == FINISH) {
        WriteLine(fp, story_file);
        WriteLine(fp, "\n");
    } else {
        WriteLine(fp, "\n");
    }
    WriteLine(fp, "END\n");
    CloseFile(fp);
    printf("[모카/%s] %s\n", face, text);
}
