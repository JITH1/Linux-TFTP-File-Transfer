#ifndef TFTP_H
#define TFTP_H

#include<arpa/inet.h>      // Ip conversion Byte order function
#include<stdint.h>

#define SERVER_PORT                  6969
#define TRANSFER_PORT_START         20000
#define DATA_SIZE                   512

// TFTP OP CODES 
#define RRQ_OP_CODE         1
#define WRQ_OP_CODE         2
#define DATA_OP_CODE        3
#define ACK_OP_CODE         4
#define ERROR_OP_CODE       5

// TFTP ERROR CODES
#define UNDEFINED_ERROR     0
#define FILE_NOT_FOUND      1
#define ACCESS_VIOLATION    2
#define DISK_FULL           3
#define ILLEGAL_OPERATION   4
#define UNKNOWN_TID         5
#define FILE_EXISTS         6

// TFTP TRANSFER MODES
#define OCTET_MODE         0
#define NETASCII_MODE        1

// RELIABILITY
#define MAX_RETRIES         5
#define TIMEOUT_SEC         3

#define FAILURE             0
#define SUCCESS             1

// colour code
#define RED         "\033[1;31m"
#define GREEN       "\033[1;32m"
#define YELLOW      "\033[1;33m"
#define RESET       "\033[0m"

#endif