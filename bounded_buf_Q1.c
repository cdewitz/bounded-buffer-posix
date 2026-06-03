#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>
#include <stdio.h>
#include <signal.h>
#include <string.h>

#define buf_size 64

sem_t mylock;

unsigned char buf[buf_size];
unsigned int content;
unsigned int in;
unsigned int out;

void myexit(){
  printf("Exit the World!\n");
  pthread_exit(0);
}

void* producer( void* arg)
{
    signal(SIGUSR1,myexit);

    while(1) {
        sem_wait(&mylock);
        //printf("producer in the critical section..\n");
/**Add your code here **/
        printf("producer out the critical section..%u,%u\n",in,out);
        sem_post(&mylock);
    }
}


void* consumer( void* arg)
{
    signal(SIGUSR1,myexit);

    while(1) {
        sem_wait(&mylock);
        //printf("  consumer in critical.\n");
/** Add your code here **/
        printf("  consumer out critical.%u,%u\n",in, out);
        sem_post(&mylock);
    }
}

int main()
{
    char myinput[32];
    memset(myinput, 0, sizeof(myinput));
    content = 0;
    in = 0;
    out = 0;
    sem_init(&mylock, 0, 1);
    pthread_t t1,t2;
    pthread_create(&t1,NULL,producer,NULL);
    sleep(1);
    pthread_create(&t2,NULL,consumer,NULL);

    scanf("%s", myinput);
    if (myinput != NULL) {
        pthread_kill(t1, SIGUSR1);
        pthread_kill(t2, SIGUSR1);
    }
    pthread_join(t1,NULL);
    pthread_join(t2,NULL);
    sem_destroy(&mylock);
    return 0;
}
