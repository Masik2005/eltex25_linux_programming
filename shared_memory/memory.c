#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/ipc.h>
#include <sys/shm.h>
#include <sys/sem.h>
#include <sys/wait.h>

#define BUF_SIZE 256

union semun {
    int val;
    struct semid_ds *buf;
    unsigned short *array;
};

struct shared_data {
    char message[BUF_SIZE];
    int is_new;
};

int main() {
    // Создаем разделяемую память
    int shm_id = shmget(IPC_PRIVATE, sizeof(struct shared_data), IPC_CREAT | 0666);
    if (shm_id == -1) {
        perror("shmget");
        exit(1);
    }

    // Создаем семафор
    int sem_id = semget(IPC_PRIVATE, 1, IPC_CREAT | 0666);
    if (sem_id == -1) {
        perror("semget");
        exit(1);
    }
    
    // Инициализируем семафор
    union semun arg;
    arg.val = 1;
    semctl(sem_id, 0, SETVAL, arg);

    // Присоединяем разделяемую память
    struct shared_data *shm = shmat(shm_id, NULL, 0);
    shm->is_new = 0;

    pid_t pid = fork();

    if (pid > 0) { // Родитель
        while (1) {
            printf("Parent: ");
            fgets(shm->message, BUF_SIZE, stdin);

            // Блокируем семафор
            struct sembuf sb = {0, -1, 0};
            semop(sem_id, &sb, 1);

            shm->is_new = 1;

            // Разблокируем семафор
            sb.sem_op = 1;
            semop(sem_id, &sb, 1);

            if (strcmp(shm->message, "exit\n") == 0) break;

            // Ждем ответ
            while (1) {
                sb.sem_op = -1;
                semop(sem_id, &sb, 1);

                if (shm->is_new == 2) {
                    printf("Child: %s", shm->message);
                    shm->is_new = 0;
                    sb.sem_op = 1;
                    semop(sem_id, &sb, 1);
                    break;
                }

                sb.sem_op = 1;
                semop(sem_id, &sb, 1);
                sleep(1);
            }
        }

        wait(NULL);
        shmdt(shm);
        shmctl(shm_id, IPC_RMID, NULL);
        semctl(sem_id, 0, IPC_RMID);
    }
    else if (pid == 0) { // Ребенок
        while (1) {
            // Ждем сообщение
            struct sembuf sb = {0, -1, 0};
            semop(sem_id, &sb, 1);

            if (shm->is_new == 1) {
                printf("Parent: %s", shm->message);
                if (strcmp(shm->message, "exit\n") == 0) {
                    sb.sem_op = 1;
                    semop(sem_id, &sb, 1);
                    exit(0);
                }

                printf("Child: ");
                fgets(shm->message, BUF_SIZE, stdin);
                shm->is_new = 2;
            }

            sb.sem_op = 1;
            semop(sem_id, &sb, 1);
            sleep(1);
        }
    }
    else {
        perror("fork");
        shmdt(shm);
        shmctl(shm_id, IPC_RMID, NULL);
        semctl(sem_id, 0, IPC_RMID);
        exit(1);
    }

    return 0;
}