#include <stdio.h>
#include "encode.h"
#include <string.h>
#include "types.h"

Status encode_byte_to_lsb(char data, char *image_buffer)
{
    int bit;

    int i = 0, n = 7;
    while(i <= 7)
    {
        bit = (data >> n) & 1;
        image_buffer[i] = image_buffer[i] & 0xFE;

        image_buffer[i] = image_buffer[i] | bit;
        n--;
        i++;
    }

    return e_success;
}

Status encode_size_to_lsb(int data, char *image_buffer)
{
    int bit;

    int i = 0, n = 31;
    while(i <= 31)
    {
        bit = (data >> n) & 1;

        image_buffer[i] = image_buffer[i] & 0xFE;

        image_buffer[i] = image_buffer[i] | bit;
        n--;
        i++;
    }

    return e_success;
}

Status read_and_validate_encode_args(char *argv[],EncodeInfo *encInfo)
{
    // to validate the input image file name

    char *a = strstr(argv[2], ".bmp");
    if(a == NULL)
    {
        printf("\033[1;33m.bmp is not present.\033[0m\n");
        return e_failure;
    }
    else if(*(a + 4) != '\0')
    {
        printf("\033[1;33mFile name is not valid\033[0m\n");
        return e_failure;
    }
    else if(a == argv[2])
    {
        printf("\033[1;33m.bmp is shouldn't present at first\033[0m\n");
        return e_failure;
    }
    else if(strchr(argv[2], ' '))
    {
        printf("\033[1;33m Space shouldn't be present\033[0m\n");
        return e_failure;
    }
    else
    {
        printf("\033[0;32mInput Source file is validated...\033[0m\n");
        encInfo -> src_image_fname = argv[2];
    }

    // To validate the input text file name
    char *b = strrchr(argv[3], '.');
    if(b == NULL)
    {
        printf("\033[1;33mNo extension found...!\033[0m\n");
        return e_failure;
    }
    else if(*(b + 1) == '\0')
    {
        printf("\033[1;33mExtension is empty\033[0m\n");
        return e_failure;
    }
    else if(b == argv[3])
    {
        printf("\033[1;33m(.) shouldn't present at first\033[0m\n");
        return e_failure;
    }
    else if(strchr(argv[3], ' '))
    {
        printf("\033[1;33mSpace shouldn't be present\033[0m\n");
        return e_failure;
    }
    else
    {
        printf("\033[0;32mSecret file name is validated...\033[0m\n");
        encInfo -> secret_fname = argv[3];
    }

    // To validate the output .bmp file

    if(argv[4] == NULL)
    {
        printf("\033[0;32mOutput .bmp file is Created\033[0m\n");
       encInfo -> stego_image_fname = "stego.bmp";
       return e_success;
    }
    else
    {
    char *c = strstr(argv[4], ".bmp");
    if(c == NULL)
    {
        printf("\033[1;33m.bmp is not present\033[0m\n");
        return e_failure;
    }
    else if(*(c + 4) != '\0')
    {
        printf("\033[1;33mFile name is not valid\033[0m\n");
        return e_failure;
    }
    else if(c == argv[4])
    {
        printf("\033[1;33m.bmp shouldn't present at first\033[0m\n");
        return e_failure;
    }
    else if(strchr(argv[4], ' '))
    {
        printf("\033[1;33mSpace shouldn't be present\033[0m\n");
        return e_failure;
    }
    else
    {
        printf("\033[0;32mOutput file is valid...\033[0m\n");
        encInfo -> stego_image_fname = argv[4];
        return e_success;
    }
    }
}

uint get_image_size_for_bmp(FILE *fptr_image)
{
    uint width, height;
    // Seek to 18th byte
    fseek(fptr_image, 18, SEEK_SET);

    // Read the width (an int)
    fread(&width, sizeof(int), 1, fptr_image);
    // printf("width = %u\n", width);

    // Read the height (an int)
    fread(&height, sizeof(int), 1, fptr_image);
    // printf("height = %u\n", height);

    rewind(fptr_image);

    // Return image capacity
    return width * height * 3;
}

uint get_file_size(FILE *fptr)
{
    fseek(fptr, 0, SEEK_END);
    uint secret_file_size = ftell(fptr);
    rewind(fptr);
    return secret_file_size;
}

