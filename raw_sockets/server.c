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
    socklen_t client_len;
    char buffer[BUFFER_SIZE];
    
    // Создаем UDP сокет
    if ((server_fd = socket(AF_LOCAL, SOCK_DGRAM, 0)) == -1) {
        perror("socket creation failed");
        exit(EXIT_FAILURE);
    }
    
    // Удаляем файл сокета, если он уже существует
    unlink(SOCKET_PATH);
    
    // Настраиваем адрес сервера
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sun_family = AF_LOCAL;
    strncpy(server_addr.sun_path, SOCKET_PATH, sizeof(server_addr.sun_path) - 1);
    
    // Привязываем сокет к адресу
    if (bind(server_fd, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        perror("bind failed");
        close(server_fd);
        exit(EXIT_FAILURE);
    }
    
    printf("Server is listening on %s...\n", SOCKET_PATH);
    
    while (1) {
        // Получаем сообщение от клиента
        client_len = sizeof(client_addr);
        ssize_t bytes_received = recvfrom(server_fd, buffer, BUFFER_SIZE, 0,
                                         (struct sockaddr *)&client_addr, &client_len);
        
        if (bytes_received == -1) {
            perror("recvfrom failed");
            continue;
        }
        
        buffer[bytes_received] = '\0';
        printf("Received message: %s\n", buffer);
        
        // Отправляем ответ клиенту
        const char *response = "Message received by server";
        if (sendto(server_fd, response, strlen(response), 0,
                  (struct sockaddr *)&client_addr, client_len) == -1) {
            perror("sendto failed");
        }
    }
    
    close(server_fd);
    unlink(SOCKET_PATH);
    return 0;
}