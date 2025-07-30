#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <sys/un.h>

#define SOCKET_PATH "/tmp/tcp_local_socket"
#define BUFFER_SIZE 1024

int main() {
    int client_fd;
    struct sockaddr_un server_addr;
    char buffer[BUFFER_SIZE];

    // Создание TCP сокета
    if ((client_fd = socket(AF_LOCAL, SOCK_STREAM, 0)) == -1) {
        perror("socket creation failed");
        exit(EXIT_FAILURE);
    }

    // Настройка адреса сервера
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sun_family = AF_LOCAL;
    strncpy(server_addr.sun_path, SOCKET_PATH, sizeof(server_addr.sun_path) - 1);

    // Установка соединения с сервером
    if (connect(client_fd, (struct sockaddr*)&server_addr, sizeof(server_addr)) == -1) {
        perror("connect failed");
        close(client_fd);
        exit(EXIT_FAILURE);
    }

    printf("Connected to server. Type messages (type 'exit' to quit):\n");

    while (1) {
        printf("> ");
        fgets(buffer, BUFFER_SIZE, stdin);
        buffer[strcspn(buffer, "\n")] = '\0'; 
        if (strcmp(buffer, "exit") == 0) break;

        // Отправка сообщения
        if (write(client_fd, buffer, strlen(buffer)) == -1) {
            perror("write failed");
            break;
        }

        // Получение ответа
        ssize_t bytes = read(client_fd, buffer, BUFFER_SIZE - 1);
        if (bytes <= 0) {
            if (bytes == 0) {
                printf("Server disconnected\n");
            } else {
                perror("read failed");
            }
            break;
        }

        buffer[bytes] = '\0';
        printf("Server reply: %s\n", buffer);
    }

    close(client_fd);
    return 0;
}