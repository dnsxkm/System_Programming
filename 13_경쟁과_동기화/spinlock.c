// 슬라이드 3~7의 잘못된 acquire_lock과 CAS로 고친 버전 비교
#include <pthread.h>
#include <sched.h>
#include <stdatomic.h>
#include <stdio.h>

#define N 2000000
static volatile int bad_locked;
static atomic_int good_locked;
static volatile long bad_cnt, good_cnt;

// 검사와 대입 사이에 다른 스레드가 끼어들 수 있다
static void bad_acquire(void)
{
    for (;;) {
        if (bad_locked == 0) { bad_locked = 1; return; }
        sched_yield();
    }
}

// compare-and-swap: "0이면 1로"가 한 동작
static void good_acquire(void)
{
    int expected = 0;
    while (!atomic_compare_exchange_strong(&good_locked, &expected, 1)) {
        expected = 0;
        sched_yield();
    }
}

static void *run(void *arg)
{
    for (int i = 0; i < N; i++) { bad_acquire();  bad_cnt++;  bad_locked = 0; }
    for (int i = 0; i < N; i++) { good_acquire(); good_cnt++; atomic_store(&good_locked, 0); }
    return arg;
}

int main(void)
{
    pthread_t t[2];
    for (int i = 0; i < 2; i++) pthread_create(&t[i], NULL, run, NULL);
    for (int i = 0; i < 2; i++) pthread_join(t[i], NULL);
    printf("expected %d\nbad lock : %ld\nCAS lock : %ld\n", 2 * N, bad_cnt, good_cnt);
    return 0;
}
