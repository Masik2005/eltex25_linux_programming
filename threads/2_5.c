/*
Написать мультипоточную программу, каждый поток которой
инкрементирует локальную переменную, а потом через pthread_rwlock
складывает ее с глобальной суммой
*/


#include <stdio.h>
#include <pthread.h>

#define THREADS 5
#define ITERS 100000

long global_sum = 0;
pthread_rwlock_t rwlock = PTHREAD_RWLOCK_INITIALIZER;

void* thread_func(void* arg) {
    long local = 0;
    
    for (int i = 0; i < ITERS; i++) {
        local++;
        
        if (i % 1000 == 0) {
            pthread_rwlock_wrlock(&rwlock);
            global_sum += local;
            local = 0;
            pthread_rwlock_unlock(&rwlock);
        }
    }
    
    pthread_rwlock_wrlock(&rwlock);
    global_sum += local;
    pthread_rwlock_unlock(&rwlock);
    
    return NULL;
}

int main() {
    pthread_t tid[THREADS];
    
    for (int i = 0; i < THREADS; i++) {
        pthread_create(&tid[i], NULL, thread_func, NULL);
    }
    
    for (int i = 0; i < THREADS; i++) {
        pthread_join(tid[i], NULL);
    }
    
    pthread_rwlock_destroy(&rwlock);
    
    printf("Global sum: %ld (expected %ld)\n", 
           global_sum, (long)THREADS * ITERS);
    
    return 0;
}