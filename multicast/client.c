#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <sys/types.h>

#define MULTICAST_GROUP "239.255.255.250"
#define PORT 1900
#define BUFFER_SIZE 1024

int main() {
    int sock;
    struct sockaddr_in local_addr, multicast_addr;
    struct ip_mreq mreq;
    char buffer[BUFFER_SIZE];
    socklen_t addr_len = sizeof(multicast_addr);

    // Создаем UDP сокет
    if ((sock = socket(AF_INET, SOCK_DGRAM, 0)) < 0) {
        perror("socket creation failed");
        exit(EXIT_FAILURE);
    }

    // Настраиваем локальный адрес
    memset(&local_addr, 0, sizeof(local_addr));
    local_addr.sin_family = AF_INET;
    local_addr.sin_port = htons(PORT);
    local_addr.sin_addr.s_addr = htonl(INADDR_ANY);

    // Привязываем сокет к локальному адресу
    if (bind(sock, (struct sockaddr *)&local_addr, sizeof(local_addr)) < 0) {
        perror("bind failed");
        close(sock);
        exit(EXIT_FAILURE);
    }

    // Присоединяемся к multicast группе
    mreq.imr_multiaddr.s_addr = inet_addr(MULTICAST_GROUP);
    mreq.imr_interface.s_addr = htonl(INADDR_ANY);
    if (setsockopt(sock, IPPROTO_IP, IP_ADD_MEMBERSHIP, &mreq, sizeof(mreq)) < 0) {
        perror("setsockopt ADD_MEMBERSHIP failed");
        close(sock);
        exit(EXIT_FAILURE);
    }

    printf("Multicast client started. Listening on %s:%d\n", MULTICAST_GROUP, PORT);

    while (1) {
        // Получаем multicast сообщения
        ssize_t bytes_received = recvfrom(sock, buffer, BUFFER_SIZE - 1, 0,
                                         (struct sockaddr *)&multicast_addr, &addr_len);
        if (bytes_received < 0) {
            perror("recvfrom failed");
            continue;
        }

        buffer[bytes_received] = '\0';
        printf("Received: %s\n", buffer);
    }

    // Покидаем multicast группу 
    setsockopt(sock, IPPROTO_IP, IP_DROP_MEMBERSHIP, &mreq, sizeof(mreq));
    close(sock);
    return 0;
} 