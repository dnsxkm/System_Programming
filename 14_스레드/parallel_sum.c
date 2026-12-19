// 구간을 나눠 더하기: 스레드 수에 따른 시간 (공유 변수 없이 join에서 합침)
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define N 200000000L
static int *data;
typedef struct { long from, to, sum; } Job;

static void *work(void *arg)
{
    Job *j = arg;
    long s = 0;                            // 지역 변수에 모아 경쟁을 피한다
    for (long i = j->from; i < j->to; i++) s += data[i];
    j->sum = s;
    return NULL;
}

int main(void)
{
    data = malloc(N * sizeof(int));
    if (!data) return 1;
    for (long i = 0; i < N; i++) data[i] = i % 10;

    Job warm = { 0, N, 0 };
    work(&warm);                           // 첫 측정만 느려지지 않도록 한 번 미리 읽는다

    for (int n = 1; n <= 4; n *= 2) {
        pthread_t t[4];
        Job j[4];
        long sum = 0;
        struct timespec s, e;

        clock_gettime(CLOCK_MONOTONIC, &s);
        for (int i = 0; i < n; i++) {
            j[i] = (Job){ N / n * i, i == n - 1 ? N : N / n * (i + 1), 0 };
            pthread_create(&t[i], NULL, work, &j[i]);
        }
        for (int i = 0; i < n; i++) { pthread_join(t[i], NULL); sum += j[i].sum; }
        clock_gettime(CLOCK_MONOTONIC, &e);
        printf("%d thread(s): sum = %ld, %.3fs\n", n, sum,
               (e.tv_sec - s.tv_sec) + (e.tv_nsec - s.tv_nsec) / 1e9);
    }
    free(data);
    return 0;
}
