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
#include <sys/wait.h>
#include <signal.h>  


#define MAX 256
#define SERVER_HOST "localhost"
#define SERVER_IP "172.24.64.185"
#define BUFLEN 256
#define SERVER_PORT 1234
#define USERNAME_SIZE 24
struct user{
	char username[24];
	char ip[MAX];
};

void *client_method(void *arg){

}

int main(void){
    struct sockaddr_in server_addr, client_addr;
    int mysock, csock, r, len, user_count, n;
	struct user *users = malloc(sizeof(struct user));
    char message[MAX] = "enter username: ";
	user_count = 0;
	char ip[INET_ADDRSTRLEN];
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
    while(1){
		len = sizeof(client_addr);
		csock = accept(mysock, (struct sockaddr *)&client_addr, &len);
		pid_t pid = fork();
		if(pid == 0){
			send(csock, message, MAX, 0);
			n = recvfrom(csock, message, USERNAME_SIZE, 0, NULL, NULL);
			struct user current_user;	
			inet_ntop(AF_INET, &client_addr.sin_addr, ip, sizeof(ip));
			strcpy(current_user.username, message);
			strcpy(current_user.ip, ip);
			while(1){
				n = read(csock, message, MAX);
				char reply[MAX];	
				snprintf(reply, sizeof(reply), "%s: %s\n", current_user.username, message);
				n = write(csock, reply, strlen(reply) + 1 );	
			}	
		}
	}	
}
