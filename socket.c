#include "server.h"

int initialize_server(Server *server)
{
    struct sockaddr_in socket_server;

    if((server->sockfd = socket(AF_INET,SOCK_DGRAM,0)) == -1)
    {
        printf(RED"\nCan't create socket...!\n"RESET);
        return FAILURE;
    }

    memset(&socket_server,0,sizeof(socket_server));

    socket_server.sin_family = AF_INET;
    socket_server.sin_port = htons(server->port);
    socket_server.sin_addr.s_addr = htonl(INADDR_ANY);

   
    printf(GREEN"\n# UDP Socket created successfully...!\n"RESET);

    if(bind(server->sockfd,(struct sockaddr *)&socket_server,sizeof(socket_server)) == -1)
    {
        printf(RED"\nFaild to Associate socket with port and IP Address...!\n"RESET);
        close(server->sockfd);
        return FAILURE;
    }

    printf(GREEN"\nTFTP server is active on port : %hu\n",server->port);

    return SUCCESS ;
}

int start_server(Server *server)
{
    unsigned char buffer[1024];

    struct sockaddr_in client;

    socklen_t addr_len;

    while(1)
    {
        addr_len = sizeof(client);

        ssize_t bytes = recvfrom(server->sockfd,buffer,sizeof(buffer),0,(struct sockaddr *)&client,&addr_len);

        if(bytes < 0)
        {
            printf(RED"\nRecieve Failed...!\n"RESET);
            continue;
        }

        printf(GREEN"\n# Recieved %zd bytes from client n\n"RESET,bytes);

        printf("Client IP   : %s\n",inet_ntoa(client.sin_addr));

        printf("Client Port : %u\n",ntohs(client.sin_port));

        printf(YELLOW"\nRecieved packets are : \n");

        for(int i = 0; i < bytes ; i++)
        {
            printf("%02X ",(unsigned char)buffer[i]);
        }

        printf("\n");
    }

    return SUCCESS ;

}

void close_server(Server *server)
{
    if(server->sockfd >= 0)
    {
        close(server->sockfd);
        server->sockfd = -1;
    }

    printf(GREEN"\nThe TFTP server closed...!\n"RESET);
    
}
