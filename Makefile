CC = gcc
CFLAGS = -Wall -Wextra

<<<<<<< HEAD
client : main.o connect.o command.o client_packet.o client_down.o
	$(CC) $(CFLAGS) main.o connect.o command.o client_packet.o client_down.o -o client

main.o : main.c client.h
	$(CC) $(CFLAGS) -c main.c

connect.o : connect.c client.h
	$(CC) $(CFLAGS) -c connect.c

command.o : command.c client.h
	$(CC) $(CFLAGS) -c command.c

client_down.o : client_down.c client.h
	$(CC) $(CFLAGS) -c client_down.c

client_packet.o : client_packet.c client.h
	$(CC) $(CFLAGS) -c client_packet.c

clean:
	rm -f *.o client

.PHONY: clean
=======
server : main.o socket.o RRQ.o WRQ.o
	$(CC) $(CFLAGS) main.o socket.o RRQ.o WRQ.o -o server
main.o : main.c server.h
	$(CC) $(CFLAGS) -c main.c
socket.o : socket.c server.h
	$(CC) $(CFLAGS) -c socket.c
RRQ.o : RRQ.c server.h
	$(CC) $(CFLAGS) -c RRQ.c	
WRQ.o : WRQ.c server.h
	$(CC) $(CFLAGS) -c WRQ.c
	
clean :
	rm -f *.o server 
>>>>>>> 8b04470 (feat : Implimented the feature for recieving the file from client)
