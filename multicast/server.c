#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <time.h>

#define MULTICAST_GROUP "239.255.255.250"
#define PORT 1900
#define BUFFER_SIZE 1024

int main() {
    int sock;
    struct sockaddr_in multicast_addr;
    char buffer[BUFFER_SIZE];
    time_t rawtime;
    struct tm *timeinfo;

    // Создаем UDP сокет
    if ((sock = socket(AF_INET, SOCK_DGRAM, 0)) < 0) {
        perror("socket creation failed");
        exit(EXIT_FAILURE);
    }

    // Настраиваем адрес multicast группы
    memset(&multicast_addr, 0, sizeof(multicast_addr));
    multicast_addr.sin_family = AF_INET;
    multicast_addr.sin_port = htons(PORT);
    if (inet_pton(AF_INET, MULTICAST_GROUP, &multicast_addr.sin_addr) <= 0) {
        perror("inet_pton failed");
        close(sock);
        exit(EXIT_FAILURE);
    }

    // Устанавливаем TTL (Time To Live) для пакетов
    unsigned char ttl = 1; 
    if (setsockopt(sock, IPPROTO_IP, IP_MULTICAST_TTL, &ttl, sizeof(ttl)) < 0) {
        perror("setsockopt TTL failed");
        close(sock);
        exit(EXIT_FAILURE);
    }

    printf("Multicast server started. Sending to %s:%d\n", MULTICAST_GROUP, PORT);

    while (1) {
        time(&rawtime);
        timeinfo = localtime(&rawtime);
        strftime(buffer, BUFFER_SIZE, "Multicast message from server %H:%M:%S", timeinfo);

        // Отправляем сообщение в multicast группу
        if (sendto(sock, buffer, strlen(buffer), 0,
                 (struct sockaddr *)&multicast_addr, sizeof(multicast_addr)) < 0) {
            perror("sendto failed");
        }

        printf("Sent: %s\n", buffer);
        sleep(5); 
    }

    close(sock);
    return 0;
}