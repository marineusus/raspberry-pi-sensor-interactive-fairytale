/* LCD 출력만 분리했다. 센서 판단과 동화 기록은 기존 C 코드가 담당한다.
 * Linux의 fork/exec로, 실습에서 확인한 fbi 명령을 실행한다. */
#define _POSIX_C_SOURCE 200809L
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <signal.h>
#include <unistd.h>
#include <errno.h>
#include <fcntl.h>
#include <sys/file.h>
#include <sys/wait.h>
#include <sys/prctl.h>
#include <wiringPi.h>
#include "common.h"

static char directory[4096];
static pid_t viewer = -1;
static int lock_fd = -1;

static void DisplayError(int status)
{
    if (WIFEXITED(status))
        fprintf(stderr, "fbi 종료 코드: %d\n", WEXITSTATUS(status));
    else if (WIFSIGNALED(status))
        fprintf(stderr, "fbi 종료 신호: %d\n", WTERMSIG(status));
    fprintf(stderr, "LCD 출력이 종료되었습니다. 위 내용을 확인하세요.\n");
    exit(1);
}

/* 이 프로그램이 띄운 fbi 하나만 종료한다. */
static void StopPicture(void)
{
    int i;
    if (viewer <= 0) return;
    kill(viewer, SIGTERM);
    for (i = 0; i < 20; i++) {
        if (waitpid(viewer, NULL, WNOHANG) == viewer) {
            viewer = -1;
            return;
        }
        delay(5);
    }
    kill(viewer, SIGKILL);
    while (waitpid(viewer, NULL, 0) < 0 && errno == EINTR) {}
    viewer = -1;
}

static void Picture(const char *name)
{
    char file[4160];
    int status;
    pid_t parent = getpid();
    snprintf(file, sizeof(file), "%s/lcd/%s.jpg", directory, name);
    StopPicture();
    viewer = fork();
    if (viewer < 0) { perror("LCD fork"); exit(1); }
    if (viewer == 0) {
        /* Ctrl+C 등으로 본 프로그램이 끝나면 fbi도 함께 종료한다. */
        if (prctl(PR_SET_PDEATHSIG, SIGTERM) < 0 || getppid() != parent)
            _exit(1);
        execl("/usr/bin/fbi", "fbi", "-T", "1", "-d", "/dev/fb0",
              "-a", "--noverbose", "--nointeractive", "--noonce", "-t", "3600",
              file, (char *)NULL);
        perror("LCD fbi 실행");
        _exit(1);
    }
    /* 빠른 시작 실패를 확인한다. 이미지 로딩 완료를 보장하는 검사는 아니다. */
    delay(100);
    if (waitpid(viewer, &status, WNOHANG) == viewer) {
        viewer = -1;
        DisplayError(status);
    }
}

void InitDisplay(void)
{
    const char *names[] = {"wait", "intro", "search", "sad", "search_again",
                          "success", "finish", "end_success", "end_finish"};
    char file[4160];
    int i;
    if (getcwd(directory, sizeof(directory)) == NULL) { perror("LCD 경로"); exit(1); }
    if (access("/usr/bin/fbi", X_OK) || access("/dev/fb0", W_OK)) {
        fprintf(stderr, "fbi와 LCD 접근 권한을 확인하세요. sudo로 실행하세요.\n");
        exit(1);
    }
    for (i = 0; i < 9; i++) {
        snprintf(file, sizeof(file), "%s/lcd/%s.jpg", directory, names[i]);
        if (access(file, R_OK)) { perror(file); exit(1); }
    }
    /* 두 LCD 프로그램이 동시에 화면을 바꾸지 않도록 한다. */
    lock_fd = open(".lcd.lock", O_CREAT | O_RDWR | O_CLOEXEC, 0600);
    if (lock_fd < 0 || flock(lock_fd, LOCK_EX | LOCK_NB) < 0) {
        fprintf(stderr, "LCD 프로그램이 이미 실행 중이거나 잠금 파일을 열 수 없습니다.\n");
        exit(1);
    }
    atexit(StopPicture);
}

void DisplayScene(int state, const char *face, const char *text)
{
    if (state == WAIT_KNOCK) Picture("wait");
    else if (state == INTRO) Picture("intro");
    else if (state == SUCCESS) Picture("success");
    else if (state == FINISH) Picture("finish");
    else if (strcmp(face, "sad") == 0) Picture("sad");
    else if (strstr(text, "어디에") != NULL) Picture("search_again");
    else Picture("search");
}

void CheckDisplay(void)
{
    int status;
    if (viewer > 0 && waitpid(viewer, &status, WNOHANG) == viewer) {
        viewer = -1;
        DisplayError(status);
    }
}

void FinishDisplay(int star_found)
{
    delay(7000);
    Picture(star_found ? "end_success" : "end_finish");
    printf("끝 화면을 표시합니다. 다음 체험 전 Ctrl+C를 누르고 새 이름으로 실행하세요.\n");
    fflush(stdout);
    /* 화면을 유지한다. 센서를 읽거나 state.txt를 다시 쓰지 않는다. */
    for (;;) {
        CheckDisplay();
        delay(100);
    }
}
