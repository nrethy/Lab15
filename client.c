/*
** Filename: client.c
** Description: client for chat app
** Author: Noah Rethwisch
** Date: 12/9/26
*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netdb.h>
#include <netinet/ip.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

#define MAX 256
#define SERVER_HOST "localhost"
#define SERVER_IP "172.18.87.93"
#define BUFLEN 256
#define SERVER_PORT 1234

int main(void){
    int sock, r, n;
    struct sockaddr_in server_addr;
    char ans[MAX];
    sock = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    server_addr.sin_family = AF_INET;
    inet_pton(AF_INET, SERVER_IP, &server_addr.sin_addr);
    server_addr.sin_port = htons(SERVER_PORT);
    int len = sizeof(client_addr);
    r = connect(sock, (struct sockaddr*)&server_addr, &len);
    if(r<0){
        printf("connect failed\n");
        return 1;
    }
    n = read(sock, ans, MAX);
    printf("%s", ans);
}
