
#include "server.h"

int handle_WRQ(char buffer[], uint16_t transfer_port,struct sockaddr_in *client, ssize_t bytes)
{
    unsigned char response[1024];
    char mode[20];
    char fname[256];

    int sockfd;

    ssize_t ret;
    socklen_t addr_len;

    ssize_t bytes_received;

    uint16_t received_opcode;
    uint16_t block_number;
    uint16_t expected_block = 1;

    FILE *fptr = NULL;

    int transfer_complete = 0;

    if(client == NULL || bytes < 4)
    {
        printf(RED "\nInvalid client details...!\n" RESET);
        return FAILURE;
    }

    /* Extract filename */
    strcpy(fname, buffer + 2);

    /* Extract mode */
    strcpy(mode, buffer + 3 + strlen(fname));

    printf("\nFilename received: %s\n", fname);
    printf("\nMode received: %s\n", mode);

    if(strcmp(mode, "octet") != 0)
    {
        printf(RED "\nOnly OCTET mode is supported currently...!\n" RESET);
        return FAILURE;
    }

    /* Create transfer socket */
    sockfd = initialize_transfer_socket(transfer_port);

    if(sockfd == FAILURE)
    {
        return FAILURE;
    }

    /* Create destination file */
    fptr = fopen(fname, "wb");

    if(fptr == NULL)
    {
        perror("fopen");
        close(sockfd);
        return FAILURE;
    }

    /* Send initial ACK block 0 */
    unsigned char Ack[4];

    uint16_t ack_op = htons(ACK_OP_CODE);
    uint16_t ack_block = htons(0);

    memcpy(Ack, &ack_op, 2);
    memcpy(Ack + 2, &ack_block, 2);

    sendto(sockfd, Ack, 4, 0,(struct sockaddr *)client, sizeof(*client));

    /* Receive DATA packets */
    while(1)
    {
        addr_len = sizeof(*client);

        bytes_received = recvfrom(sockfd, response, sizeof(response), 0,(struct sockaddr *)client, &addr_len);

        if(bytes_received == -1)
        {
            perror("recvfrom");
            break;
        }

        if(bytes_received < 4)
        {
            printf(RED "\nInvalid DATA packet...!\n" RESET);
            break;
        }

        memcpy(&received_opcode, response, 2);
        received_opcode = ntohs(received_opcode);

        if(received_opcode != DATA_OP_CODE)
        {
            printf(RED "\nInvalid DATA opcode...!\n" RESET);
            break;
        }

        memcpy(&block_number, response + 2, 2);
        block_number = ntohs(block_number);

        if(block_number != expected_block)
        {
            printf(RED "\nExpected block number mismatch...!\n" RESET);
            break;
        }

        /* Write DATA block */
        if(write_data_block(fptr, response, bytes_received) == FAILURE)
        {
            break;
        }

        printf(GREEN "\nDATA block %u received successfully...!\n" RESET,
               block_number);

        /* Send ACK */
        ack_op = htons(ACK_OP_CODE);
        ack_block = htons(block_number);

        memcpy(Ack, &ack_op, 2);
        memcpy(Ack + 2, &ack_block, 2);

        ret = sendto(sockfd, Ack, 4, 0,(struct sockaddr *)client, sizeof(*client));

        if(ret != 4)
        {
            printf(RED "\nAcknowledgement failed...!\n" RESET);
            break;
        }

        /* Check final DATA block */
        if((bytes_received - 4) < DATA_SIZE)
        {
            printf(GREEN "\nFile transfer completed...!\n" RESET);
            transfer_complete = 1;
            break;
        }

        expected_block++;
    }

    if(fptr != NULL)
    {
        fclose(fptr);
    }

    close(sockfd);

    if(transfer_complete)
    {
        return SUCCESS;
    }

    return FAILURE;
}


int write_data_block(FILE *fp, unsigned char *packet, ssize_t packet_size)
{
    if(fp == NULL || packet == NULL || packet_size < 4)
    {
        return FAILURE;
    }

    size_t payload_size = packet_size - 4;

    size_t written = fwrite(packet + 4, 1, payload_size, fp);

    if(written != payload_size)
    {
        perror("fwrite");
        return FAILURE;
    }

    return SUCCESS;
}
