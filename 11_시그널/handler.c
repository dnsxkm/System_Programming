// 핸들러 설치, 자기 자신에게 시그널 보내기, SIGKILL은 잡을 수 없음
#include <errno.h>
#include <signal.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>

static volatile sig_atomic_t count = 0;

static void on_int(int sig)
{
    (void)sig;
    count++;                       // 핸들러에서는 최소한의 일만 한다
}

int main(void)
{
    struct sigaction sa;

    memset(&sa, 0, sizeof(sa));
    sa.sa_handler = on_int;
    sigemptyset(&sa.sa_mask);
    sigaction(SIGINT, &sa, NULL);

    kill(getpid(), SIGINT);        // Ctrl-C를 누른 것과 같은 시그널
    kill(getpid(), SIGINT);
    printf("SIGINT handled %d times\n", (int)count);

    if (sigaction(SIGKILL, &sa, NULL) < 0)
        printf("SIGKILL: %s\n", strerror(errno));

    signal(SIGINT, SIG_IGN);       // 무시
    kill(getpid(), SIGINT);
    printf("ignored, count = %d\n", (int)count);
    return 0;
}
