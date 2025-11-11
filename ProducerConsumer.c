#include<stdio.h>
#include<unistd.h>
#include<pthread.h>
#include<semaphore.h>

#define SIZE 5

int buffer[SIZE];
int in=0, out=0;
pthread_mutex_t mutex;
sem_t empty,full;

void *producer(void *arg){
     int item;
     for (int i=0;i<10;i++){
        item=i+1;
        sem_wait(&empty);
        pthread_mutex_lock(&mutex);
        buffer[in]=item;
        printf("Producer produced : %d\n",item);
        in=(in+1)%SIZE;
        pthread_mutex_unlock(&mutex);
        sem_post(&full);
        sleep(1);
    }
    return NULL;
}

void *consumer(void *arg){
      int item;
      for (int i=0;i<10;i++){
         item=i+1;
         sem_wait(&full);
         pthread_mutex_lock(&mutex);
         buffer[out]=item;
         printf("Consumer consumed: %d\n",item);
         out=(out+1)%SIZE;
         pthread_mutex_unlock(&mutex);
         sem_post(&empty);
         sleep(2);
      }
      return NULL;
}

int main(){
     pthread_t prod , con;
     
     pthread_mutex_init(&mutex,NULL);
     sem_init(&full,0,0);
     sem_init(&empty,0,SIZE);
     
     pthread_create(&prod,NULL,producer,NULL);
     pthread_create(&con,NULL,consumer,NULL);
     pthread_join(prod,NULL);
     pthread_join(con,NULL);
     
     pthread_mutex_destroy(&mutex);
     sem_destroy(&empty);
     sem_destroy(&full);
     return 0;
}
