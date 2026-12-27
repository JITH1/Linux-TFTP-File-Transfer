#include "client.h"

int client_WRQ(client_info *client,char *fname,uint16_t transfer_mode)
{
    if(client == NULL || fname == NULL || strlen(fname) < 4 || client->sockfd < 0 || client->connection_status == 0)
    {
        printf(RED "\nInvalid client details...!\n" RESET);
        return FAILURE;
    }

    unsigned char buffer[1024];
    unsigned char response[1024];
    char mode[20];

    if (transfer_mode == OCTET_MODE)
    {
        strcpy(mode, "octet");
    }
    else if (transfer_mode == NETASCII_MODE)
    {
        strcpy(mode, "netascii");
    }
    else
    {
        printf(RED "\nInvalid transfer mode...!\n" RESET);
        return FAILURE;
    }

    /* Construct WRQ packet */
    uint16_t opcode = htons(2);
    memcpy(buffer, &opcode, 2);

    int offset = 2;

    if(!validate_file(fname))
    {
        printf(RED"\nThe file validation failed...!\n"RESET);
        return FAILURE;
    }

    printf(GREEN"\n%s file validation successfull...!\n"RESET);

    memcpy(buffer + offset, fname, strlen(fname) + 1);
    offset += strlen(fname) + 1;

    memcpy(buffer + offset, mode, strlen(mode) + 1);
    offset += strlen(mode) + 1;

    /* Server address */
    struct sockaddr_in server_addr = {0};

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(client->server_port);
    server_addr.sin_addr.s_addr = client->server_ip;

    size_t send_byte = sendto(client->sockfd,buffer,offset,0,(struct sockaddr *)&server_addr,sizeof(server_addr));

    if(send_byte != offset)
    {
        printf(RED"\nRequest packet transmission failed...!\n"RESET);
        return FAILURE;
    }

    

}

int validate_file(const char *fname)
{
    char *str = strchr(fname,'.');

    if(str == NULL)
    {
        printf(RED"\nInvalid File Format...!\n"RESET);
        return FAILURE;
    }

    str = strchr(fname,' ');

    if(str != NULL)
    {
        printf(RED"\nInvalid file format...!\n"RESET);
        return FAILURE;
    } 

    FILE *fptr = fopen(fname,"rb");

    if(fptr == NULL)
    {
        printf(RED"\nThe file can't found in the current directory...!\n"RESET);
        return FAILURE;
    }

    fseek(fptr,0,SEEK_END);

    size_t total_size = ftell(fptr);

    if(total_size == 0)
    {
        printf(RED"\nThe file %s is empty not suitable for TFTP...!\n"RESET,fname);
        fclose(fptr);
        return FAILURE;
    }
    
    printf(GREEN"\nThe total size of the file is : %lu\n"RESET,(unsigned long)total_size);

    fclose(fptr);

    return SUCCESS;
}
