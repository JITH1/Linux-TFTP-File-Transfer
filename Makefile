CC = gcc
CFLAGS = -Wall -Wextra

server : main.o socket.o RRQ.o
	$(CC) $(CFLAGS) main.o socket.o RRQ.o -o server
main.o : main.c server.h
	$(CC) $(CFLAGS) -c main.c
socket.o : socket.c server.h
	$(CC) $(CFLAGS) -c socket.c
RRQ.o : RRQ.c server.h
	$(CC) $(CFLAGS) -c RRQ.c	

clean :
	rm -f *.o server 
