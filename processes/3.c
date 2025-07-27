#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>

#define MAX_ARGS 10
#define MAX_INPUT 256

int main() {
    char input[MAX_INPUT];
    char* args[MAX_ARGS + 1];
    pid_t pid;
    int status;

    printf("=== Простой командный интерпретатор ===\n");
    printf("Введите 'exit' для выхода\n");

    while (1) {
        printf("> ");
        fflush(stdout);

        if (!fgets(input, MAX_INPUT, stdin)) {
            break;
        }

        input[strcspn(input, "\n")] = '\0';

        if (strcmp(input, "exit") == 0) {
            break;
        }

        int i = 0;
        args[i] = strtok(input, " ");
        while (args[i] && i < MAX_ARGS) {
            args[++i] = strtok(NULL, " ");
        }
        args[i] = NULL;

        pid = fork();

        if (pid < 0) {
            perror("fork");
            continue;
        }
        else if (pid == 0) {
            execvp(args[0], args);
            perror("execvp");
            exit(1);
        }
        else {
            waitpid(pid, &status, 0);
            
            if (WIFEXITED(status)) {
                printf("Завершен с кодом: %d\n", WEXITSTATUS(status));
            }
        }
    }

    printf("Выход из интерпретатора\n");
    return 0;
}