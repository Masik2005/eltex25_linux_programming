#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define SERVER_IP "127.0.0.1"
#define UDP_PORT 8081
#define BUFFER_SIZE 1024

int main() {
    int sock;
    struct sockaddr_in server_addr;
    char buffer[BUFFER_SIZE];

    // Создание UDP сокета
    if ((sock = socket(AF_INET, SOCK_DGRAM, 0)) < 0) {
        perror("UDP socket failed");
        exit(EXIT_FAILURE);
    }

    // Настройка адреса сервера
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(UDP_PORT);
    
    if (inet_pton(AF_INET, SERVER_IP, &server_addr.sin_addr) <= 0) {
        perror("invalid address");
        close(sock);
        exit(EXIT_FAILURE);
    }

    printf("UDP client ready. Server at %s:%d\n", SERVER_IP, UDP_PORT);
    printf("Type messages (type 'exit' to quit):\n");

    while (1) {
        printf("> ");
        fgets(buffer, BUFFER_SIZE, stdin);
        buffer[strcspn(buffer, "\n")] = '\0';

        if (strcmp(buffer, "exit") == 0) break;

        // Отправка сообщения
        if (sendto(sock, buffer, strlen(buffer), 0,
                  (struct sockaddr*)&server_addr, sizeof(server_addr)) < 0) {
            perror("UDP sendto failed");
            break;
        }

        // Получение ответа (необязательно для UDP)
        ssize_t bytes = recvfrom(sock, buffer, BUFFER_SIZE, 0, NULL, NULL);
        if (bytes > 0) {
            buffer[bytes] = '\0';
            printf("Server reply: %s\n", buffer);
        }
    }

    close(sock);
    return 0;
}