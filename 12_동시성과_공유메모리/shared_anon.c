// fork 후: 일반 변수는 COW로 갈라지고, MAP_SHARED 익명 매핑은 함께 보인다
#include <stdio.h>
#include <sys/mman.h>
#include <sys/wait.h>
#include <unistd.h>

int main(void)
{
    int normal = 1;
    int *shared = mmap(NULL, sizeof(int), PROT_READ | PROT_WRITE,
                       MAP_SHARED | MAP_ANONYMOUS, -1, 0);
    if (shared == MAP_FAILED) { perror("mmap"); return 1; }
    *shared = 1;

    if (fork() == 0) {
        normal = 100;
        *shared = 100;
        _exit(0);
    }
    wait(NULL);
    printf("normal = %d, shared = %d\n", normal, *shared);
    munmap(shared, sizeof(int));
    return 0;
}
