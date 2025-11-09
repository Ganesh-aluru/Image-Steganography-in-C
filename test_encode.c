#include <stdio.h>
#include "encode.h"
#include "types.h"
#include "decode.h"
#include<string.h>

OperationType check_operation_type(char *argv[]);

int main(int argc,char *argv[])
{
    EncodeInfo encInfo;
    DecodeInfo decInfo;

    if (argc < 2)
    {
        printf("Usage:\n");
        printf("./a.out -e <.bmp file> <input file> [<.bmp file>]\n");
        printf("./a.out -d <stego.bmp> [<output>]\n");
        return e_failure;
    }

    OperationType op = check_operation_type(argv);

    if(op == e_encode)
    {
        if(argc < 4)
        {
            printf("Usage:\n");
            printf("./a.out -e <.bmp file> <input file> [<.bmp file>]\n");
            printf("./a.out -d <stego.bmp> [<output>]\n");
            return e_failure;
        }
        printf("\033[1;32mContinuing with Encoding!\033[0m\n");
        Status s = read_and_validate_encode_args(argv,&encInfo);

        if(s == e_failure)
        {
            printf("\033[1;31mEncoding: Invalid arguments\033[0m\n");
            return e_failure;
        }

        Status ret = do_encoding(&encInfo);
        if(ret == e_success)
        {
            printf("\033[1;32mEncoding is done...\033[0m\n");
            return e_success;
        }
        else
        {
            printf("\033[1;31mEncoding failed...\033[0m\n");
            return e_failure;
        }
    }
    else if(op == e_decode)
    {
        if(argc < 3)
        {
            printf("Usage:\n");
            printf("./a.out -e <.bmp file> <input file> [<.bmp file>]\n");
            printf("./a.out -d <stego.bmp> [<output>]\n");
            return e_failure;
        }
        printf("\033[1;32mContinuing with Decoding!\033[0m\n");

        DStatus s = read_and_validate_decode_args(argv,&decInfo);

        if(s == d_failure)
        {
            printf("\033[1;31mDecoding: Invalid arguments\033[0m\n");
            return d_failure;
        }

        DStatus ret = do_decoding(&decInfo);
        if(ret == d_success)
        {
            printf("\033[1;32mDecoding is done...\n\033[0m\n");
            return d_success;
        }
        else
        {
            printf("\033[1;31mDecoding failed...\033[0m\n");
            return d_failure;
        }
    }
    else
    {
        printf("\033[1;33mEnter correct arguments\033[0m\n");
        return d_failure;
    }
}

OperationType check_operation_type(char *argv[])
{
    if(strcmp(argv[1],"-e")==0)
    {
        //printf("Continuing with Encoding!\n");
        return e_encode;
    }
    else if(strcmp(argv[1],"-d")==0)
    {
        // printf("Continuing with Decoding!\n");
        return e_decode;
    }
    else
    {
        printf("\033[1;33mEnter the correct arguments\033[0m\n");
        return e_unsupported;
    }
}
