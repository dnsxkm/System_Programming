// 스레드는 전역·힙을 공유하고 스택은 따로 갖는다. join으로 반환값을 받는다
#include <pthread.h>
#include <stdio.h>

static int global = 0;

static void *worker(void *arg)
{
    long id = (long)arg;
    int local = (int)id;           // 스레드마다 자기 스택

    if (id == 1) global = 42;      // 다른 스레드에도 보임
    return (void *)(long)(local * 10);
}

int main(void)
{
    pthread_t t[3];
    void *ret;

    for (long i = 0; i < 3; i++)
        pthread_create(&t[i], NULL, worker, (void *)i);
    for (int i = 0; i < 3; i++) {
        pthread_join(t[i], &ret);
        printf("thread %d returned %ld\n", i, (long)ret);
    }
    printf("global = %d\n", global);
    return 0;
}
