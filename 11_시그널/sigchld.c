// 백그라운드 자식을 SIGCHLD 핸들러에서 거두기 (좀비 방지)
#include <errno.h>
#include <signal.h>
#include <stdio.h>
#include <sys/wait.h>
#include <unistd.h>

#define N 5
static volatile sig_atomic_t reaped = 0;
static volatile sig_atomic_t handler_calls = 0;

static void on_chld(int sig)
{
    int saved = errno;
    (void)sig;
    handler_calls++;
    // 시그널은 쌓이지 않으므로 if가 아니라 while로 끝난 자식을 모두 거둔다
    while (waitpid(-1, NULL, WNOHANG) > 0)
        reaped++;
    errno = saved;
}

int main(void)
{
    sigset_t mask, old;
    struct sigaction sa = { .sa_handler = on_chld, .sa_flags = SA_RESTART };

    sigaction(SIGCHLD, &sa, NULL);
    sigemptyset(&mask);
    sigaddset(&mask, SIGCHLD);
    sigprocmask(SIG_BLOCK, &mask, &old);

    for (int i = 0; i < N; i++)
        if (fork() == 0)
            _exit(0);
    usleep(200000);                // 막아 둔 동안 자식 5개가 모두 끝남

    while (reaped < N)
        sigsuspend(&old);          // 마스크를 풀고 기다리기를 원자적으로
    sigprocmask(SIG_SETMASK, &old, NULL);

    printf("children = %d, reaped = %d, handler calls = %d\n",
           N, (int)reaped, (int)handler_calls);
    return 0;
}
