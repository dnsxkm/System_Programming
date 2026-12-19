#ifndef _20221787_H_
#define _20221787_H_

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

// Ends of the pipe returned by pipe()
#define READ_END  0
#define WRITE_END 1

// Fork a child that runs "cat <path>" with its stdout connected to the pipe
pid_t run_cat(int pfd[2], const char* path);

// Fork a child that runs "wc <option>" with its stdin connected to the pipe
pid_t run_wc(int pfd[2], const char* option);

// Wait for the child, then print its PID and exit code
void wait_and_report(const char* name, pid_t pid);

#endif
