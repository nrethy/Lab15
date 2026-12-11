/*
** Filename: server.c
** Description: Server for the chat app
** Author: Noah Rethwisch
** Assignment: Lab 15
** Section Number: 111
** Date: 12/9/26
*/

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
#include <pthread.h>

#define MAX 256
#define SERVER_HOST "localhost"
#define SERVER_IP "172.18.87.93"
#define BUFLEN 256
#define SERVER_PORT 1234
#define USERNAME_SIZE 24
#define MAX_CLIENTS 32

struct user{
	char username[24];
	int sock;
};

struct user *users[MAX_CLIENTS];

void broadcast(const char *text, struct user *sender){
	for(int i=0; i<MAX_CLIENTS; i++){
		if(users[i] != NULL && users[i] != sender){
			write(users[i]->sock, text, strlen(text));	
		}		
	}
}

void *client_method(void *user){
	struct user *me = (struct user *)user;
	char message[MAX];
	char reply[MAX + USERNAME_SIZE + 4];
	char prompt[MAX] = "enter username: ";
	int n, i, slot;
	slot = -1;	
	send(me->sock, prompt, MAX, 0);
	n = recv(me->sock, message, MAX, MSG_WAITALL);	
	if(n<=0){
		close(me->sock);
		free(me);
		return NULL;
	}	
	message[MAX - 1] = '\0';
	strncpy(me->username, message, USERNAME_SIZE - 1);
	me->username[USERNAME_SIZE - 1] = '\0';
	for(i = 0; i < MAX_CLIENTS; i++){
		if(users[i] == NULL){
			users[i] = me;
			slot = i;
			break;	
		}
	}
	if(slot < 0){
		write(me->sock, "Server Full\n", 12);
		close(me->sock);
		free(me);
		return NULL;
	}
	while((n = recv(me->sock, message, MAX, MSG_WAITALL)) > 0){
		message[MAX - 1] = '\0';
		snprintf(reply, sizeof(reply), "%s: %s\n", me->username, message);
		broadcast(reply, me);
	}
	users[slot] = NULL;
	snprintf(reply, sizeof(reply), "*** %s left ***\n", me->username);
	broadcast(reply, NULL);
	close(me->sock);
	free(me);
	return NULL;
}

int main(void){
    struct sockaddr_in server_addr, client_addr;
    int mysock, csock, r;
    unsigned int len;
  	//set up server
   	signal(SIGPIPE, SIG_IGN); 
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
		if(csock < 0){
			continue;
		}
		struct user *new_user = malloc(sizeof(struct user));
		memset(new_user, 0, sizeof(struct user));
		new_user->sock = csock;
		pthread_t tid;
		pthread_create(&tid, NULL, client_method, new_user);
		pthread_detach(tid);		
	}	
}
