// 이름 있는 공유 메모리: shm_open -> ftruncate -> mmap. fork 관계가 아니어도 된다
//   ./shm_named write "hello"   다른 프로세스에서  ./shm_named read   정리는 ./shm_named rm
#include <fcntl.h>
#include <stdio.h>
#include <string.h>
#include <sys/mman.h>
#include <unistd.h>

#define NAME "/shm_example"
#define SIZE 4096

int main(int argc, char *argv[])
{
    int fd;
    char *p;

    if (argc < 2) { fprintf(stderr, "usage: %s write <msg> | read | rm\n", argv[0]); return 1; }
    if (strcmp(argv[1], "rm") == 0) return shm_unlink(NAME) < 0;

    fd = shm_open(NAME, O_CREAT | O_RDWR, 0600);
    if (fd < 0 || ftruncate(fd, SIZE) < 0) { perror("shm"); return 1; }
    p = mmap(NULL, SIZE, PROT_READ | PROT_WRITE, MAP_SHARED, fd, 0);
    if (p == MAP_FAILED) { perror("mmap"); return 1; }
    close(fd);                     // 매핑은 fd를 닫아도 남는다

    if (strcmp(argv[1], "write") == 0 && argc > 2)
        snprintf(p, SIZE, "%s", argv[2]);
    else
        printf("pid %d read: %s\n", (int)getpid(), p);
    munmap(p, SIZE);
    return 0;
}
