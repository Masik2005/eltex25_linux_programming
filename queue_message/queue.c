#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/ipc.h>
#include <sys/msg.h>
#include <sys/wait.h>

#define MAX_MSG_SIZE 256
#define MSG_TYPE_PARENT 1
#define MSG_TYPE_CHILD  2

struct message {
    long mtype;
    char mtext[MAX_MSG_SIZE];
};

int main() {
    key_t key = ftok(".", 'A');
    int msgid = msgget(key, IPC_CREAT | 0666);
    
    if (msgid == -1) {
        perror("msgget");
        exit(1);
    }

    pid_t pid = fork();

    if (pid > 0) { // Родительский процесс
        struct message msg;
        
        while (1) {
            // Родитель отправляет сообщение
            printf("Родитель > ");
            fgets(msg.mtext, MAX_MSG_SIZE, stdin);
            msg.mtype = MSG_TYPE_PARENT;
            
            if (msgsnd(msgid, &msg, strlen(msg.mtext)+1, 0) == -1) {
                perror("msgsnd");
            }
            
            if (strcmp(msg.mtext, "exit\n") == 0) break;

            // Родитель получает сообщение
            if (msgrcv(msgid, &msg, MAX_MSG_SIZE, MSG_TYPE_CHILD, 0) == -1) {
                perror("msgrcv");
            }
            
            printf("Ребенок: %s", msg.mtext);
            if (strcmp(msg.mtext, "exit\n") == 0) break;
        }
        
        wait(NULL);
        msgctl(msgid, IPC_RMID, NULL);
    } 
    else if (pid == 0) { // Дочерний процесс
        struct message msg;
        
        while (1) {
            // Ребенок получает сообщение
            if (msgrcv(msgid, &msg, MAX_MSG_SIZE, MSG_TYPE_PARENT, 0) == -1) {
                perror("msgrcv");
            }
            
            printf("Родитель: %s", msg.mtext);
            if (strcmp(msg.mtext, "exit\n") == 0) break;

            // Ребенок отправляет сообщение
            printf("Ребенок > ");
            fgets(msg.mtext, MAX_MSG_SIZE, stdin);
            msg.mtype = MSG_TYPE_CHILD;
            
            if (msgsnd(msgid, &msg, strlen(msg.mtext)+1, 0) == -1) {
                perror("msgsnd");
            }
            
            if (strcmp(msg.mtext, "exit\n") == 0) break;
        }
    } 
    else {
        perror("fork");
        msgctl(msgid, IPC_RMID, NULL);
        exit(1);
    }

    return 0;
}