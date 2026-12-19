#include "20221787.h"

pid_t run_cat(int pfd[2], const char* path)
{
    pid_t pid = fork();

    if (pid < 0) {
        perror("fork");
        exit(1);
    }

    if (pid == 0) {
        // Child: stdout -> write end of the pipe
        if (dup2(pfd[WRITE_END], STDOUT_FILENO) < 0) {
            perror("dup2");
            exit(1);
        }
        close(pfd[READ_END]);
        close(pfd[WRITE_END]);

        execlp("cat", "cat", path, (char*)NULL);
        // Reached only when exec fails
        perror("execlp cat");
        exit(127);
    }

    return pid;
}

pid_t run_wc(int pfd[2], const char* option)
{
    pid_t pid = fork();

    if (pid < 0) {
        perror("fork");
        exit(1);
    }

    if (pid == 0) {
        // Child: stdin <- read end of the pipe
        if (dup2(pfd[READ_END], STDIN_FILENO) < 0) {
            perror("dup2");
            exit(1);
        }
        // Close the write end too, otherwise wc never sees EOF
        close(pfd[READ_END]);
        close(pfd[WRITE_END]);

        execlp("wc", "wc", option, (char*)NULL);
        perror("execlp wc");
        exit(127);
    }

    return pid;
}

void wait_and_report(const char* name, pid_t pid)
{
    int status;

    if (waitpid(pid, &status, 0) < 0) {
        perror("waitpid");
        return;
    }

    if (WIFEXITED(status))
        printf("PID of %s: %d, exit code: %d\n", name, pid, WEXITSTATUS(status));
    else if (WIFSIGNALED(status))
        printf("PID of %s: %d, killed by signal %d\n", name, pid, WTERMSIG(status));
}

int main(int argc, char* argv[])
{
    int pfd[2];
    pid_t cat_pid, wc_pid;

    if (argc != 3) {
        fprintf(stderr, "Usage: %s <text file> <wc option>\n", argv[0]);
        fprintf(stderr, "  e.g. %s input.txt -l\n", argv[0]);
        return 1;
    }

    if (pipe(pfd) < 0) {
        perror("pipe");
        return 1;
    }

    // Flush before fork so buffered output is not printed twice
    fflush(stdout);

    cat_pid = run_cat(pfd, argv[1]);
    wc_pid = run_wc(pfd, argv[2]);

    // Parent does not use the pipe; close both ends so wc gets EOF
    close(pfd[READ_END]);
    close(pfd[WRITE_END]);

    // Same order as the example output: wc first, then cat
    wait_and_report("wc", wc_pid);
    wait_and_report("cat", cat_pid);

    return 0;
}
