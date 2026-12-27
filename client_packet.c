#include "client.h"

int client_RRQ(client_info *client, char *fname, uint16_t transfer_mode)
{
    unsigned char buffer[1024];
    unsigned char response[1024];
    char mode[20];

    if(client == NULL || fname == NULL || strlen(fname) == 0 ||client->sockfd < 0 || client->connection_status == 0)
    {
        printf(RED "\nInvalid client details...!\n" RESET);
        return FAILURE;
    }

    /* Select transfer mode */
    if(transfer_mode == OCTET_MODE)
    {
        strcpy(mode, "octet");
    }
    else if(transfer_mode == NETASCII_MODE)
    {
        strcpy(mode, "netascii");
    }
    else
    {
        printf(RED "\nInvalid transfer mode...!\n" RESET);
        return FAILURE;
    }

    /* Construct RRQ packet */
    uint16_t opcode = htons(1);
    memcpy(buffer, &opcode, 2);

    int offset = 2;

    memcpy(buffer + offset, fname, strlen(fname) + 1);
    offset += strlen(fname) + 1;

    memcpy(buffer + offset, mode, strlen(mode) + 1);
    offset += strlen(mode) + 1;

    /* Server address */
    struct sockaddr_in server_addr = {0};

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(client->server_port);
    server_addr.sin_addr.s_addr = client->server_ip;

    /* Send RRQ */
    ssize_t ret = sendto(client->sockfd, buffer, offset, 0,(struct sockaddr *)&server_addr,sizeof(server_addr));

    if(ret == -1)
    {
        perror("sendto");
        return FAILURE;
    }

    if (ret != offset)
    {
        printf(RED "\nIncomplete RRQ transmission...!\n" RESET);
        return FAILURE;
    }

    /* Receive first server response */
    socklen_t addr_len ;

    ssize_t bytes_received ;

    uint16_t received_opcode;
    
    uint16_t block_number;

    uint16_t expected_block = 1;

    FILE *fptr = NULL;

    int transfer_complete = 0;

    while(1)
    {
        addr_len = sizeof(client->transfer_addr);

        bytes_received = recvfrom(client->sockfd, response, sizeof(response), 0,(struct sockaddr *)&client->transfer_addr, &addr_len);

        if (bytes_received == -1)
        {
            perror("recvfrom");
            return FAILURE;
        }

        if(client->transfer_addr.sin_addr.s_addr != client->server_ip)
        {
            printf("\nData received from unknown source...!\n");
            return FAILURE;
        }

        if(bytes_received < 4)
        {
           printf("Invalid DATA packet\n");
           break;
        }

        memcpy(&received_opcode,response,2);

        received_opcode = ntohs(received_opcode);

        if(received_opcode != 3 || received_opcode == 5)
        break;

        memcpy(&block_number,response+2,2);

        block_number = ntohs(block_number);

        if(block_number != expected_block)
        {
            printf("\nExpected block number mistmatch...!\n");
            return FAILURE;
        }

        expected_block++;

        if(block_number == 1)
        {
            fptr = fopen(fname,"wb");

            if(fptr == NULL)
            {
                printf("\nCan't able to create file...!\n");
                return FAILURE;
            }
            
        }
       
        if(write_data_block(fptr,response,bytes_received) == FAILURE)
        {
            return FAILURE;
        }
        
        unsigned char Ack[4];

        uint16_t ack_op ;

        ack_op = htons(4);

        memcpy(Ack,&ack_op,2);

        block_number = htons(block_number);

        memcpy(Ack+2,&block_number,2);

        if(sendto(client->sockfd,Ack,4, 0,(struct sockaddr *)&client->transfer_addr,sizeof(client->transfer_addr)) != 4)
        {
            printf("Acknowledgement terminated...!\n");
            break;
        }

        if((bytes_received - 4) < 512)
        {
            printf("File transfer completed!\n");
            transfer_complete = 1;
            break;
        }
    }

    if (fptr != NULL)
    {
        fclose(fptr);
    }

    if(transfer_complete)
    {
        return SUCCESS;
    }

    
    if(received_opcode == 5)  /* ERROR */
    {
        if(bytes_received < 5 || response[bytes_received - 1] != '\0')
        {
            printf(RED "\nMalformed ERROR packet...!\n" RESET);
            return FAILURE;
        }

        uint16_t error_code;

        memcpy(&error_code, response + 2, 2);
        error_code = ntohs(error_code);

        printf(RED "\nServer Error %u: %s\n" RESET,error_code, (char *)(response + 4));

        return FAILURE;
    }
    else
    {
        printf(RED "\nUnexpected TFTP opcode: %u\n" RESET,received_opcode);
        return FAILURE;
    }

}

int write_data_block(FILE *fp, unsigned char *packet, ssize_t packet_size)
{
    if(fp == NULL || packet == NULL || packet_size < 4)
    {
        return FAILURE;
    }

    /* Extract DATA payload size */
    size_t payload_size = packet_size - 4;

    /* Write payload, excluding the 4-byte TFTP header */
    size_t written = fwrite(packet + 4, 1, payload_size, fp);

    if(written != payload_size)
    {
        perror("fwrite");
        return FAILURE;
    }

    return SUCCESS;
}