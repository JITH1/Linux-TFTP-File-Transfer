#ifndef CLIENT_H
#define CLIENT_H

#include<stdio.h>
#include<errno.h>
#include<unistd.h>
#include<string.h>
#include<stdlib.h>
#include<sys/socket.h>
#include<netinet/in.h>
#include<arpa/inet.h>
#include<stdint.h>
#include<ctype.h>

#define RED         "\033[1;31m"
#define GREEN       "\033[1;32m"
#define YELLOW      "\033[1;33m"
#define RESET       "\033[0m"

typedef struct detail
{
    int sockfd;
    uint32_t server_ip;
    uint16_t server_port;
    uint16_t transfer_mode;
    uint16_t connection_status;

    struct sockaddr_in transfer_addr;

}client_info;

typedef enum
{
    FAILURE = 0,
    SUCCESS
}status;

#define OCTET_MODE       0
#define NETASCII_MODE    1

#define CLIENT_EXIT      2

#define DATA_OP_CODE        3
#define ACK_OP_CODE         4
#define ERROR_OP_CODE       5
#define DATA_SIZE           512

int process_command(client_info *client, char *command);
int initialize_client(client_info *client,char *ip);
int client_RRQ(client_info *client,char *fname,uint16_t transfer_mode);
int write_data_block(FILE *fp, unsigned char *packet, ssize_t packet_size);
int client_WRQ(client_info *client,char *fname,uint16_t transfer_mode);
int validate_file(const char *fname);

#endif