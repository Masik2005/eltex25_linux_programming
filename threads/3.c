/*
Магазин. есть массив int, каждый элемент - это комната с каким-то числом
абстрактного товара. Есть покупатель с нуждой в этом товаре. покупатель
через определенную задержку из рандомной комнаты берет весь товар, и
отнимает его количество из нужды. когда его потребности удволетворены -
он прекращает работу. Есть работник магазина, который тоже через
определенную задержку пополняет запасы товара в комнате.
*/

#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
#include <time.h>

#define ROOMS 5
#define DELAY 1

int rooms[ROOMS]; 
int need = 25; //потребность покупателя
pthread_mutex_t room_locks[ROOMS];
pthread_mutex_t need_lock = PTHREAD_MUTEX_INITIALIZER;

void* customer(void* arg) { //покупатель
    while (1) {
        pthread_mutex_lock(&need_lock);
        if (need <= 0) {
            pthread_mutex_unlock(&need_lock);
            break;
        }
        pthread_mutex_unlock(&need_lock);
        
        int room = rand() % ROOMS; //рандомная комната
        pthread_mutex_lock(&room_locks[room]);
        
        if (rooms[room] > 0) {
            pthread_mutex_lock(&need_lock);
            int taken = rooms[room];
            if (taken > need) taken = need;
            need -= taken;
            rooms[room] -= taken;
            pthread_mutex_unlock(&need_lock);
            
            printf("Покупатель взял %d из комнаты %d (осталось потребность: %d)\n", 
                   taken, room, need);
        }
        
        pthread_mutex_unlock(&room_locks[room]);
        sleep(DELAY);
    }
    printf("Покупатель завершил покупки\n");
    return NULL;
}

void* worker(void* arg) { //продавец
    while (1) {
        pthread_mutex_lock(&need_lock);
        if (need <= 0) {
            pthread_mutex_unlock(&need_lock);
            break;
        }
        pthread_mutex_unlock(&need_lock);
        
        int room = rand() % ROOMS;
        pthread_mutex_lock(&room_locks[room]);
        
        int add = 1 + rand() % 5;
        rooms[room] += add;
        printf("Работник добавил %d в комнату %d (теперь там: %d)\n", 
               add, room, rooms[room]);
        
        pthread_mutex_unlock(&room_locks[room]);
        sleep(DELAY);
    }
    printf("Работник завершил работу\n");
    return NULL;
}

int main() {
    srand(time(NULL));
    
    for (int i = 0; i < ROOMS; i++) {
        rooms[i] = 3;  // Начальное количество товара
        pthread_mutex_init(&room_locks[i], NULL);
    }
    
    pthread_t cust_thread, work_thread;
    pthread_create(&cust_thread, NULL, customer, NULL);
    pthread_create(&work_thread, NULL, worker, NULL);
    
    pthread_join(cust_thread, NULL);
    pthread_join(work_thread, NULL);
    
    for (int i = 0; i < ROOMS; i++) {
        pthread_mutex_destroy(&room_locks[i]);
    }
    
    printf("Все потребности удовлетворены!\n");
    return 0;
}   