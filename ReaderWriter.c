#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>

pthread_mutex_t mutex;
sem_t rw_mutex;
int readcount = 0;
int data = 0;

void *reader(void *arg) {
    int id = *(int *)arg;
    sleep(1); // let writers also start, simulating concurrency

    pthread_mutex_lock(&mutex);
    readcount++;
    if (readcount == 1)
        sem_wait(&rw_mutex); // first reader locks writers
    pthread_mutex_unlock(&mutex);

    printf("\nReader %d is READING data: %d", id, data);
    sleep(1);

    pthread_mutex_lock(&mutex);
    readcount--;
    if (readcount == 0)
        sem_post(&rw_mutex); // last reader unlocks writers
    pthread_mutex_unlock(&mutex);

    printf("\nReader %d has LEFT.\n", id);
    return NULL;
}

void *writer(void *arg) {
    int id = *(int *)arg;
    sleep(1);

    sem_wait(&rw_mutex);
    data++;
    printf("\nWriter %d is WRITING data: %d", id, data);
    sleep(1);
    sem_post(&rw_mutex);

    printf("\nWriter %d has LEFT.\n", id);
    return NULL;
}

int main() {
    int nread, nwrite;
    printf("Enter number of readers: ");
    scanf("%d", &nread);
    printf("Enter number of writers: ");
    scanf("%d", &nwrite);

    pthread_t readers[nread], writers[nwrite];
    int rid[nread], wid[nwrite];

    pthread_mutex_init(&mutex, NULL);
    sem_init(&rw_mutex, 0, 1);

    
    for (int i = 0; i < nwrite; i++) {
        wid[i] = i + 1;
        pthread_create(&writers[i], NULL, writer, &wid[i]);
    }
    for (int i = 0; i < nread; i++) {
        rid[i] = i + 1;
        pthread_create(&readers[i], NULL, reader, &rid[i]);
    }

    for (int i = 0; i < nwrite; i++)
        pthread_join(writers[i], NULL);
    for (int i = 0; i < nread; i++)
        pthread_join(readers[i], NULL);

    pthread_mutex_destroy(&mutex);
    sem_destroy(&rw_mutex);
    return 0;
}
