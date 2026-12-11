/*
** Filename: client.c
** Description: client for chat app
** Author: Noah Rethwisch
** Assignment : Lab 15
** Section Number: 111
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
#include <sys/wait.h>
#include <signal.h>
#define MAX 256
#define SERVER_HOST "localhost"
#define SERVER_IP "172.18.87.93"
#define BUFLEN 256
#define SERVER_PORT 1234

int main(void){
    int sock, r, n;
    struct sockaddr_in server_addr;
    char ans[MAX], input[MAX];
    sock = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    server_addr.sin_family = AF_INET;
    inet_pton(AF_INET, SERVER_IP, &server_addr.sin_addr);
    server_addr.sin_port = htons(SERVER_PORT);
    r = connect(sock, (struct sockaddr*)&server_addr, sizeof(server_addr));
    if(r<0){
        printf("connect failed\n");
        return 1;
    }
    n = read(sock, ans, MAX);
    printf("%s\n", ans);
	memset(input, 0, sizeof(input));	
	fgets(input, MAX, stdin);
	input[strlen(input)-1] = 0;
	n = write(sock, input, MAX);
	pid_t pid = fork();
	if(pid == 0){
		while(fgets(input, MAX, stdin)){			
			input[strcspn(input, "\n")] = '\0';	
			n = write(sock, input, MAX);
		}
		shutdown(sock, SHUT_RDWR);
		exit(0);	
	}else{
		while((n = read(sock, ans, MAX - 1)) > 0){
			ans[n] = '\0';	
			printf("%s\n", ans);
			fflush(stdout);	
		}
		kill(pid, SIGTERM);
	}	
}
