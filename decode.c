#include<stdio.h>
#include "decode.h"
#include "types.h"
#include "common.h"
#include <string.h>

Status read_and_validate_decode_args(char *argv[], DecodeInfo *decInfo)
{
    if(argv[2][0]!='.')
    {
        if(strstr(argv[2],".bmp")!=NULL)
        {
            decInfo->src_image_fname=argv[2];
            //return e_success;
        }
        else
        {
            return e_failure;
        }
    }
    else
    {
        return e_failure;
    }
    if(argv[3]==NULL)
    {
        strcpy(decInfo->dest_fname, "output");

    }
    else
    {
        // Copy only base name (remove extension)
        strcpy(decInfo->dest_fname, argv[3]);

        char *ptr = strchr(decInfo->dest_fname, '.');
        if (ptr != NULL)
        {
            *ptr = '\0';   // Remove extension
        }
        
    }
    return e_success;
}

Status do_decoding(DecodeInfo *decInfo)
{
    //printf("\nenter decoding");
    if(openn_image_files(decInfo)==e_success)
    {
        //printf("\nopened succesfull");
        if(skip_bmp_header(decInfo->fptr_src_image)==e_success)
        {
            //printf("\nskip header succesffully");
            if(decode_magic_string(MAGIC_STRING, decInfo)==e_success)
            {
                //printf("\nmagic string decode successfully");
                if(decode_file_extn_size(&decInfo->size_extn_secret_file,decInfo)==e_success)
                 {
                    //printf("\n decode file extn size ");
                      if(decode_secret_file_extn(decInfo->extn_secret_file, decInfo)==e_success)
                     {
                          //printf("\ndecode secret file extn successfully");
                      if(decode_secret_file_size(&decInfo->size_secret_file,decInfo)==e_success)
                       {
                            // printf("\n secret file size encode succesfully");
                            if(decode_secret_file_data(decInfo)==e_success)
                            {
                                
                                fclose(decInfo->fptr_src_image);
                                fclose(decInfo->fptr_dest);
                            }
                else
                {
                   return e_failure;
                }
                       }
                        else
                         {
                             return e_failure;
                         }
                    }
                    else
                    {
                        return e_success;
                    }
                 }
                 else
                 {
                    return e_failure;
                 }
            }
            else
            {
                return e_failure;
            }
        }
        else
        {
            return e_failure;
        }
    }
    else
    {
        return e_failure;
    }

    printf("Decoding Successfull !\n");
}

Status openn_image_files(DecodeInfo *decInfo)
{
    //printf("Opening file: %s\n", decInfo->src_image_fname); 
    decInfo->fptr_src_image = fopen(decInfo->src_image_fname,"r");
    if(decInfo->fptr_src_image == NULL)
    {
        return e_failure;
    }
    //printf("\ndone");
    return e_success;
}

Status skip_bmp_header(FILE *fptr_src_image)
{
    rewind(fptr_src_image);
    fseek(fptr_src_image,54,SEEK_SET);
    return e_success;
}

Status decode_magic_string(char *magic_string, DecodeInfo *decInfo)
{
    char arr[8];
    unsigned char data;
    for(uint i = 0 ; i <strlen(MAGIC_STRING); i++)
    {
        data=0;
        fread(arr,1,8,decInfo->fptr_src_image);
        decode_byte_from_lsb(&data , arr);
       if(data!=magic_string[i])
       {
        return e_failure;
       }
    }
    return e_success;
}

Status decode_byte_from_lsb(unsigned char *data, char *image_buffer)
{
    for(int i = 0 ; i < 8 ;i++)
    {
       *data  = *data |(image_buffer[i] & 1) << (7 - i);
    }
    return e_success;
}

Status decode_file_extn_size(int *extn_size, DecodeInfo *decInfo)
{
    char arr[32];
    unsigned int data = 0;
        fread(arr,1,32,decInfo->fptr_src_image);
         decode_int_from_lsb(&data , arr);
         *extn_size = data;
        //printf(" %d size",*extn_size);
        return e_success;
}

Status decode_int_from_lsb(unsigned int *data, char *image_buffer)
{
    for(int i = 0 ; i < 32 ;i++)
    {
        *data |= (image_buffer[i] & 1) << (31 - i);
    }
    return e_success;
}

Status decode_secret_file_extn(char *file_extn, DecodeInfo *decInfo)
{
    char arr[8];
    unsigned char data;
    for(int i =0 ;i < decInfo->size_extn_secret_file ;i++)
    {
        data=0;
        fread(arr,1,8,decInfo->fptr_src_image);
        decode_byte_from_lsb(&data , arr);
        file_extn[i] = data;
        //printf("%c",file_extn[i]);
    }
   file_extn[decInfo->size_extn_secret_file] = '\0';
    strcat(decInfo->dest_fname,file_extn);
    //printf("%s",decInfo->dest_fname);
    return e_success;
}

Status decode_secret_file_size(int *file_size, DecodeInfo *decInfo)
{
    char arr[32];
    unsigned int data = 0;
    fread(arr,1,32,decInfo->fptr_src_image);
         decode_int_from_lsb(&data , arr);
         *file_size = data;
        //printf(" %d size",*file_size);
        return e_success;
}

Status decode_secret_file_data(DecodeInfo *decInfo)
{
    decInfo->fptr_dest = fopen(decInfo->dest_fname, "w");
    if (decInfo->fptr_dest == NULL)
    {
        return e_failure;
    }

    char arr[8];
    unsigned char data;

    for (int i = 0; i < decInfo->size_secret_file; i++)
    {
        data = 0;

        // Read 8 bytes from image for 1 secret byte
        fread(arr, 1, 8, decInfo->fptr_src_image);

        // Decode 1 byte from LSBs
        decode_byte_from_lsb(&data, arr);

        // Write only 1 byte
        fwrite(&data, 1, 1, decInfo->fptr_dest);
    }

    return e_success;
}