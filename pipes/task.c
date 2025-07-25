#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>

#define BUFFER_SIZE 256

int main() {
    int parent_to_child[2];  // Канал от родителя к ребенку
    int child_to_parent[2];  // Канал от ребенка к родителю
    
    // Создаем каналы
    if (pipe(parent_to_child) == -1 || pipe(child_to_parent) == -1) {
        perror("pipe");
        exit(EXIT_FAILURE);
    }

    pid_t pid = fork();
    
    if (pid > 0) { // Родительский процесс
        close(parent_to_child[0]);  // Закрываем ненужные концы каналов
        close(child_to_parent[1]);
        
        char buffer[BUFFER_SIZE];
        
        while (1) {
            // Родитель пишет сообщение
            printf("Родитель > ");
            fgets(buffer, BUFFER_SIZE, stdin);
            write(parent_to_child[1], buffer, strlen(buffer)+1);
            
            if (strcmp(buffer, "exit\n") == 0) break;
            
            // Родитель читает ответ
            read(child_to_parent[0], buffer, BUFFER_SIZE);
            printf("Ребенок: %s", buffer);
            
            if (strcmp(buffer, "exit\n") == 0) break;
        }
        
        close(parent_to_child[1]);
        close(child_to_parent[0]);
        wait(NULL);
    } 
    else if (pid == 0) { // Дочерний процесс
        close(parent_to_child[1]);  // Закрываем ненужные концы каналов
        close(child_to_parent[0]);
        
        char buffer[BUFFER_SIZE];
        
        while (1) {
            // Ребенок читает сообщение
            read(parent_to_child[0], buffer, BUFFER_SIZE);
            printf("Родитель: %s", buffer);
            
            if (strcmp(buffer, "exit\n") == 0) break;
            
            // Ребенок пишет ответ
            printf("Ребенок > ");
            fgets(buffer, BUFFER_SIZE, stdin);
            write(child_to_parent[1], buffer, strlen(buffer)+1);
            
            if (strcmp(buffer, "exit\n") == 0) break;
        }
        
        close(parent_to_child[0]);
        close(child_to_parent[1]);
    } 
    else {
        perror("fork");
        exit(EXIT_FAILURE);
    }

    return 0;
}