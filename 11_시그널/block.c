// 막힌 시그널은 대기(pending)했다가 풀 때 전달된다. 같은 시그널은 쌓이지 않는다.
#include <signal.h>
#include <stdio.h>
#include <unistd.h>

static volatile sig_atomic_t count = 0;
static void on_usr1(int sig) { (void)sig; count++; }

int main(void)
{
    sigset_t mask, oldmask, pending;
    struct sigaction sa = { .sa_handler = on_usr1 };

    sigaction(SIGUSR1, &sa, NULL);

    sigemptyset(&mask);
    sigaddset(&mask, SIGUSR1);
    sigprocmask(SIG_BLOCK, &mask, &oldmask);

    for (int i = 0; i < 5; i++)
        kill(getpid(), SIGUSR1);

    sigpending(&pending);
    printf("blocked : count = %d, pending = %d\n",
           (int)count, sigismember(&pending, SIGUSR1));

    sigprocmask(SIG_SETMASK, &oldmask, NULL);   // 여기서 핸들러 실행
    printf("unblocked: count = %d (5번 보냄)\n", (int)count);
    return 0;
}
