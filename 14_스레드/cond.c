// 조건 변수: while로 조건을 다시 확인하며 기다린다 (슬라이드 22~25)
#include <pthread.h>
#include <stdbool.h>
#include <stdio.h>
#include <unistd.h>

static pthread_mutex_t lock = PTHREAD_MUTEX_INITIALIZER;
static pthread_cond_t cond = PTHREAD_COND_INITIALIZER;
static bool done = false;

static void *block_until_done(void *arg)
{
    int wakeups = 0;

    pthread_mutex_lock(&lock);
    while (!done) {
        pthread_cond_wait(&cond, &lock);   // 락을 풀고 잠들고, 깨면 다시 잠근다
        wakeups++;
        printf("woken %d, done = %d\n", wakeups, done);
    }
    pthread_mutex_unlock(&lock);
    return arg;
}

int main(void)
{
    pthread_t t;

    pthread_create(&t, NULL, block_until_done, NULL);
    usleep(100000);
    pthread_cond_signal(&cond);            // 조건은 아직 거짓: 깨도 다시 잠들어야 한다
    usleep(100000);

    pthread_mutex_lock(&lock);
    done = true;
    pthread_mutex_unlock(&lock);
    pthread_cond_signal(&cond);

    pthread_join(t, NULL);
    printf("finished\n");
    return 0;
}
