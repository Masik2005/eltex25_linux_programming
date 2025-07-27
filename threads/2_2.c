/*
Написать мультипоточную программу, каждый поток которой
инкрементирует одну и туже переменную. иллюстрация гонки данных.
*/

#include <stdio.h>
#include <pthread.h>
#include <unistd.h>

#define thread_c 5
#define incr_per_thread 10000000

unsigned long counter = 0;

void* i_counter(void *arg){
    for (int i = 0; i < incr_per_thread; i++){
        counter++;
    }
    return NULL;
}

int main(){
    pthread_t threads[thread_c];
    printf("ждём %d\n",thread_c*incr_per_thread);
    for (int i = 0;i < thread_c;i++){
        pthread_create(&threads[i],NULL,i_counter,NULL);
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
    return 0;
}

