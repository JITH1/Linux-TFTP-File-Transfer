#include "server.h"

int main()
{
    Server server;

    server.sockfd = -1;
    server.port = SERVER_PORT;
    server.transfer_port = TRANSFER_PORT_START;

    if(initialize_server(&server) == FAILURE)
    { 
         printf(RED"\nServer initialization failed...!\n"RESET);
         return FAILURE; 
    }

    if(start_server(&server) == FAILURE)
    {
        printf(RED"\nSERVER FAILED...!\n"RESET);
    }
    else
    {
        printf(GREEN"\n# SERVER LOGED OUT SUCCESSFULLY...!\n"RESET);
    }

    close_server(&server);

    return 0;
}
