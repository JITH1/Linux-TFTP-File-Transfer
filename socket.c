#include "server.h"

uint8_t error_frame[1024];

int initialize_server(Server *server)
{
    struct sockaddr_in socket_server;

    memset(&socket_server,0,sizeof(socket_server));

    socket_server.sin_family = AF_INET;
    socket_server.sin_port = htons(server->port);
    socket_server.sin_addr.s_addr = htonl(INADDR_ANY);

    if((server->sockfd = socket(AF_INET,SOCK_DGRAM,0)) == -1)
    {
        printf(RED"\nCan't create socket...!\n"RESET);
        return FAILURE;
    }
   
    printf(GREEN"\n# UDP Socket created successfully...!\n"RESET);

    printf("Server port: %hu\n", server->port);

    if(bind(server->sockfd,(struct sockaddr *)&socket_server,sizeof(socket_server)) != 0)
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

        printf("[PARENT %d] Waiting for client request...\n", getpid());
        fflush(stdout);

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

        if(bytes >= 2)
        {
            unsigned short transfer_port = server->transfer_port++;

            pid_t pid = fork();

            if(pid == 0)
            {
                close(server->sockfd);

                uint16_t opcode;
            
                memcpy(&opcode,buffer,sizeof(opcode));

                opcode = ntohs(opcode);
            
                if(!check_opcode(opcode)) // Extract Opcode
                { 
                    exit(EXIT_FAILURE);
                }

                char f_name[50] , mode[20];

                char *str = (char *)buffer + 2;

                char *f_end =  memchr(str,'\0',bytes-2);

                if(f_end == NULL)
                {
                    printf(RED"\nInvalid packet...!\n"RESET);
                    exit(EXIT_FAILURE);
                }

                int filename_len = f_end - str;
            
                if(filename_len <= 0 || filename_len >= (int)sizeof(f_name))
                {
                    printf("Filename too long\n");
                    exit(EXIT_FAILURE);
                }

                memcpy(f_name, str, filename_len);
                f_name[filename_len] = '\0';

                char *mode_start = f_end + 1;

                char *mode_end = memchr(mode_start, '\0',bytes - (mode_start - (char *)buffer));

                if(mode_end == NULL)
                {
                    printf("Invalid mode field\n");
                    exit(EXIT_FAILURE);
                }

                int mode_len = mode_end - mode_start;

                memcpy(mode,mode_start,mode_len);
            
                mode[mode_len] ='\0';

                if(strcmp(mode, "octet") != 0 &&  strcmp(mode, "netascii") != 0)
                {
                    printf(RED"\nUnsupported transfer mode\n"RESET);
                    exit(EXIT_FAILURE);
                }

                printf(GREEN"\nRequested file name : %s\n",f_name);

                printf(GREEN"\nRequested Mode : %s\n",mode);

                if(strcmp(mode, "octet") == 0)
                {
                    printf(GREEN"# Octet mode selected\n"RESET);

                    int tx_id = initialize_transfer_socket(transfer_port);

                    if(tx_id == FAILURE)
                    {
                        exit(EXIT_FAILURE);
                    }

                     printf(GREEN"\nChild PID: %d\n"RESET, getpid());
                     printf(GREEN"Assigned transfer port: %hu\n"RESET, transfer_port);
                     
                    if(!validate_file(f_name))
                    {
                        printf(RED"\nFile validation failed...!\n"RESET);

                        int len =  error_func(error_frame,FILE_NOT_FOUND);
                        
                        if(sendto(tx_id,error_frame,len,0,(struct sockaddr *)&client,sizeof(client)) == -1)
                        {
                            printf(RED"\nFailed to send error frame...!\n"RESET);
                            exit(EXIT_FAILURE);
                        }

                        exit(EXIT_FAILURE);
                    } 
                    
                    if(!send_data_packets(tx_id,&client,f_name))
                    {
                        printf(RED"\nData transmission failed...!\n"RESET);
                        exit(EXIT_FAILURE);
                    }                    

                    printf(GREEN"\nData transfered successfully...!\n"RESET);
 
                    close(tx_id);

                }    
                else if(strcmp(mode, "netascii") == 0)
                {
                    printf(GREEN"Netascii mode selected\n"RESET);

                    if(!validate_file(f_name))
                    {
                        printf(RED"\nFile validation failed...!\n"RESET);
                        exit(EXIT_FAILURE);
                    }

                    int tx_id = initialize_transfer_socket(transfer_port);

                    if(tx_id == FAILURE)
                    {
                        exit(EXIT_FAILURE);
                    }

                    printf(GREEN"Child PID: %d\n"RESET, getpid());
                    printf(GREEN"Assigned transfer port: %hu\n"RESET, transfer_port);

                    if(!validate_file(f_name))
                    {
                        printf(RED"\nFile validation failed...!\n"RESET);

                        int len =  error_func(error_frame,FILE_NOT_FOUND);
                        
                        if(sendto(tx_id,error_frame,len,0,(struct sockaddr *)&client,sizeof(client)) == -1)
                        {
                            printf(RED"\nFailed to send error frame...!\n"RESET);
                            exit(EXIT_FAILURE);
                        } 

                        exit(EXIT_FAILURE);
                    } 

                    close(tx_id);

                }
                else
                {
                    printf(GREEN"Unsupported transfer mode\n"RESET);
                    exit(EXIT_FAILURE);
                }    

                exit(EXIT_SUCCESS);

            }
            else if(pid > 0)
            {
                while(waitpid(-1,NULL,WNOHANG) > 0)
                continue;
            }
            else if(pid == -1)
            {
                perror("Fork ");
                continue;
            }
            
        }
        else
        {
            printf(RED"\nInvalid packet size...!\n"RESET);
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

int check_opcode(uint16_t op_code)
{
    switch(op_code)
    {
        case RRQ_OP_CODE:
        printf(GREEN"\nRead request recieved...!\n"RESET);
        return RRQ_OP_CODE ; 
        break;

        case WRQ_OP_CODE:
        printf(GREEN"\nWrite request recieved...!\n"RESET);
        return WRQ_OP_CODE;
        break;

        case DATA_OP_CODE:
        printf(GREEN"\nData packets recieved...!\n"RESET);
        return DATA_OP_CODE;
        break;

        case ACK_OP_CODE:
        printf(GREEN"\nAcknowledgemet Packets recieved...!\n"RESET);
        return ACK_OP_CODE;
        break;

        case ERROR_OP_CODE:
        printf(GREEN"\nError packets recieved...!\n"RESET);
        return ERROR_OP_CODE;    
        break;

        default :
        printf(RED"\nInvalid TFTP Opcode...!\n"RESET);
        return 0;
        break; 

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
    
    printf(GREEN"\nThe total size of the file is : %lu\n"RESET,(unsigned long)total_size);

    if(total_size == 0)
    {
        printf(RED"\nThe file %s is empty not suitable for TFTP...!\n"RESET,fname);
        return FAILURE;
    }

    fclose(fptr);

    return SUCCESS;
}

int initialize_transfer_socket(int transfer_port)
{
    struct sockaddr_in sock;

    int sockfd ;

    memset(&sock,0,sizeof(sock));
 
    sock.sin_family  = AF_INET;  // Ipv4
    sock.sin_port = htons(transfer_port);
    sock.sin_addr.s_addr = htonl(INADDR_ANY);
    
    sockfd = socket(AF_INET,SOCK_DGRAM,0);

    if(sockfd == -1)
    {
        printf(RED"\nFailed to create socket...!\n"RESET);
        return FAILURE;
    }

    if(bind(sockfd,(struct sockaddr *)&sock,sizeof(sock)) == -1)
    {
        printf(RED"\nFailed to bind socket %d\n"RESET,sockfd);
        close(sockfd);
        return FAILURE;
    }

    printf(GREEN"\nTransfer port created successfully with port id : %d\n"RESET,sockfd);

    return sockfd;

}

int error_func(uint8_t error[],int flag)
{
    uint16_t op_code = htons(ERROR_OP_CODE);
    uint16_t error_code ;
    uint8_t error_msg[30];

    memcpy(error,&op_code,2);

    switch(flag)
    {
        case UNDEFINED_ERROR:
        error_code = htons(UNDEFINED_ERROR) ;
        strcpy((unsigned char *)error_msg,"UNDEFINED_ERROR");
        break;

        case FILE_NOT_FOUND :
        error_code = htons(FILE_NOT_FOUND);
        strcpy((unsigned char *)error_msg,"FILE_NOT_FOUND");
        break;

        case ACCESS_VIOLATION :
        error_code = htons(ACCESS_VIOLATION);
        strcpy((unsigned char *)error_msg,"ACCESS_VIOLATION");
        break;

        case DISK_FULL:
        error_code = htons(DISK_FULL);
        strcpy((unsigned char *)error_msg,"DISK_FULL");
        break;

        case ILLEGAL_OPERATION:
        error_code = htons(ILLEGAL_OPERATION);
        strcpy((unsigned char *)error_msg,"ILLEGAL_OPERATION");
        break;

        case UNKNOWN_TID :
        error_code = htons(UNKNOWN_TID);
        strcpy((unsigned char *)error_msg,"UNKNOWN_TID");
        break;

        case FILE_EXISTS :
        error_code = htons(FILE_EXISTS);
        strcpy((unsigned char *)error_msg,"FILE_EXIST");
        break;
    }

    memcpy(error+2,&error_code,2);
    
    memcpy(error+4,error_msg,strlen(error_msg)+1);

    return 4 + strlen(error_msg) + 1;

}

int send_data_packets(int tx_id,struct sockaddr_in *client,const char *fname)
{
    FILE *fptr = fopen(fname,"rb");

    if(fptr == NULL)
    {
        int len =  error_func(error_frame,FILE_NOT_FOUND);
                        
        if(sendto(tx_id,error_frame,len,0,(struct sockaddr *)client,sizeof(*client)) == -1)
        {
            printf(RED"\nFailed to send error frame...!\n"RESET);
            exit(EXIT_FAILURE);
        }

        return FAILURE;
    }

    uint16_t block_No = 1;

    uint16_t opcode = htons(DATA_OP_CODE);

    uint8_t buffer[517]; 

    memset(buffer,0,sizeof(buffer));

    uint16_t ret = 0;

    while((ret = fread(buffer+4,1,512,fptr)) != 0)
    {
        uint16_t net_block_No = htons(block_No);

        memcpy(buffer,&opcode,2);
        memcpy(buffer+2,&net_block_No,2);

        if(sendto(tx_id,buffer,ret+4,0,(struct sockaddr *)client,sizeof(*client)) == -1)
        {
            printf(RED"\nFailed to send error frame...!\n"RESET);
            exit(EXIT_FAILURE);
        }

        int ack_bytes = receive_ack(tx_id,block_No);

        if(ack_bytes == FAILURE)
        {
           exit(EXIT_FAILURE);
        }

        if(ack_bytes != 4)
        {
           printf(RED "\nInvalid ACK packet length!\n" RESET);
           exit(EXIT_FAILURE);
        }

        block_No++;
    }

    fclose(fptr);

    return SUCCESS;
}

int receive_ack(int tx_id,uint16_t expected_block)
{
    uint8_t ack_buffer[4];
    struct sockaddr_in ack_sender;
    socklen_t addr_len = sizeof(ack_sender);

    int n ;
    
    if((n = recvfrom(tx_id,ack_buffer,sizeof(ack_buffer),0,(struct sockaddr *)&ack_sender,&addr_len)) == -1)
    {
        printf(RED"\nFailed to recieve Ack frame\n"RESET);
        return FAILURE;
    }

    uint16_t op_code;

    memcpy(&op_code,ack_buffer,2);

    op_code = ntohs(op_code);

    if(op_code != ACK_OP_CODE)
    {
        printf(RED "\nInvalid ACK opcode!\n" RESET);
        return FAILURE;
    }

    uint16_t block_No;

    memcpy(&block_No,ack_buffer+2,2);

    block_No = ntohs(block_No);

    if(block_No == expected_block)
    {
        printf(GREEN"\nReceived ACK block number: %u\n"RESET, block_No);
    }
    else
    {
        printf(RED"\nMismatched block number...!\n"RESET);
        return FAILURE ;
    }

    return n ;
    
}