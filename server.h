#ifndef SERVER_H
#define SERVER_H

#include "tftp.h"

#include<stdio.h>
#include<stdlib.h>
#include<string.h>

#include<errno.h>
#include<unistd.h>
#include<netinet/in.h>   // IPv4 structure 
#include<sys/socket.h>   // Socket functions
#include<sys/types.h>    
#include<sys/wait.h>
#include <sys/select.h>

typedef struct 
{
    int sockfd;
    unsigned short port;
    unsigned short transfer_port; 
}Server; 

int initialize_server(Server *server);
int start_server(Server *server);
void close_server(Server *server);
int check_opcode(uint16_t op_code);
int validate_file(const char *fname);
int initialize_transfer_socket(int transfer_port);
int error_func(uint8_t error[],int flag);
int receive_ack(int tx_id,uint16_t expected_block,struct sockaddr_in *client);
int handle_RRQ(char buffer[],uint16_t transfer_port,struct sockaddr_in *client,ssize_t bytes);
int wait_for_ack(int tx_id);
int send_data_with_retry(int tx_id,uint8_t buffer[],size_t packet_size,uint16_t block_No,struct sockaddr_in *client);
int send_data_packets(int tx_id,struct sockaddr_in *client,const char *fname);
int send_data_packets_netascii(int tx_id,struct sockaddr_in *client,const char *fname);
int handle_WRQ(char buffer[], uint16_t transfer_port,struct sockaddr_in *client, ssize_t bytes);
int write_data_block(FILE *fp, unsigned char *packet, ssize_t packet_size);

extern uint8_t error_frame[1024];


#endif

