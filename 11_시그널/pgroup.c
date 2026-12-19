// 프로세스 그룹 전체에 시그널 보내기: kill(-pgid, sig)
#include <signal.h>
#include <stdio.h>
#include <sys/wait.h>
#include <unistd.h>

int main(void)
{
    pid_t leader = 0;

    for (int i = 0; i < 2; i++) {
        pid_t pid = fork();
        if (pid == 0) {
            for (;;) pause();
        }
        if (i == 0) leader = pid;
        setpgid(pid, leader);      // 두 자식을 새 그룹으로 묶음
    }

    printf("parent in child group? %s\n", getpgrp() == leader ? "yes" : "no");
    fflush(stdout);
    kill(-leader, SIGINT);         // 터미널의 Ctrl-C가 하는 일

    for (int i = 0; i < 2; i++) {
        int status;
        wait(&status);
        if (WIFSIGNALED(status))
            printf("child killed by signal %d\n", WTERMSIG(status));
    }
    printf("parent still alive\n");
    return 0;
}
