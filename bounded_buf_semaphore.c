#include <pthread.h>
#include <semaphore.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#define buf_size  5
#define NUM_ITEMS 10

int buffer[buf_size];
int in  = 0;
int out = 0;

sem_t mylock;
sem_t full;
sem_t empty;

void *producer(void *arg) {
    int item;
    for (int i = 0; i < NUM_ITEMS; i++) {
        item = rand() % 100;
        sem_wait(&empty);
        sem_wait(&mylock);
        buffer[in] = item;
        printf("Producer: produced item %d at buffer[%d]\n", item, in);
        in = (in + 1) % buf_size;
        sem_post(&mylock);
        sem_post(&full);
    }
    return NULL;
}

void *consumer(void *arg) {
    int item;
    for (int i = 0; i < NUM_ITEMS; i++) {
        sem_wait(&full);
        sem_wait(&mylock);
        item = buffer[out];
        printf("Consumer: consumed item %d from buffer[%d]\n", item, out);
        out = (out + 1) % buf_size;
        sem_post(&mylock);
        sem_post(&empty);
    }
    return NULL;
}

int main(void) {
    sem_init(&mylock, 0, 1);
    sem_init(&full,   0, 0);
    sem_init(&empty,  0, buf_size);

    pthread_t prod_t, cons_t;
    pthread_create(&prod_t, NULL, producer, NULL);
    pthread_create(&cons_t, NULL, consumer, NULL);
    pthread_join(prod_t, NULL);
    pthread_join(cons_t, NULL);

    printf("\nDone. Buffer size: %d, Items handled: %d\n", buf_size, NUM_ITEMS);

    sem_destroy(&mylock);
    sem_destroy(&full);
    sem_destroy(&empty);
    return 0;
}
