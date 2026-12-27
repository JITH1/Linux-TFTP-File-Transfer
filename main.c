#include "client.h"

int main()
{
    client_info info;

    char command[100];

    info.sockfd = -1;
    info.server_ip = INADDR_ANY;
    info.server_port = 6969;
    info.transfer_mode = OCTET_MODE;
    info.connection_status = 0;

    while(1)
    {
        printf(YELLOW "UDP Client >> " RESET);
        fflush(stdout);

        if(fgets(command, sizeof(command), stdin) == NULL)
        {
            break;
        }

        command[strcspn(command, "\n")] = '\0';

        if(strlen(command) == 0)
        {
            continue;
        }

        int status = process_command(&info, command);

        if(status == CLIENT_EXIT)
        {
            break;
        }
    }

    if(info.sockfd >= 0)
    {
        close(info.sockfd);
    }

    printf("\nClient terminated.\n");

    return 0;
    
}