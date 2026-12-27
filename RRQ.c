#include "server.h"

int handle_RRQ(char buffer[],uint16_t transfer_port,struct sockaddr_in *client,ssize_t bytes)
{
    char f_name[50] , mode[20];

    char *str = (char *)buffer + 2;

    char *f_end =  memchr(str,'\0',bytes-2);

    if(f_end == NULL)
    {
        printf(RED"\nInvalid packet...!\n"RESET);
        return FAILURE;
    }

    int filename_len = f_end - str;
            
    if(filename_len <= 0 || filename_len >= (int)sizeof(f_name))
    {
        printf("Filename too long\n");
        return FAILURE;
    }
    
    memcpy(f_name, str, filename_len);
    f_name[filename_len] = '\0';

    char *mode_start = f_end + 1;
        
    char *mode_end = memchr(mode_start, '\0',bytes - (mode_start - (char *)buffer));

    if(mode_end == NULL)
    {
        printf("Invalid mode field\n");
        return FAILURE;
    }

    int mode_len = mode_end - mode_start;

    if(mode_len <= 0 || mode_len >= (int)sizeof(mode))
    {
        printf(RED"\nInvalid mode length\n"RESET);
        return FAILURE;
    }

    memcpy(mode,mode_start,mode_len);
            
    mode[mode_len] ='\0';

    if(strcmp(mode, "octet") != 0 &&  strcmp(mode, "netascii") != 0)
    {
        printf(RED"\nUnsupported transfer mode\n"RESET);
        return FAILURE;
    }

    printf(GREEN"\nRequested file name : %s\n",f_name);

    printf(GREEN"\nRequested Mode : %s\n",mode);

    if(strcmp(mode, "octet") == 0)
    {
        printf(GREEN"# Octet mode selected\n"RESET);

        int tx_id = initialize_transfer_socket(transfer_port);

        if(tx_id == FAILURE)
        {
            return FAILURE;
        }

        printf(GREEN"\nChild PID: %d\n"RESET, getpid());
        printf(GREEN"Assigned transfer port: %hu\n"RESET, transfer_port);
            
        if(!validate_file(f_name))
        {
            printf(RED"\nFile validation failed...!\n"RESET);

            int len =  error_func(error_frame,FILE_NOT_FOUND);
            
            if(sendto(tx_id,error_frame,len,0,(struct sockaddr *)client,sizeof(*client)) == -1)
            {
                printf(RED"\nFailed to send error frame...!\n"RESET);
                close(tx_id);
                return FAILURE;
            }

            close(tx_id);
            return FAILURE;
        } 
        
        if(!send_data_packets(tx_id,client,f_name))
        {
            printf(RED"\nData transmission failed...!\n"RESET);
            close(tx_id);
            return FAILURE ; 
        }                    

        printf(GREEN"\nData transfered successfully...!\n"RESET);

        close(tx_id);

        return SUCCESS ;

    }    
    else if(strcmp(mode, "netascii") == 0)
    {
        printf(GREEN"Netascii mode selected\n"RESET);

        int tx_id = initialize_transfer_socket(transfer_port);

        if(tx_id == FAILURE)
        {
            return FAILURE;
        }

        printf(GREEN"Child PID: %d\n"RESET, getpid());
        printf(GREEN"Assigned transfer port: %hu\n"RESET, transfer_port);

        if(!validate_file(f_name))
        {
            printf(RED"\nFile validation failed...!\n"RESET);

            int len =  error_func(error_frame,FILE_NOT_FOUND);
            
            if(sendto(tx_id,error_frame,len,0,(struct sockaddr *)client,sizeof(*client)) == -1)
            {
                printf(RED"\nFailed to send error frame...!\n"RESET);
                close(tx_id);
                return FAILURE;
            } 

            close(tx_id);
            return FAILURE;
        }

        if(!send_data_packets_netascii(tx_id,client,f_name))
        {
            printf(RED"\nData transmission failed...!\n"RESET);
            close(tx_id);
            return FAILURE ; 
        }
       
        close(tx_id);
        
        return SUCCESS ;
    }
    else
    {
        printf(GREEN"Unsupported transfer mode\n"RESET);
        return FAILURE ;
    }   

}
 
int send_data_packets_netascii(int tx_id,struct sockaddr_in *client,const char *fname)
{
    FILE *fptr = fopen(fname, "rb");

    if (fptr == NULL)
    {
        int len = error_func(error_frame, FILE_NOT_FOUND);

        if (sendto(tx_id, error_frame, len, 0,(struct sockaddr *)client, sizeof(*client)) == -1)
        {
            perror("sendto");
            return FAILURE;
        }

        return FAILURE;
    }

    uint16_t block_No = 1;
    uint16_t opcode = htons(DATA_OP_CODE);
    uint16_t net_block_No;

    uint8_t buffer[516];

    int ch;
    int pending_char = -1;
    int eof = 0;
    int previous_full = 0;

    size_t ret;

    while (!eof)
    {
        ret = 0;
        memset(buffer, 0, sizeof(buffer));

        while (ret < DATA_SIZE)
        {
            if (pending_char != -1)
            {
                ch = pending_char;
                pending_char = -1;
            }
            else
            {
                ch = fgetc(fptr);
            }

            if (ch == EOF)
            {
                if (ferror(fptr))
                {
                    perror("fgetc");
                    fclose(fptr);
                    return FAILURE;
                }

                eof = 1;
                break;
            }

            uint8_t converted[2];
            size_t converted_size = 1;

            if (ch == '\n')
            {
                converted[0] = '\r';
                converted[1] = '\n';
                converted_size = 2;
            }
            else if (ch == '\r')
            {
                converted[0] = '\r';
                converted[1] = '\0';
                converted_size = 2;
            }
            else
            {
                converted[0] = (uint8_t)ch;
            }

            if (ret + converted_size > DATA_SIZE)
            {
                pending_char = ch;
                break;
            }

            memcpy(buffer + 4 + ret, converted, converted_size);

            ret += converted_size;
        }

        if(ret == 0 && !previous_full)
        break;

        net_block_No = htons(block_No);

        memcpy(buffer, &opcode, 2);
        memcpy(buffer + 2, &net_block_No, 2);

        if (send_data_with_retry(tx_id, buffer, ret + 4,block_No, client) == FAILURE)
        {
            fclose(fptr);
            return FAILURE;
        }

        previous_full = (ret == DATA_SIZE);

        block_No++;

        if(eof)
        break;
    }

    fclose(fptr);

    return SUCCESS;
}

