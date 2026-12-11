CFLAGS=-c -g -Wall -Werror -pthread
CC=gcc

all: client server

server: server.o
	$(CC) -o server server.o
client: client.o
	$(CC) -o client client.o

clean:
	rm -f *.o client server

%.o: %.c
	$(CC) $(CFLAGS) -o $@ $<


