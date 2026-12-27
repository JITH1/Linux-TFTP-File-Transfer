#include "client.h"

int process_command(client_info *client, char *command)
{
    char *cmd = strtok(command, " \t");
    char *arg = strtok(NULL, " \t");

    if (cmd == NULL)
    {
        return SUCCESS;
    }

    if (strcmp(cmd, "help") == 0)
    {
        printf("\nAvailable commands:\n");
        printf("connect <IP>       - Connect to TFTP server\n");
        printf("get <filename>     - Download file\n");
        printf("put <filename>     - Upload file\n");
        printf("mode <octet/netascii> - Set transfer mode\n");
        printf("help               - Display commands\n");
        printf("bye                - Exit client\n");
    }
    else if (strcmp(cmd, "mode") == 0)
    {
        if (arg == NULL)
        {
            printf("Usage: mode <octet/netascii>\n");
            return FAILURE;
        }

        if (strcasecmp(arg, "octet") == 0)
        {
            client->transfer_mode = OCTET_MODE;
            printf("Transfer mode changed to OCTET.\n");
        }
        else if (strcasecmp(arg, "netascii") == 0)
        {
            client->transfer_mode = NETASCII_MODE;
            printf("Transfer mode changed to NETASCII.\n");
        }
        else
        {
            printf("Invalid transfer mode.\n");
            return FAILURE;
        }
    }
    else if(strcmp(cmd, "bye") == 0)
    {
        return CLIENT_EXIT;
    }
    else if(strcmp(cmd, "connect") == 0 )
    {
        if(arg == NULL)
        {
             printf(RED"\nFailed to connect to the server ... !\n"RESET);
             return FAILURE;
        }

        if(!initialize_client(client,arg))
        {
            printf(RED"\nFailed to connect to the server ... !\n"RESET);
            return FAILURE ;
        }

    }
    else if(strcmp(cmd, "get") == 0)
    {
        if(arg == NULL)
        {
             printf(RED"\nPlease enter a proper file name...!\n"RESET);
             return FAILURE;
        } 

        printf("Socket FD: %d\n", client->sockfd);
        printf("Connection Status: %d\n", client->connection_status);

        if(client_RRQ(client,arg,client->transfer_mode) == SUCCESS)
        {
            printf(GREEN "\nFile Received Successfully...!\n" RESET);
        }
        else
        {
            printf(RED "\nFile transfer failed...!\n" RESET);
        } 
    }
    else if(strcmp(cmd, "put") == 0)
    {
        if(arg == NULL)
        {
            printf(RED"\nPlease enter a proper file name...!\n"RESET);
            return FAILURE;
        }

        printf("Socket FD: %d\n", client->sockfd);
        printf("Connection Status: %d\n", client->connection_status);

        if(client_WRQ(client,arg,client->transfer_mode) == SUCCESS)
        {
            printf(GREEN "\nFile Uploaded Successfully...!\n" RESET);
        }
        else
        {
            printf(RED "\nFile transfer failed...!\n" RESET);
        }
    }
    else
    {
        printf("Invalid command. Enter 'help' for available commands.\n");
        return FAILURE;
    }

    return SUCCESS;
}