/*
 Реализовать программу, которая порождает процесс. Родительский процесс
и дочерний выводят на экран свой pid, ppid. Затем родительский ждет
завершения дочернего и выводит его статус завершения. 
*/

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>

int main(){
    pid_t pid = fork();
    if (pid == 0) {
        printf("Дочерний процесс:\n");
        printf("  Мой PID: %d\n", getpid());
        printf("  PID родителя: %d\n", getppid());
        sleep(2);
        exit(1);
    }

    else if (pid < 0)
    {
        perror("Ошибка fork");
        exit(1);
    }

    else {
        printf("Родительский процесс:\n");
        printf("  Мой PID: %d\n", getpid());
        printf("  PID родителя: %d\n", getppid());
        
        int status;
        waitpid(pid, &status, 0);
        
        if (WIFEXITED(status)) {
            printf("Дочерний процесс (PID: %d) завершился с кодом: %d\n", 
                   pid, WEXITSTATUS(status));
        }
    }
    
    return 0;
    
}

