/*
Написать программу, порождающую 5 потоков, каждый из которых
должен вывести свой id.
*/

#include <stdio.h>
#include <pthread.h>


void* print_id(void* arg) {
    int id = *(int*)arg; 
    printf("Поток № %d ID = %lu\n", id, pthread_self());
    return NULL;
}

int main() {
    pthread_t threads[5];
    int ids[5] = {1, 2, 3, 4, 5}; 

    for (int i = 0; i < 5; i++) {
        pthread_create(&threads[i], NULL, print_id, &ids[i]);
    }

    for (int i = 0; i < 5; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}