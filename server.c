/*
** Filename: server.c
** Description: Server for the chat app
** Author: Noah Rethwisch
** Date: 12/9/2026
** Note: Compile with the makefile
*/

// use system calls for banning!!!

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netdb.h>
#include <netinet/ip.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <time.h>

#define MAX 256
#define SERVER_HOST "localhost"
#define SERVER_IP "172.18.87.93"
#define BUFLEN 256
#define SERVER_PORT 1234

int main(void){
    struct sockaddr_in server_addr, client_addr;
    int mysock, csock, r, len, n;
    char message[MAX] = "test";
    //set up server
    mysock = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    if(mysock < 0){
        printf("socket call failed\n");
        return 1;
    }
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = htonl(INADDR_ANY);
    server_addr.sin_port = htons(SERVER_PORT);
    r = bind(mysock, (struct sockaddr*)&server_addr, sizeof(server_addr));
    if(r<0){
        printf("bind failed\n");
        return 1;
    }
    listen(mysock, 5);
    csock = accept(mysock, (struct sockaddr *)&client_addr, sizeof(client_addr));
    send(csock,message,MAX,0);
}
