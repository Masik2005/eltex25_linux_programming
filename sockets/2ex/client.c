#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define SERVER_IP "127.0.0.1" // Для теста на localhost
#define PORT 8080
#define BUFFER_SIZE 1024

int main() {
    int client_fd;
    struct sockaddr_in server_addr;
    char buffer[BUFFER_SIZE];

    // Создание UDP сокета
    if ((client_fd = socket(AF_INET, SOCK_DGRAM, 0)) < 0) {
        perror("socket creation failed");
        exit(EXIT_FAILURE);
    }

    // Настройка адреса сервера
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    if (inet_pton(AF_INET, SERVER_IP, &server_addr.sin_addr) <= 0) {
        perror("invalid address");
        close(client_fd);
        exit(EXIT_FAILURE);
    }

    printf("UDP client ready. Type messages (type 'exit' to quit):\n");

    while (1) {
        printf("> ");
        fgets(buffer, BUFFER_SIZE, stdin);
        buffer[strcspn(buffer, "\n")] = '\0'; 

        if (strcmp(buffer, "exit") == 0) break;

        // Отправка сообщения
        if (sendto(client_fd, buffer, strlen(buffer), 0,
                  (struct sockaddr*)&server_addr, sizeof(server_addr)) < 0) {
            perror("sendto failed");
            continue;
        }

        // Получение ответа (необязательно для UDP)
        ssize_t bytes = recvfrom(client_fd, buffer, BUFFER_SIZE, 0, NULL, NULL);
        if (bytes > 0) {
            buffer[bytes] = '\0';
            printf("Server reply: %s\n", buffer);
        }
    }

    close(client_fd);
    return 0;
}