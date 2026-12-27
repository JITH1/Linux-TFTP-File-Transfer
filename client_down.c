#include "client.h"

int client_WRQ(client_info *client, char *fname, uint16_t transfer_mode)
{
    if(client == NULL || fname == NULL || strlen(fname) < 4 || client->sockfd < 0 || client->connection_status == 0)
    {
        printf(RED "\nInvalid client details...!\n" RESET);
        return FAILURE;
    }

    unsigned char buffer[1024];
    unsigned char response[1024];
    char mode[20];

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

    /* Validate local file */
    if(!validate_file(fname))
    {
        printf(RED "\nThe file validation failed...!\n" RESET);
        return FAILURE;
    }

    printf(GREEN "\n%s file validation successful...!\n" RESET);

    FILE *fptr = fopen(fname, "rb");

    if(fptr == NULL)
    {
        perror("fopen");
        return FAILURE;
    }

    /* Construct WRQ packet */
    uint16_t opcode = htons(2);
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

    /* Send WRQ */
    size_t send_byte = sendto(client->sockfd, buffer, offset, 0,(struct sockaddr *)&server_addr,sizeof(server_addr));

    if(send_byte != offset)
    {
        printf(RED "\nRequest packet transmission failed...!\n" RESET);
        fclose(fptr);
        return FAILURE;
    }

    /* Receive ACK block 0 */
    socklen_t addr_len = sizeof(client->transfer_addr);

    ssize_t bytes_received = recvfrom(client->sockfd, response, sizeof(response), 0,(struct sockaddr *)&client->transfer_addr, &addr_len);

    if(bytes_received == -1)
    {
        perror("recvfrom");
        fclose(fptr);
        return FAILURE;
    }

    uint16_t received_opcode;
    uint16_t block_number;

    if(bytes_received >= 4)
    {
        memcpy(&received_opcode, response, 2);
        received_opcode = ntohs(received_opcode);

        if(received_opcode == 5)
        {
            uint16_t error_code;

            memcpy(&error_code, response + 2, 2);
            error_code = ntohs(error_code);

            printf(RED "\nServer Error %u: %s\n" RESET,error_code, (char *)(response + 4));

            fclose(fptr);
            return FAILURE;
        }
    }

    if(bytes_received != 4 || received_opcode != ACK_OP_CODE)
    {
        printf(RED "\nInvalid initial ACK packet...!\n" RESET);
        fclose(fptr);
        return FAILURE;
    }

    memcpy(&block_number, response + 2, 2);
    block_number = ntohs(block_number);

    if(block_number != 0)
    {
        printf(RED "\nExpected ACK block 0...!\n" RESET);
        fclose(fptr);
        return FAILURE;
    }

    printf(GREEN "\nReceived ACK block 0...!\n" RESET);

    /* DATA transfer */
    uint16_t expected_block = 1;

    int transfer_complete = 0;

    int pending_char = -1;
    int ch;
    int eof = 0;

    while(1)
    {
        size_t payload_size = 0;

        /* Construct DATA packet */
        opcode = htons(DATA_OP_CODE);
        memcpy(buffer, &opcode, 2);

        uint16_t data_block = htons(expected_block);
        memcpy(buffer + 2, &data_block, 2);

        if(transfer_mode == OCTET_MODE)
        {
            payload_size = fread(buffer + 4, 1, DATA_SIZE, fptr);
        }
        else
        {
            /* NETASCII encoding */
            while(payload_size < DATA_SIZE && !eof)
            {
                if(pending_char != -1)
                {
                    buffer[4 + payload_size] = pending_char;
                    payload_size++;
                    pending_char = -1;
                    continue;
                }

                ch = fgetc(fptr);

                if(ch == EOF)
                {
                    eof = 1;
                    break;
                }

                if(ch == '\n' || ch == '\r')
                {
                    buffer[4 + payload_size] = '\r';
                    payload_size++;

                    if(payload_size == DATA_SIZE)
                    {
                        pending_char = (ch == '\n') ? '\n' : '\0';
                        break;
                    }

                    buffer[4 + payload_size] = (ch == '\n') ? '\n' : '\0';
                    payload_size++;
                }
                else
                {
                    buffer[4 + payload_size] = ch;
                    payload_size++;
                }
            }
        }

        /* Send DATA packet */
        send_byte = sendto(client->sockfd, buffer, payload_size + 4, 0,(struct sockaddr *)&client->transfer_addr,sizeof(client->transfer_addr));

        if(send_byte != payload_size + 4)
        {
            printf(RED "\nDATA transmission failed...!\n" RESET);
            break;
        }

        printf("\nSending DATA block %u\n", expected_block);

        /* Receive ACK */
        addr_len = sizeof(client->transfer_addr);

        bytes_received = recvfrom(client->sockfd, response, sizeof(response), 0,(struct sockaddr *)&client->transfer_addr, &addr_len);

        if(bytes_received == -1)
        {
            perror("recvfrom");
            break;
        }

        if(bytes_received < 4)
        {
            printf(RED "\nInvalid ACK packet...!\n" RESET);
            break;
        }

        memcpy(&received_opcode, response, 2);
        received_opcode = ntohs(received_opcode);

        if(received_opcode == ERROR_OP_CODE)
        {
            uint16_t error_code;

            memcpy(&error_code, response + 2, 2);
            error_code = ntohs(error_code);

            printf(RED "\nServer Error %u: %s\n" RESET,error_code, (char *)(response + 4));

            break;
        }

        if(received_opcode != ACK_OP_CODE)
        {
            printf(RED "\nInvalid ACK opcode...!\n" RESET);
            break;
        }

        memcpy(&block_number, response + 2, 2);
        block_number = ntohs(block_number);

        if(block_number != expected_block)
        {
            printf(RED "\nACK block number mismatch...!\n" RESET);
            break;
        }

        printf(GREEN "\nACK block %u received...!\n" RESET,block_number);

        /* Check final DATA block */
        if(payload_size < DATA_SIZE)
        {
            printf(GREEN "\nFile uploaded successfully...!\n" RESET);
            transfer_complete = 1;
            break;
        }

        expected_block++;
    }

    fclose(fptr);

    if(transfer_complete)
    {
        return SUCCESS;
    }

    return FAILURE;
}


int validate_file(const char *fname)
{
    char *str = strchr(fname, '.');

    if(str == NULL)
    {
        printf(RED "\nInvalid File Format...!\n" RESET);
        return FAILURE;
    }

    str = strchr(fname, ' ');

    if(str != NULL)
    {
        printf(RED "\nInvalid file format...!\n" RESET);
        return FAILURE;
    }

    FILE *fptr = fopen(fname, "rb");

    if(fptr == NULL)
    {
        printf(RED "\nThe file can't be found in the current directory...!\n" RESET);
        return FAILURE;
    }

    fseek(fptr, 0, SEEK_END);

    size_t total_size = ftell(fptr);

    if(total_size == 0)
    {
        printf(RED "\nThe file %s is empty, not suitable for TFTP...!\n" RESET,fname);
        fclose(fptr);
        return FAILURE;
    }

    printf(GREEN "\nThe total size of the file is : %lu\n" RESET,(unsigned long)total_size);

    fclose(fptr);

    return SUCCESS;
}
