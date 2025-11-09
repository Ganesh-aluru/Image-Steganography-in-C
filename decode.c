#include <stdio.h>
#include <string.h>
#include "decode.h"

uint decode_size_from_lsb(DecodeInfo *decInfo)
{
    char buffer[32];
    uint size = 0;
    fread(buffer, 1, 32, decInfo -> fptr_src_image);
    for(int i = 0; i <= 31; i++)
    {
        uint bit = buffer[i] & 1;
        size = (size << 1) | bit;
    }

    return size;
}

DStatus decode_byte_from_lsb(char *data, char *image_buffer)
{
    unsigned char ch = 0;
    for(int i = 0; i <= 7; i++)
    {
        ch = (ch << 1) | (image_buffer[i] & 1);
    }
    *data = ch;

    return d_success;
}

DStatus read_and_validate_decode_args(char *argv[],DecodeInfo *decInfo)
{
    // to validate the input source image file name

    char *a = strstr(argv[2], ".bmp");
    if(a == NULL)
    {
        printf("\033[1;33m.bmp is not present.\033[0m\n");
        return d_failure;
    }
    else if(*(a + 4) != '\0')
    {
        printf("\033[1;33mFile name is not valid...!\033[0m\n");
        return d_failure;
    }
    else if(a == argv[2])
    {
        printf("\033[1;33m.bmp is shouldn't present at first...!\033[0m\n");
        return d_failure;
    }
    else if(strchr(argv[2], ' '))
    {
        printf("\033[1;33m Space shouldn't be present...!\033[0m\n");
        return d_failure;
    }
    else
    {
        printf("\033[1;32mSource file is present...\033[0m\n");
        decInfo -> src_image_fname = argv[2];
    }

    // To validate the input text file name
    if(argv[3] == NULL)
    {
    //    decInfo -> secret_fname = "output";
       strcpy(decInfo -> secret_fname, "output");
       return d_success;
    }
    else
    {
        char *a = strrchr(argv[3], '.');

        if(a == NULL)
        {
            strcpy(decInfo -> secret_fname, argv[3]);
            return d_success;
        }
        if(a == argv[3])
        {
            printf("\033[1;33m'.' shouldn't present at first...\033[0m\n");
            return d_failure;
        }
        else
        {
            *a = '\0';
            strcpy(decInfo -> secret_fname, argv[3]);
            return d_success;
        }
    }
}

DStatus open_files_decoding(DecodeInfo *decInfo)
{
    decInfo -> fptr_src_image = fopen(decInfo -> src_image_fname, "r");

    if (decInfo->fptr_src_image == NULL)
    {
        perror("\033[1;33mfopen\033[0m");
        return d_failure;
    }

    printf("\033[1;32mSource image file is opened...\033[0m\n");
    return d_success;
}

DStatus decode_magic_string_len(DecodeInfo *decInfo)
{
    decInfo -> magic_string_len = decode_size_from_lsb(decInfo);
    printf("Magic string length  = %u\n", decInfo -> magic_string_len);
    return d_success;
}

/* to decode Magic String */
DStatus decode_magic_string(DecodeInfo *decInfo)
{
    char buffer[8];
    char ch[10];
    for(int i = 0; i < decInfo -> magic_string_len; i++)
    {
        fread(buffer, 1, 8, decInfo -> fptr_src_image);
        decode_byte_from_lsb(&ch[i], buffer);
    }

    ch[decInfo->magic_string_len] = '\0';

    printf("\n\033[1;32mMagic string is decoded...\033[0m\n");

    if(strcmp(ch, decInfo -> magic_string) == 0)
    {
        printf("\033[1;32mMagic string is matched...\033[0m\n");
        return d_success;
    }
    else
    return d_failure;
}

DStatus decode_secret_file_extn_len(DecodeInfo *decInfo)
{
    decInfo -> file_extn_len = decode_size_from_lsb(decInfo);

    printf("\033[1;32mDecoded secret file entension length = %u\n", decInfo -> file_extn_len);
    return d_success;
}

DStatus decode_secret_file_extn(DecodeInfo *decInfo)
{
    char buffer[8];
    for(int i = 0; i < decInfo -> file_extn_len; i++)
    {
        fread(buffer, 1, 8, decInfo -> fptr_src_image);
        decode_byte_from_lsb(&decInfo -> secret_file_extn[i], buffer);
    }
    decInfo -> secret_file_extn[decInfo -> file_extn_len] = '\0';

    printf("\033[1;32mDecoded Secret file extension is %s\033[0m\n", decInfo -> secret_file_extn);
    return d_success;
}

DStatus decode_secret_file_size(DecodeInfo *decInfo)
{
    decInfo -> size_secret_file = (long)decode_size_from_lsb(decInfo);

    printf("Decoded secret file size = %ld\n", decInfo -> size_secret_file);
    return d_success;
}

DStatus decode_secret_file_data(DecodeInfo *decInfo)
{
    decInfo -> fptr_secret = fopen(decInfo -> secret_fname, "w");
    if(decInfo -> fptr_secret == NULL)
    {
        perror("\033[1;33mfopen\033[0m");
        return d_failure;
    }

    unsigned char ch;
    char buffer[8];
    for(int i = 0; i < decInfo -> size_secret_file; i++)
    {
        fread(buffer, 1, 8, decInfo -> fptr_src_image);
        decode_byte_from_lsb((char *)&ch, buffer);
        fwrite(&ch, 1, 1, decInfo -> fptr_secret);
    }

    fclose(decInfo -> fptr_secret);
    printf("\033[1;32mSecret file data is decoded...\033[0m\n");
    return d_success;
}

DStatus do_decoding(DecodeInfo *decInfo)
{
    if(open_files_decoding(decInfo) == d_failure)
    {
        printf("\n\033[1;31mFailed to open source image file...!\033[0m\n");
        return d_failure;
    }

    printf("Enter the magic string: ");
    scanf(" %[^\n]", decInfo -> magic_string);

    fseek(decInfo -> fptr_src_image, 54, SEEK_SET);

    if(decode_magic_string_len(decInfo) == d_failure)
    {
        printf("\033[1;31mMagic string length is not decoded...!\033[0m\n");
        return d_failure;
    }

    if(decode_magic_string(decInfo) == d_failure)
    {
        printf("\033[1;31mMagic string is not matched...\033[0m\n"); 
        return d_failure;
    }

    if(decode_secret_file_extn_len(decInfo) == d_failure)
    {
        printf("\033[1;31mDecoding of secret file extension length is failed...!\033[0m\n");
        return d_failure;
    }

    if(decode_secret_file_extn(decInfo) == d_failure)
    {
        printf("\033[1;31mDecoding of secret file extension is failed...!\033[0m\n");
        return d_failure;
    }

    strcat(decInfo -> secret_fname, decInfo -> secret_file_extn);

    if(decode_secret_file_size(decInfo) == d_failure)
    {
        printf("Secret file size\n\n\n%ld\n", decInfo -> size_secret_file);
        printf("\033[1;31mDecodind of secret file size is failed...\033[0m\n");
        return d_failure;
    }

    if(decode_secret_file_data(decInfo) == d_failure)
    {
        printf("\033[1;31mDecoding of secret file data is failed...\033[0m\n");
        return d_failure;
    }

    fclose(decInfo -> fptr_src_image);
    return d_success;
}