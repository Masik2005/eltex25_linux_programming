#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <sys/select.h>

#define TCP_PORT 8080
#define UDP_PORT 8081
#define BUFFER_SIZE 1024
#define MAX_CLIENTS 10

int main() {
    int tcp_fd, udp_fd, max_fd, activity;
    int client_sockets[MAX_CLIENTS] = {0};
    fd_set readfds;
    struct sockaddr_in tcp_addr, udp_addr, client_addr;
    socklen_t client_len = sizeof(client_addr);
    char buffer[BUFFER_SIZE];

    // Создание TCP сокета
    if ((tcp_fd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("TCP socket failed");
        exit(EXIT_FAILURE);
    }

    // Создание UDP сокета
    if ((udp_fd = socket(AF_INET, SOCK_DGRAM, 0)) < 0) {
        perror("UDP socket failed");
        exit(EXIT_FAILURE);
    }

    // Настройка TCP адреса
    tcp_addr.sin_family = AF_INET;
    tcp_addr.sin_addr.s_addr = INADDR_ANY;
    tcp_addr.sin_port = htons(TCP_PORT);

    // Настройка UDP адреса
    udp_addr.sin_family = AF_INET;
    udp_addr.sin_addr.s_addr = INADDR_ANY;
    udp_addr.sin_port = htons(UDP_PORT);

    // Привязка сокетов
    if (bind(tcp_fd, (struct sockaddr*)&tcp_addr, sizeof(tcp_addr)) < 0) {
        perror("TCP bind failed");
        exit(EXIT_FAILURE);
    }

    if (bind(udp_fd, (struct sockaddr*)&udp_addr, sizeof(udp_addr)) < 0) {
        perror("UDP bind failed");
        exit(EXIT_FAILURE);
    }

    // Ожидание TCP соединений
    if (listen(tcp_fd, 5) < 0) {
        perror("TCP listen failed");
        exit(EXIT_FAILURE);
    }

    printf("Server started:\n");
    printf("TCP on port %d\n", TCP_PORT);
    printf("UDP on port %d\n", UDP_PORT);

    while (1) {
        FD_ZERO(&readfds);
        FD_SET(tcp_fd, &readfds);
        FD_SET(udp_fd, &readfds);
        max_fd = (tcp_fd > udp_fd) ? tcp_fd : udp_fd;

        // Добавляем клиентские сокеты в набор
        for (int i = 0; i < MAX_CLIENTS; i++) {
            if (client_sockets[i] > 0) {
                FD_SET(client_sockets[i], &readfds);
                if (client_sockets[i] > max_fd) {
                    max_fd = client_sockets[i];
                }
            }
        }

        // Ожидаем активности на сокетах
        activity = select(max_fd + 1, &readfds, NULL, NULL, NULL);
        if (activity < 0) {
            perror("select error");
            continue;
        }

        // Обработка нового TCP соединения
        if (FD_ISSET(tcp_fd, &readfds)) {
            int new_socket = accept(tcp_fd, (struct sockaddr*)&client_addr, &client_len);
            if (new_socket < 0) {
                perror("accept failed");
                continue;
            }

            printf("New TCP connection from %s:%d\n", 
                   inet_ntoa(client_addr.sin_addr), 
                   ntohs(client_addr.sin_port));

            // Добавляем новый сокет в массив
            for (int i = 0; i < MAX_CLIENTS; i++) {
                if (client_sockets[i] == 0) {
                    client_sockets[i] = new_socket;
                    break;
                }
            }
        }

        // Обработка UDP сообщения
        if (FD_ISSET(udp_fd, &readfds)) {
            ssize_t bytes = recvfrom(udp_fd, buffer, BUFFER_SIZE, 0,
                                   (struct sockaddr*)&client_addr, &client_len);
            if (bytes > 0) {
                buffer[bytes] = '\0';
                printf("UDP message from %s:%d: %s\n",
                       inet_ntoa(client_addr.sin_addr),
                       ntohs(client_addr.sin_port),
                       buffer);

                // Эхо-ответ
                sendto(udp_fd, buffer, bytes, 0,
                      (struct sockaddr*)&client_addr, client_len);
            }
        }

        // Обработка TCP сообщений от клиентов
        for (int i = 0; i < MAX_CLIENTS; i++) {
            if (client_sockets[i] > 0 && FD_ISSET(client_sockets[i], &readfds)) {
                ssize_t bytes = read(client_sockets[i], buffer, BUFFER_SIZE);
                if (bytes <= 0) {
                    // Соединение закрыто
                    getpeername(client_sockets[i], (struct sockaddr*)&client_addr, &client_len);
                    printf("TCP client %s:%d disconnected\n",
                           inet_ntoa(client_addr.sin_addr),
                           ntohs(client_addr.sin_port));
                    close(client_sockets[i]);
                    client_sockets[i] = 0;
                } else {
                    buffer[bytes] = '\0';
                    printf("TCP message from client %d: %s\n", i, buffer);

                    // Эхо-ответ
                    write(client_sockets[i], buffer, bytes);
                }
            }
        }
    }

    close(tcp_fd);
    close(udp_fd);
    return 0;
}