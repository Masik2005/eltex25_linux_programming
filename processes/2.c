/*
Реализовать программу, которая порождает процесс1 и процесс2, ждет
завершения дочерних процессов. Процесс1 в свою очередь порождает
процесс3 и процесс4 и ждет их завершения. Процесс2 порождает процесс5 и
ждет его завершения. Все процессы выводят на экран свой pid, ppid. 
*/

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>

void child_process(const char* name) {
    printf("%s: PID=%d, PPID=%d\n", name, getpid(), getppid());
    sleep(1); 
}

int main(){
    pid_t pid1 = fork();

    if (pid1 == 0){
        child_process("1 proc");

        pid_t pid3 = fork();
        if (pid3 == 0){
            child_process("3 proc");
            exit(0);
        }

        pid_t pid4 = fork();
        if (pid4 == 0){
            child_process("4 proc");
            exit(0);
        }

        waitpid(pid3, NULL, 0);
        waitpid(pid4, NULL, 0);
        exit(0);

    }

    pid_t pid2 = fork();
    if (pid2 == 0){
        child_process("2 proc");

        pid_t pid5 = fork();
        if (pid5 ==0){
            child_process("5 proc");
            exit(0);
        }

        waitpid(pid5, NULL, 0);
        exit(0);
    }

    waitpid(pid1,NULL,0);
    waitpid(pid2,NULL,0);
    
    printf("Well Done \n");

    return 0;
}