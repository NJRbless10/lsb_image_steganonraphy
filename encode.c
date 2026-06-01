#include <stdio.h>
#include "encode.h"
#include <string.h>
#include "types.h"
#include "common.h"

/* Function Definitions */

/* Get image size
 * Input: Image file ptr
 * Output: width * height * bytes per pixel (3 in our case)
 * Description: In BMP Image, width is stored in offset 18,
 * and height after that. size is 4 bytes
 */

uint get_image_size_for_bmp(FILE *fptr_image)
{
    uint width, height; // why moving to 18th byte is because first 18 bytes contain header information
    // Seek to 18th byte
    fseek(fptr_image, 18, SEEK_SET); // moving the file pointer to 18th byte from the beginning of the file

    // Read the width (an int)
    fread(&width, sizeof(int), 1, fptr_image); // reading 4 bytes from the file and storing it in width variable(18 to 21 bytes contain width information)
    // printf("width = %u\n", width);

    // Read the height (an int)
    fread(&height, sizeof(int), 1, fptr_image); //  next 4 bytes from the file and storing it in height variable(22 to 25 bytes contain height information)
    // printf("height = %u\n", height);

    // Return image capacity
    return width * height * 3; // 3 bytes per pixel for RGB         here it returns the file size
}

/*
 * Get File pointers for i/p and o/p files
 * Inputs: Src Image file, Secret file and
 * Stego Image file
 * Output: FILE pointer for above files
 * Return Value: e_success or e_failure, on file errors
 */
uint get_file_size(FILE *fptr)
{
    // Move file pointer to the end of file
    fseek(fptr, 0, SEEK_END);

    uint file_size = ftell(fptr);

    // move file pointer back to beginning of file
    rewind(fptr);

    return file_size;
}

Status open_files(EncodeInfo *encInfo)
{
    // Src Image file
    encInfo->fptr_src_image = fopen(encInfo->src_image_fname, "r"); // here beautiful.bmp is opened in read mode
    // Do Error handling
    if (encInfo->fptr_src_image == NULL)
    {
        perror("fopen");
        fprintf(stderr, "ERROR: Unable to open file %s\n", encInfo->src_image_fname);

        return e_failure;
    }

    // Secret file
    encInfo->fptr_secret = fopen(encInfo->secret_fname, "r"); // here secret.txt is opened in read mode
    // Do Error handling
    if (encInfo->fptr_secret == NULL)
    {
        perror("fopen");
        fprintf(stderr, "ERROR: Unable to open file %s\n", encInfo->secret_fname);

        return e_failure;
    }

    // Stego Image file
    encInfo->fptr_stego_image = fopen(encInfo->stego_image_fname, "w");
    // Do Error handling
    if (encInfo->fptr_stego_image == NULL)
    {
        perror("fopen");
        fprintf(stderr, "ERROR: Unable to open file %s\n", encInfo->stego_image_fname);

        return e_failure;
    }

    // No failure return e_success
    return e_success;
}