Status copy_bmp_header(FILE *fptr_src_image, FILE *fptr_dest_image)
{
    char buffer[54];
    fread(buffer, 1, 54, fptr_src_image);

    fwrite(buffer, 1, 54, fptr_dest_image);

    printf("\033[1;32mHeader is copied...\033[0m\n");
    return e_success;
}

/* To check sufficient storage is there*/
Status check_capacity(EncodeInfo *encInfo)
{
    uint size_of_bmp = get_image_size_for_bmp(encInfo -> fptr_src_image);

    int len = strlen(encInfo -> magic_string);

    char *a = strrchr(encInfo -> secret_fname, '.');
    int size_of_secret_exten = strlen(a);

    uint size_of_secret_message = get_file_size(encInfo -> fptr_secret);

    uint required_size = (4 + len + 4 + size_of_secret_exten + 4 + size_of_secret_message) * 8;

    if(required_size <= size_of_bmp)
    {
        printf("\033[1;32mcheck capacity successed...\033[0m\n");
        return e_success;
    }
    else
    {
        // printf("Check capacity is failed\n");
        return e_failure;
    }

}

/* To open files */
Status open_files(EncodeInfo *encInfo)
{
    // Src Image file
    encInfo->fptr_src_image = fopen(encInfo->src_image_fname, "r");
    // Do Error handling
    if (encInfo->fptr_src_image == NULL)
    {
    	perror("\033[1;33mfopen");
    	fprintf(stderr, "\033[1;31mERROR: Unable to open file %s\033[0m\n", encInfo->src_image_fname);

    	return e_failure;
    }

    // Secret file
    encInfo->fptr_secret = fopen(encInfo->secret_fname, "r");
    // Do Error handling
    if (encInfo->fptr_secret == NULL)
    {
    	perror("\033[1;33mfopen");
    	fprintf(stderr, "\033[1;31mERROR: Unable to open file %s\033[0m\n", encInfo->secret_fname);

    	return e_failure;
    }

    // Stego Image file
    encInfo->fptr_stego_image = fopen(encInfo->stego_image_fname, "w");
    // Do Error handling
    if (encInfo->fptr_stego_image == NULL)
    {
    	perror("\033[1;33mfopen");
    	fprintf(stderr, "\033[1;31mERROR: Unable to open file %s\033[0m\n", encInfo->stego_image_fname);

    	return e_failure;
    }

    // No failure return e_success
    return e_success;
}

/* Encode Magic String length*/
Status encode_magic_string_len(int magic_string_len, EncodeInfo *encInfo)
{
    char buffer[32];
    fread(buffer, 1, 32, encInfo -> fptr_src_image);

    encode_size_to_lsb(magic_string_len, buffer);

    fwrite(buffer, 1, 32, encInfo -> fptr_stego_image);

    printf("\033[1;32mEncoding of magic string length is done...\033[0m\n");
    return e_success;
}

/* To Encode magic string itself */
Status encode_magic_string(const char *magic_string, EncodeInfo *encInfo)
{
    for(int i = 0; i <= (encInfo -> magic_string_len - 1); i++)
    {
        char buffer[8];
        fread(buffer, 1, 8, encInfo -> fptr_src_image);
        encode_byte_to_lsb(encInfo -> magic_string[i], buffer);
        fwrite(buffer, 1, 8, encInfo -> fptr_stego_image);
    }
    
    printf("\033[1;32mEncoding of magic string is done...\033[0m\n");
    return e_success;
}

/* To Encode secret file extn len*/
Status encode_secret_file_extn_len(int secret_file_extn_len, EncodeInfo *encInfo)
{
    char buffer[32];
    fread(buffer, 1, 32, encInfo -> fptr_src_image);
    encode_size_to_lsb(secret_file_extn_len, buffer);
    fwrite(buffer, 1, 32, encInfo -> fptr_stego_image);

    printf("\033[1;32mEncoding of secret file extension size is done...\033[0m\n");
    return e_success;
}

