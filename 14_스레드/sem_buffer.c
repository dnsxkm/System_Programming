// 세마포어 2개 + 뮤텍스로 생산자-소비자 (크기 4 버퍼)
#include <pthread.h>
#include <semaphore.h>
#include <stdio.h>

#define SIZE 4
#define ITEMS 1000
static int buf[SIZE], in, out;
static sem_t empty, full;                  // 빈 칸 수, 찬 칸 수
static pthread_mutex_t lock = PTHREAD_MUTEX_INITIALIZER;

static void *producer(void *arg)
{
    for (int i = 1; i <= ITEMS; i++) {
        sem_wait(&empty);                  // P: 빈 칸이 없으면 대기
        pthread_mutex_lock(&lock);
        buf[in] = i;
        in = (in + 1) % SIZE;
        pthread_mutex_unlock(&lock);
        sem_post(&full);                   // V
    }
    return arg;
}

static void *consumer(void *arg)
{
    long sum = 0;
    for (int i = 0; i < ITEMS; i++) {
        sem_wait(&full);
        pthread_mutex_lock(&lock);
        sum += buf[out];
        out = (out + 1) % SIZE;
        pthread_mutex_unlock(&lock);
        sem_post(&empty);
    }
    (void)arg;
    return (void *)sum;
}

int main(void)
{
    pthread_t p, c;
    void *sum;

    sem_init(&empty, 0, SIZE);
    sem_init(&full, 0, 0);
    pthread_create(&p, NULL, producer, NULL);
    pthread_create(&c, NULL, consumer, NULL);
    pthread_join(p, NULL);
    pthread_join(c, &sum);
    printf("sum = %ld (expected %d)\n", (long)sum, ITEMS * (ITEMS + 1) / 2);
    sem_destroy(&empty);
    sem_destroy(&full);
    return 0;
}
