#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <sys/un.h>

#define SOCKET_PATH "/tmp/udp_local_socket"
#define BUFFER_SIZE 1024

int main() {
    int client_fd;
    struct sockaddr_un server_addr, client_addr;
    char buffer[BUFFER_SIZE];
    ssize_t bytes_sent, bytes_received;

    // Создание UDP сокета
    if ((client_fd = socket(AF_LOCAL, SOCK_DGRAM, 0)) == -1) {
        perror("socket creation failed");
        exit(EXIT_FAILURE);
    }

    // Настройка адреса клиента 
    memset(&client_addr, 0, sizeof(client_addr));
    client_addr.sun_family = AF_LOCAL;
    snprintf(client_addr.sun_path, sizeof(client_addr.sun_path), "/tmp/client_%d", getpid());

    // Привязка сокета к адресу клиента
    if (bind(client_fd, (struct sockaddr*)&client_addr, sizeof(client_addr)) == -1) {
        perror("client bind failed");
        close(client_fd);
        exit(EXIT_FAILURE);
    }

    // Настройка адреса сервера
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sun_family = AF_LOCAL;
    strncpy(server_addr.sun_path, SOCKET_PATH, sizeof(server_addr.sun_path) - 1);

    printf("Enter messages to send to server (type 'exit' to quit):\n");

    while (1) {
        printf("> ");
        fgets(buffer, BUFFER_SIZE, stdin);
        buffer[strcspn(buffer, "\n")] = '\0'; 

        if (strcmp(buffer, "exit") == 0) {
            break;
        }

        // Отправка сообщения серверу
        bytes_sent = sendto(client_fd, buffer, strlen(buffer), 0,
                           (struct sockaddr*)&server_addr, sizeof(server_addr));
        if (bytes_sent == -1) {
            perror("sendto failed");
            continue;
        }

        // Получение ответа от сервера
        bytes_received = recvfrom(client_fd, buffer, BUFFER_SIZE, 0, NULL, NULL);
        if (bytes_received == -1) {
            perror("recvfrom failed");
            continue;
        }

        buffer[bytes_received] = '\0';
        printf("Server response: %s\n", buffer);
    }

    close(client_fd);
    unlink(client_addr.sun_path);
    return 0;
}