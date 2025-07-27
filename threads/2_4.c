/*
Написать мультипоточную программу, каждый поток которой
инкрементирует одну и туже переменную, но с pthread_spin_lock
*/

#include <stdio.h>
#include <pthread.h>

#define THREADS 5
#define ITERATIONS 1000000

int counter = 0;
pthread_spinlock_t spinlock;  

void* increment(void* arg) {
    for (int i = 0; i < ITERATIONS; i++) {
        pthread_spin_lock(&spinlock);  
        counter++;                     
        pthread_spin_unlock(&spinlock);  
    }
    return NULL;
}

int main() {
    pthread_t threads[THREADS];

    pthread_spin_init(&spinlock, PTHREAD_PROCESS_PRIVATE);

    for (int i = 0; i < THREADS; i++) {
        pthread_create(&threads[i], NULL, increment, NULL);
    }

    for (int i = 0; i < THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    pthread_spin_destroy(&spinlock);

    printf("Counter: %d (expected %d)\n", counter, THREADS * ITERATIONS);
    return 0;

}