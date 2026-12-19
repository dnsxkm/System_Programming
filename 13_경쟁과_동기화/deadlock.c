// 락 순서가 엇갈리면 교착 상태. 순서를 통일하면 해결 (./deadlock, ./deadlock ordered)
#include <errno.h>
#include <pthread.h>
#include <stdio.h>
#include <time.h>
#include <unistd.h>

static pthread_mutex_t A = PTHREAD_MUTEX_INITIALIZER;
static pthread_mutex_t B = PTHREAD_MUTEX_INITIALIZER;
static int ordered;

static void work(const char *name, pthread_mutex_t *first, pthread_mutex_t *second)
{
    struct timespec ts;

    pthread_mutex_lock(first);
    usleep(100000);                // 상대가 첫 번째 락을 잡을 시간
    clock_gettime(CLOCK_REALTIME, &ts);
    ts.tv_sec += 1;
    // 실습이 영원히 멈추지 않도록 1초만 기다린다 (보통의 lock이면 계속 멈춤)
    if (pthread_mutex_timedlock(second, &ts) == ETIMEDOUT) {
        printf("%s: 두 번째 락을 못 얻음 (deadlock)\n", name);
    } else {
        printf("%s: done\n", name);
        pthread_mutex_unlock(second);
    }
    pthread_mutex_unlock(first);
}

static void *t1(void *a) { work("T1", &A, &B); return a; }
static void *t2(void *a)
{
    if (ordered) work("T2", &A, &B);   // T1과 같은 순서
    else         work("T2", &B, &A);   // 반대 순서
    return a;
}

int main(int argc, char *argv[])
{
    pthread_t x, y;
    (void)argv;
    ordered = argc > 1;
    pthread_create(&x, NULL, t1, NULL);
    pthread_create(&y, NULL, t2, NULL);
    pthread_join(x, NULL);
    pthread_join(y, NULL);
    return 0;
}
