#include <stdio.h>
#include <semaphore.h>
#include <pthread.h>
#include <unistd.h>

#define BUFFER_SIZE 3

int buffer[BUFFER_SIZE];
int in = 0;
int out = 0;

sem_t mutex;
sem_t producer, consumer;


void producer_thread(void* arg) {
    while (1) {
        sem_wait(&producer);
        sem_wait(&mutex); 
        
        buffer[in] = in;
        in = (in + 1) % BUFFER_SIZE;
        usleep(30000);

        sem_post(&mutex);
        sem_post(&consumer);
    }
}

void consumer_thread(void* arg) {
    while (1) {
        sem_wait(&consumer);
        sem_wait(&mutex);

        int item = buffer[out];
        printf("Consumed: %d\n", item);
        out = (out + 1) % BUFFER_SIZE;
        usleep(30000);

        sem_post(&mutex);
        sem_post(&producer);
    }
}

int main() {
    sem_init(&mutex, 0, 1);
    sem_init(&producer, 0, 10);
    sem_init(&consumer, 0, 0);

    pthread_t thread_producer, thread_consumer;
    pthread_create(&thread_producer, NULL, (void*)producer_thread, NULL);
    pthread_create(&thread_consumer, NULL, (void*)consumer_thread, NULL);
    pthread_join(thread_producer, NULL);
    pthread_join(thread_consumer, NULL);

    return 0;
}