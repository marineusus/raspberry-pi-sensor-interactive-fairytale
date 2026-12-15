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
static int keep_end = 0;

static void DisplayError(int status)
{
    if (WIFEXITED(status) && WEXITSTATUS(status) == 0) return;
    if (WIFEXITED(status))
        fprintf(stderr, "fbi 종료 코드: %d\n", WEXITSTATUS(status));
    else if (WIFSIGNALED(status))
        fprintf(stderr, "fbi 종료 신호: %d\n", WTERMSIG(status));
    fprintf(stderr, "LCD 출력이 종료되었습니다. 위 내용을 확인하세요.\n");
    exit(1);
}

/* 장면을 교체하기 전에 기존 fbi를 종료한다. (실습에서 수정한 방식 유지) */
static void StopPicture(void)
{
    system("pkill -TERM -x fbi");
    delay(200);
    system("pkill -KILL -x fbi");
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

/* 정상 엔딩에서는 마지막 그림을 남기고 C 프로그램만 종료한다. */
static void CleanupDisplay(void)
{
    if (!keep_end) StopPicture();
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
        if (keep_end) {
            int null_fd;
            /* 마지막 그림은 별도 세션에서 유지한다. */
            if (setsid() < 0) { perror("LCD 세션"); _exit(1); }
            null_fd = open("/dev/null", O_RDWR);
            if (null_fd < 0) { perror("LCD 입력"); _exit(1); }
            if (dup2(null_fd, STDIN_FILENO) < 0 ||
                dup2(null_fd, STDOUT_FILENO) < 0) _exit(1);
            if (null_fd > STDERR_FILENO) close(null_fd);
        } else {
            /* 진행 중에는 C 프로그램이 끝나면 뷰어도 종료한다. */
            if (prctl(PR_SET_PDEATHSIG, SIGTERM) < 0 || getppid() != parent)
                _exit(1);
        }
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
    atexit(CleanupDisplay);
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
    delay(5000);
    keep_end = 1;
    Picture(star_found ? "end_success" : "end_finish");
    printf("끝 화면을 표시했습니다. 동화 저장을 마치고 체험을 종료합니다.\n");
    /* main으로 돌아가 C 프로그램을 종료한다. 마지막 그림만 유지한다.
     * 다음 실행의 첫 Picture()에서 기존 뷰어를 종료하고 시작 그림으로 바꾼다. */
}
