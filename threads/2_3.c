/*
Написать мультипоточную программу, каждый поток которой
инкрементирует одну и туже переменную, но с pthread_mutex
*/

#include <stdio.h>
#include <pthread.h>

#define thread_c 5

#define incr_per_thread 10000000

unsigned long counter = 0;

pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;

void* increment(void* arg){
    for (int i = 0; i < incr_per_thread; i ++){
        pthread_mutex_lock(&mutex);
        counter++;
        pthread_mutex_unlock(&mutex);

    }
}

int main(){

    pthread_t threads[thread_c];
    printf("ждём %d\n",thread_c*incr_per_thread);
    for (int i = 0;i < thread_c;i++){
        pthread_create(&threads[i],NULL,increment,NULL);
    }

    for (int i = 0; i < thread_c;i++){
        pthread_join(threads[i],NULL);
    }
   printf("result: %lu\n", counter);
   if (counter != (unsigned long)thread_c * incr_per_thread) {
        printf("Gonka dannih! Alarm!.\n");
        } else {
        printf("All operations is correct\n");
    }

    pthread_mutex_destroy(&mutex);

    return 0;

}
