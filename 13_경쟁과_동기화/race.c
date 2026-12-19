// 같은 카운터를 두 스레드가 증가: 동기화 없음 / atomic / mutex 비교
#include <pthread.h>
#include <stdatomic.h>
#include <stdio.h>
#include <time.h>

#define N 10000000
static volatile long plain;        // volatile은 원자성을 주지 않는다
static atomic_long atom;
static long guarded;
static pthread_mutex_t lock = PTHREAD_MUTEX_INITIALIZER;

static void *run_plain(void *a)  { for (int i = 0; i < N; i++) plain++; return a; }
static void *run_atomic(void *a) { for (int i = 0; i < N; i++) atomic_fetch_add(&atom, 1); return a; }
static void *run_mutex(void *a)
{
    for (int i = 0; i < N; i++) {
        pthread_mutex_lock(&lock);
        guarded++;                 // 임계 구역
        pthread_mutex_unlock(&lock);
    }
    return a;
}

static double run2(void *(*f)(void *))
{
    pthread_t t1, t2;
    struct timespec s, e;
    clock_gettime(CLOCK_MONOTONIC, &s);
    pthread_create(&t1, NULL, f, NULL);
    pthread_create(&t2, NULL, f, NULL);
    pthread_join(t1, NULL);
    pthread_join(t2, NULL);
    clock_gettime(CLOCK_MONOTONIC, &e);
    return (e.tv_sec - s.tv_sec) + (e.tv_nsec - s.tv_nsec) / 1e9;
}

int main(void)
{
    double t;
    printf("expected: %d\n", 2 * N);
    t = run2(run_plain);  printf("plain   : %ld (%.3fs)\n", plain, t);
    t = run2(run_atomic); printf("atomic  : %ld (%.3fs)\n", atomic_load(&atom), t);
    t = run2(run_mutex);  printf("mutex   : %ld (%.3fs)\n", guarded, t);
    return 0;
}
