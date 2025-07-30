#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <sys/un.h>

#define SOCKET_PATH "/tmp/udp_local_socket"
#define BUFFER_SIZE 1024

int main() {
    int server_fd;
    struct sockaddr_un server_addr, client_addr;
    socklen_t client_len = sizeof(client_addr);
    char buffer[BUFFER_SIZE];
    ssize_t bytes_received;

    // Создание UDP сокета
    if ((server_fd = socket(AF_LOCAL, SOCK_DGRAM, 0)) == -1) {
        perror("socket creation failed");
        exit(EXIT_FAILURE);
    }

    // Удаляем старый сокет, если он существует
    unlink(SOCKET_PATH);

    // Настройка адреса сервера
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sun_family = AF_LOCAL;
    strncpy(server_addr.sun_path, SOCKET_PATH, sizeof(server_addr.sun_path) - 1);

    // Привязка сокета к адресу
    if (bind(server_fd, (struct sockaddr*)&server_addr, sizeof(server_addr)) == -1) {
        perror("bind failed");
        close(server_fd);
        exit(EXIT_FAILURE);
    }

    printf("Server is listening on %s\n", SOCKET_PATH);

    while (1) {
        // Получение сообщения от клиента
        bytes_received = recvfrom(server_fd, buffer, BUFFER_SIZE, 0,
                                 (struct sockaddr*)&client_addr, &client_len);
        if (bytes_received == -1) {
            perror("recvfrom failed");
            continue;
        }

        buffer[bytes_received] = '\0';
        printf("Received from client: %s\n", buffer);

        // Отправка ответа клиенту
        if (sendto(server_fd, buffer, bytes_received, 0,
                   (struct sockaddr*)&client_addr, client_len) == -1) {
            perror("sendto failed");
        }
    }

    close(server_fd);
    unlink(SOCKET_PATH);
    return 0;
}