/* To encode secret file extn itself */
Status encode_secret_file_extn(const char *file_extn, EncodeInfo *encInfo)
{
    char buffer[8];
    int len = strlen(file_extn);
    for(int i = 0; i <= len - 1; i++)
    {
        fread(buffer, 1, 8, encInfo -> fptr_src_image);
        encode_byte_to_lsb(file_extn[i], buffer);
        fwrite(buffer, 1, 8, encInfo -> fptr_stego_image);
    }

    printf("\033[1;32mEncoding of secret file extension is done...\033[0m\n");
    return e_success;
}

/* To encode secret file size */
Status encode_secret_file_size(long file_size, EncodeInfo *encInfo)
{
    char buffer[32];
    fread(buffer, 1, 32, encInfo -> fptr_src_image);
    encode_size_to_lsb(file_size, buffer);
    fwrite(buffer, 1, 32, encInfo -> fptr_stego_image);

    printf("\033[1;32mEncoding of secret file size is done...\033[0m\n");
    return e_success;
}

/* To Encode secret file data */
Status encode_secret_file_data(EncodeInfo *encInfo)
{
    char ch;
    char buffer[8];

    while((ch = fgetc(encInfo -> fptr_secret)) != EOF)
    {
        fread(buffer, 1, 8, encInfo -> fptr_src_image);
        encode_byte_to_lsb(ch, buffer);
        fwrite(buffer, 1, 8, encInfo -> fptr_stego_image);
    }

    printf("\033[1;32mEncoding of secret file data is done...\033[0m\n");
    return e_success;
}

/* To copy the ramaining data */
Status copy_remaining_img_data(FILE *fptr_src, FILE *fptr_dest)
{
    int ch;
    while((ch=fgetc(fptr_src))!=EOF)
    {
        fputc(ch, fptr_dest);
    }

    printf("\033[1;32mRemaining data is copied...\033[0m\n");
    return e_success;
}

Status do_encoding(EncodeInfo *encInfo)
{
    if(open_files(encInfo) == e_failure)
    {
        printf("\n\033[1;31mFailed to open required files...\033[0m\n");
        return e_failure;
    }

    printf("Enter the magic string: ");
    scanf("%s", encInfo -> magic_string);

    Status capacity = check_capacity(encInfo);
    if(capacity == e_failure)
    {
        printf("\033[1;31mCheck capacity is failed...\033[0m\n");
        return e_failure;
    }

    if(copy_bmp_header(encInfo -> fptr_src_image, encInfo -> fptr_stego_image) == e_failure)
    {
        printf("\033[1;31mCopying of header is not done...\033[0m\n");
        return e_failure;
    }

    encInfo -> magic_string_len = strlen(encInfo -> magic_string);

    if(encode_magic_string_len(encInfo -> magic_string_len, encInfo) == e_failure)
    {
        printf("\033[1;31mEncoding of magic string length is failed...\033[0m\n");
        return e_failure;
    }

    if(encode_magic_string(encInfo -> magic_string, encInfo) == e_failure)
    {
        printf("\033[1;31mEncoding of magic string  is failed...\033[0m\n");
        return e_failure;
    }

    char *ret = strstr(encInfo -> secret_fname, ".");

    int len = strlen(ret);

    if(encode_secret_file_extn_len(len, encInfo) == e_failure)
    {
        printf("\033[1;31mEncoding of secret file extension is  failed...\033[0m\n");
        return e_failure;
    }

    if(encode_secret_file_extn(ret, encInfo) == e_failure)
    {
        printf("\033[1;31mEncoding of secret file extension is  failed...\033[0m\n");
        return e_failure;
    }

    encInfo -> size_secret_file = get_file_size(encInfo -> fptr_secret);

    if(encode_secret_file_size(encInfo -> size_secret_file, encInfo) == e_failure)
    {
        printf("\033[1;31mEncoding of secret file size is failed...\033[0m\n");
        return e_failure;
    }

    if(encode_secret_file_data(encInfo) == e_failure)
    {
        printf("\033[1;31mEncoding of secret file data is failed....\033[0m\n");
        return e_failure;
    }

    if(copy_remaining_img_data(encInfo -> fptr_src_image, encInfo -> fptr_stego_image) == e_failure)
    {
        printf("\033[1;31mCopying of remaining data is failed...\033[0m\n");
        return e_failure;
    }

    fclose(encInfo -> fptr_src_image);
    fclose(encInfo -> fptr_secret);
    fclose(encInfo -> fptr_stego_image);

    return e_success;
}