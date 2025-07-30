#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define SERVER_IP "127.0.0.1"
#define TCP_PORT 8080
#define BUFFER_SIZE 1024

int main() {
    int sock;
    struct sockaddr_in server_addr;
    char buffer[BUFFER_SIZE];

    // Создание TCP сокета
    if ((sock = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("TCP socket failed");
        exit(EXIT_FAILURE);
    }

    // Настройка адреса сервера
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(TCP_PORT);
    
    if (inet_pton(AF_INET, SERVER_IP, &server_addr.sin_addr) <= 0) {
        perror("invalid address");
        close(sock);
        exit(EXIT_FAILURE);
    }

    // Установка соединения
    if (connect(sock, (struct sockaddr*)&server_addr, sizeof(server_addr)) < 0) {
        perror("TCP connect failed");
        close(sock);
        exit(EXIT_FAILURE);
    }

    printf("Connected to TCP server at %s:%d\n", SERVER_IP, TCP_PORT);
    printf("Type messages (type 'exit' to quit):\n");

    while (1) {
        printf("> ");
        fgets(buffer, BUFFER_SIZE, stdin);
        buffer[strcspn(buffer, "\n")] = '\0';

        if (strcmp(buffer, "exit") == 0) break;

        // Отправка сообщения
        if (write(sock, buffer, strlen(buffer)) < 0) {
            perror("TCP write failed");
            break;
        }

        // Получение ответа
        ssize_t bytes = read(sock, buffer, BUFFER_SIZE - 1);
        if (bytes <= 0) {
            if (bytes == 0) {
                printf("Server disconnected\n");
            } else {
                perror("TCP read failed");
            }
            break;
        }

        buffer[bytes] = '\0';
        printf("Server reply: %s\n", buffer);
    }

    close(sock);
    return 0;
}