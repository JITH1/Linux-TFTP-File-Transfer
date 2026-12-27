CC = gcc
<<<<<<< HEAD
CFLAGS = -Wall -Wextra 

client : main.o connect.o command.o client_packet.o client_down.o
	$(CC) $(CFLAGS) main.o connect.o command.o client_down.o client_packet.o -o client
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
	rm -f .*o client
=======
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
>>>>>>> 2b16a948dd7cd3fe20e7ebd417c970ec2cd80f2d
