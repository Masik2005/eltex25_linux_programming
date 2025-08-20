#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <netinet/ip.h>
#include <netinet/udp.h>

#define SERVER_IP "127.0.0.1"
#define SERVER_PORT 8080
#define CLIENT_PORT 9090
#define BUFFER_SIZE 1024

// Функция для вычисления контрольной суммы
unsigned short checksum(void *buf, int len) {
    unsigned short *buffer = (unsigned short *)buf;
    unsigned int sum = 0;
    
    for(; len > 1; len -= 2) {
        sum += *buffer++;
    }
    
    if(len == 1) {
        sum += *(unsigned char *)buffer;
    }
    
    sum = (sum >> 16) + (sum & 0xFFFF);
    sum += (sum >> 16);
    
    return (unsigned short)(~sum);
}

int main() {
    int sockfd;
    char buffer[BUFFER_SIZE];
    struct sockaddr_in server_addr;
    
    // Создаем raw-сокет
    if((sockfd = socket(AF_INET, SOCK_RAW, IPPROTO_UDP)) < 0) {
        perror("socket() error");
        exit(EXIT_FAILURE);
    }
    
    // Включаем возможность указания своего IP-заголовка
    int one = 1;
    const int *val = &one;
    if(setsockopt(sockfd, IPPROTO_IP, IP_HDRINCL, val, sizeof(one)) < 0) {
        perror("setsockopt() error");
        close(sockfd);
        exit(EXIT_FAILURE);
    }
    
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = inet_addr(SERVER_IP);
    
    // Формируем пакет
    char packet[BUFFER_SIZE];
    
    // 1. Заполняем IP-заголовок
    struct iphdr *ip_header = (struct iphdr *)packet;
    ip_header->ihl = 5;
    ip_header->version = 4;
    ip_header->tos = 0;
    ip_header->tot_len = sizeof(struct iphdr) + sizeof(struct udphdr) + 14; // 14 - длина сообщения
    ip_header->id = htons(54321);
    ip_header->frag_off = 0;
    ip_header->ttl = 64;
    ip_header->protocol = IPPROTO_UDP;
    ip_header->check = 0;
    ip_header->saddr = inet_addr("127.0.0.1"); // наш IP
    ip_header->daddr = server_addr.sin_addr.s_addr;
    ip_header->check = checksum((unsigned short *)ip_header, ip_header->ihl * 2);
    
    // 2. Заполняем UDP-заголовок
    struct udphdr *udp_header = (struct udphdr *)(packet + sizeof(struct iphdr));
    udp_header->source = htons(CLIENT_PORT);
    udp_header->dest = htons(SERVER_PORT);
    udp_header->len = htons(sizeof(struct udphdr) + 14); // 14 - длина сообщения
    udp_header->check = 0; // Для простоты не рассчитываем
    
    // 3. Добавляем данные
    char *data = packet + sizeof(struct iphdr) + sizeof(struct udphdr);
    strcpy(data, "Hello, server!");
    
    printf("Sending packet...\n");
    
    // Отправляем пакет
    if(sendto(sockfd, packet, ip_header->tot_len, 0, 
             (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("sendto() error");
        close(sockfd);
        exit(EXIT_FAILURE);
    }
    
    printf("Waiting for response...\n");
    
    // Принимаем ответ
    socklen_t server_len = sizeof(server_addr);
    int bytes_received = recvfrom(sockfd, buffer, BUFFER_SIZE, 0,
                                (struct sockaddr *)&server_addr, &server_len);
    
    if(bytes_received < 0) {
        perror("recvfrom() error");
        close(sockfd);
        exit(EXIT_FAILURE);
    }
    
    // Разбираем полученный пакет
    struct iphdr *recv_ip = (struct iphdr *)buffer;
    struct udphdr *recv_udp = (struct udphdr *)(buffer + (recv_ip->ihl * 4));
    char *recv_data = buffer + (recv_ip->ihl * 4) + sizeof(struct udphdr);
    
    printf("Received response: %s\n", recv_data);
    
    close(sockfd);
    return 0;
}