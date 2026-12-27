CC = gcc
CFLAGS = -Wall -Wextra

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
