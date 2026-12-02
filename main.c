#include <pthread.h>
#include <stdio.h>
#include "ringbuf.h"

#define TOTAL 100

static pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;

static void *producer(void *arg)
{
    RingBuf *queue = arg;

    for (int value = 1; value <= TOTAL; ) {
        pthread_mutex_lock(&mutex);

        bool ok = ringbuf_push(queue, value);

        pthread_mutex_unlock(&mutex);

        // 满了就重试；写入成功才生成下一个数
        if (ok) {
            value++;
        }
    }

    return NULL;
}

static void *consumer(void *arg)
{
    RingBuf *queue = arg;

    for (int received = 0; received < TOTAL; ) {
        int value;

        pthread_mutex_lock(&mutex);

        bool ok = ringbuf_pop(queue, &value);

        pthread_mutex_unlock(&mutex);

        // 空了就重试；取出成功才处理
        if (ok) {
            printf("消费：%d\n", value);
            received++;
        }
    }

    return NULL;
}

int main(void)
{
    RingBuf queue = {0};
    pthread_t producer_thread;
    pthread_t consumer_thread;

    int err = pthread_create(
        &producer_thread, NULL, producer, &queue);
    if (err != 0) {
        fprintf(stderr, "创建生产者失败：%d\n", err);
        return 1;
    }

    err = pthread_create(
        &consumer_thread, NULL, consumer, &queue);
    if (err != 0) {
        fprintf(stderr, "创建消费者失败：%d\n", err);
        // 结束整个程序，避免生产者在队列满后一直重试
        return 1;
    }

    pthread_join(producer_thread, NULL);
    pthread_join(consumer_thread, NULL);

    pthread_mutex_destroy(&mutex);
    return 0;
}