Status read_and_validate_encode_args(char *argv[], EncodeInfo *encInfo)  // 
{
    if (argv[2][0] != '.')
    {
        if (strstr(argv[2], ".bmp"))
        {
            encInfo->src_image_fname = argv[2];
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

    if (argv[3][0] != '.')
    {
        if (strstr(argv[3], ".txt") || strstr(argv[3], ".c") || strstr(argv[3], ".h") || strstr(argv[3], ".sh"))
        {
            encInfo->secret_fname = argv[3];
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

    if (argv[4] == NULL)
    {
        encInfo->stego_image_fname = "output.bmp"; // Default output name
    }
    else
    {
        if (argv[4][0] != '.' && strstr(argv[4], ".bmp") != argv[4]) // Check if first char isn't '.' and .bmp exists with chars before it
        {
            encInfo->stego_image_fname = argv[4];
        }
        else
        {
            return e_failure;
        }
    }

    return e_success;
}

Status check_capacity(EncodeInfo *encInfo)
{
    int check_capacity = get_image_size_for_bmp(encInfo->fptr_src_image);
    int exlen;
    char *ptr;
    ptr = strchr(encInfo->secret_fname, '.');
    strcpy(encInfo->extn_secret_file, ptr);
    exlen = strlen(encInfo->extn_secret_file);// 
    encInfo->size_secret_file = get_file_size(encInfo->fptr_secret);
    int size = ((strlen(MAGIC_STRING) + sizeof(int) + exlen + encInfo->size_secret_file + sizeof(int)) * 8) + 54;
    if (check_capacity > size)
    {
        return e_success;
    }
    else
    {
        return e_failure;
    }
}

Status copy_bmp_header(FILE *fptr_src_image, FILE *fptr_dest_image)
{
    char header[54];
    rewind(fptr_src_image);                 // rewind used here because to move the file pointer to the beginning of the file as it was moved to 18th byte in get_image_size_for_bmp function
    fread(header, 1, 54, fptr_src_image);   // reading first 54 bytes from source image
    fwrite(header, 1, 54, fptr_dest_image); // writing first 54 bytes to stego image

    if (ftell(fptr_src_image) == ftell(fptr_dest_image))
        return e_success;
    else
        return e_failure;
}

Status encode_magic_string(const char *magic_string, EncodeInfo *encInfo)
{
    char image_buffer[8];
    for (int i = 0; magic_string[i] != '\0'; i++)
    {
        fread(image_buffer, 1, 8, encInfo->fptr_src_image); // read the 8 bytes of data from src file
        encode_byte_to_lsb(magic_string[i], image_buffer);
        fwrite(image_buffer, 1, 8, encInfo->fptr_stego_image); // write the 8 bytes of data in dest file
    }
    return e_success;
}

Status encode_secret_file_extn(const char *file_extn, EncodeInfo *encInfo)
{
    char arr[8];
    for (uint i = 0; i < strlen(file_extn); i++)
    {
        fread(arr, 1, 8, encInfo->fptr_src_image);
        encode_byte_to_lsb(file_extn[i], arr);
        fwrite(arr, 1, 8, encInfo->fptr_stego_image);
    }
    if (ftell(encInfo->fptr_src_image) == ftell(encInfo->fptr_stego_image))
    {
        return e_success;
    }
    else
    {
        return e_failure;
    }
}

Status encode_secret_file_size(long file_size, EncodeInfo *encInfo)
{
    char arr[32];
    fread(arr, 1, 32, encInfo->fptr_src_image);
    encode_int_to_lsb(file_size, arr);
    fwrite(arr, 1, 32, encInfo->fptr_stego_image);
    if (ftell(encInfo->fptr_src_image) == ftell(encInfo->fptr_stego_image))
    {
        return e_success;
    }
    else
    {
        return e_failure;
    }
}

Status encode_byte_to_lsb(char data, char *image_buffer)
{
    //'#' -> 0 0 1 0 0 0 1 1 -> ((data >> 7) & 1) (7 > 0)
    // 0x01 -> 0 0 0 0 0 0 0 1 -> 1. clear   (0 > 7)
    //  2. set | ((data >> 7) & 1)

    //((data >> 6) & 1)

    char bit_data;
    for (int i = 7; i >= 0; i--) // int i = 31  for lsb to int
    {
        bit_data = ((data >> i) & 1);
        image_buffer[7 - i] = image_buffer[7 - i] & (~1); // 31 - i for lsb to int
        image_buffer[7 - i] = image_buffer[7 - i] | bit_data;

        // image_buffer[7 - i] = (image_buffer[7 - i] & (~1)) | ((data >> i) & 1);
    }
    return e_success;
}

Status encode_int_to_lsb(int data, char *image_buffer)
{
    int bit_data;
    for (int i = 31; i >= 0; i--) // int i = 31  for lsb to int
    {
        bit_data = ((data >> i) & 1);
        image_buffer[31 - i] = image_buffer[31 - i] & (~1); // 31 - i for lsb to int
        image_buffer[31 - i] = image_buffer[31 - i] | bit_data;

        // image_buffer[7 - i] = (image_buffer[7 - i] & (~1)) | ((data >> i) & 1);
    }
    return e_success;
}

/*
Status encode_int_to_lsb(char *data, int size, FILE *fptr_src_image, FILE *fptr_stego_image)
{
    char image_buffer[32];  // Changed to 32 since we need 32 bits for int
    fread(image_buffer, 1, 32, fptr_src_image);  // Read 32 bytes

    // Process all 32 bits
    for(int i = 31; i >= 0; i--)
    {
        // Clear LSB of each byte
        image_buffer[31 - i] = image_buffer[31 - i] & 0xFE;
        // Set LSB as the current bit from data
        image_buffer[31 - i] = image_buffer[31 - i] | ((data[i/8] >> (i % 8)) & 1);
    }

    fwrite(image_buffer, 1, 32, fptr_stego_image);  // Write all 32 bytes
    return e_success;
}


*/

Status encode_secret_file_extn_size(const char *file_extn, EncodeInfo *encInfo)
{
    char arr[32];
    fread(arr, 1, 32, encInfo->fptr_src_image);
    encode_int_to_lsb(strlen(file_extn), arr);
    fwrite(arr, 1, 32, encInfo->fptr_stego_image);
    if (ftell(encInfo->fptr_src_image) == ftell(encInfo->fptr_stego_image))
    {
        return e_success;
    }
    else
    {
        return e_failure;
    }
}

Status do_encoding(EncodeInfo *encInfo)
{
    if (open_files(encInfo) == e_success)
    {
        if (check_capacity(encInfo) == e_success)
        {
            if (copy_bmp_header(encInfo->fptr_src_image, encInfo->fptr_stego_image) == e_success)
            {
                if (encode_magic_string(MAGIC_STRING, encInfo) == e_success)
                {
                    if (encode_secret_file_extn_size(encInfo->extn_secret_file, encInfo) == e_success)
                    {
                        if (encode_secret_file_extn(encInfo->extn_secret_file, encInfo) == e_success)
                        {
                            if (encode_secret_file_size(encInfo->size_secret_file, encInfo) == e_success)
                            {
                                if (encode_secret_file_data(encInfo) == e_success)
                                {
                                    if (copy_remaining_img_data(encInfo->fptr_src_image, encInfo->fptr_stego_image) == e_success)
                                    {
                                        fclose(encInfo->fptr_src_image);
                                        fclose(encInfo->fptr_secret);
                                        fclose(encInfo->fptr_stego_image);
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
    }
    else
    {
        return e_failure;
    }
    printf("Encoding Successfull !\n");
}


Status encode_secret_file_data(EncodeInfo *encInfo)
{
    char arr[8];
    encInfo->size_secret_file = get_file_size(encInfo->fptr_secret);
    rewind(encInfo->fptr_secret);

    for (int i = 0; i < encInfo->size_secret_file; i++)
    {
        fread(arr, 1, 8, encInfo->fptr_src_image);
        char str;
        fread(&str, sizeof(char), 1, encInfo->fptr_secret);
        encode_byte_to_lsb(str, arr);
        fwrite(arr, 1, 8, encInfo->fptr_stego_image);
    }
    if (ftell(encInfo->fptr_src_image) == ftell(encInfo->fptr_stego_image))
    {
        printf("encoding %ld bytes from %s\n", encInfo->size_secret_file, encInfo->secret_fname);
        return e_success;
    }
    else
    {
        return e_failure;
    }
    // printf("encoding %ld bytes from %s\n",encInfo->size_secret_file,encInfo->secret_fname);
}

Status copy_remaining_img_data(FILE *fptr_src, FILE *fptr_dest)
{
    int ch;
    while ((ch = getc(fptr_src)) != EOF)
    {
        fputc(ch, fptr_dest);
    }
    if (ftell(fptr_src) == ftell(fptr_dest))
    {
        return e_success;
    }
    else
    {
        return e_failure;
    }
}
