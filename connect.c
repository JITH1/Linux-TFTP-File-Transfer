#include "client.h"

int initialize_client(client_info *client,char *ip)
{

    struct in_addr ip_addr;

    // Validate IPv4 address
    if (inet_pton(AF_INET, ip, &ip_addr) != 1)
    {
        printf(RED "\nInvalid IP address...!\n" RESET);
        return FAILURE;
    }

    // Create socket only if one does not already exist
    if(client->sockfd < 0)
    {
        client->sockfd = socket(AF_INET, SOCK_DGRAM, 0);

        if (client->sockfd == -1)
        {
            printf(RED "\nFailed to create socket...!\n" RESET);
            return FAILURE;
        }
    }

    // Store server details
    client->server_ip = ip_addr.s_addr;
    client->connection_status = 1;

    printf(GREEN "\nUDP client initialized successfully...!\n" RESET);

    return SUCCESS;
}