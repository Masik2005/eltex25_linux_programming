#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>
#include <string.h>

int main() {
    char program_name[50];
    int option1, option2;
    pid_t pid;
    int status;

    while(1) {
        printf("Введите название программы (или exit для выхода): ");
        fgets(program_name, sizeof(program_name), stdin);
        

        program_name[strcspn(program_name, "\n")] = '\0';
        
        if(strcmp(program_name, "exit") == 0) {
            break;
        }

        else {printf("Введите два числа через пробел: ");
        scanf("%d %d", &option1, &option2);}
        
    
        while(getchar() != '\n');

        pid = fork();
        if(pid == 0) {
            printf("Результат: %d\n", option1 * option2);
            exit(0);
        }
        else if(pid > 0) {
            waitpid(pid, &status, 0);
            printf("Программа '%s' выполнена!\n\n", program_name);
        }
        else {
            perror("Ошибка при создании процесса");
        }
    }

    printf("Завершение работы \n");
    return 0;
}