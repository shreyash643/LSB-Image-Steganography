#include <stdio.h>
#include <string.h>
#include "types.h"
#include "decode.h"



Status do_decoding(DecodeInfo *decInfo)
{
    if (open_decode_files(decInfo) == e_failure)
        return e_failure;

    skip_bmp_header(decInfo->fptr_stego_image);

    if (decode_magic_string(decInfo) == e_failure)
        return e_failure;

    if (decode_size_from_lsb(&decInfo->file_extn_size, decInfo) == e_failure)
        return e_failure;

    if (decode_file_extn(decInfo) == e_failure)
        return e_failure;

    if (decode_secret_file_size(decInfo) == e_failure)
        return e_failure;

    if (decode_secret_file_data(decInfo) == e_failure)
        return e_failure;

    return e_success;
}
Status read_and_validate_decode_args(char *argv[], DecodeInfo *decInfo)
{
    if (strstr(argv[2], ".bmp"))
    {
        decInfo->stego_image_fname = argv[2];
        printf(BLUE"Stego image accepted 👍\n"RESET);
    }
    else
    {
        printf(RED"Error: Stego image must be .bmp ⛔\n"RESET);
        return e_failure;
    }

    return e_success;
}

Status open_decode_files(DecodeInfo *decInfo)
{
    
    decInfo->fptr_stego_image = fopen(decInfo->stego_image_fname, "r");
    if (decInfo->fptr_stego_image == NULL)
    {
        printf(RED"Unable to open stego image ⛔\n"RESET);
        return e_failure;
    }

    return e_success;
}



Status skip_bmp_header(FILE *fptr)
{
    fseek(fptr, 54, SEEK_SET);
    return e_success;
}


Status decode_byte_from_lsb(char *image_buffer, char *data)
{
    char ch = 0;
    for (int i = 0; i < 8; i++)
    {
        ch |= ((image_buffer[i] & 1) << i);
    }
    *data = ch;
    return e_success;
}


Status decode_magic_string(DecodeInfo *decInfo)
{
    printf(YELLOW"Enter Magic String to verify: "RESET);
    scanf(" %[^\n]", decInfo->magic);   // user input magic string

    int len = strlen(decInfo->magic);
    char decoded;

    for (int i = 0; i < len; i++)
    {
        fread(decInfo->data_buffer, 1, 8, decInfo->fptr_stego_image);
        decode_byte_from_lsb(decInfo->data_buffer, &decoded);

        if (decoded != decInfo->magic[i])
        {
            printf(RED"⛔ Magic string mismatch! \n"RESET);
            return e_failure;
        }
    }

    printf(BLUE"Magic string matched successfully 👍\n"RESET);
    return e_success;
}

Status decode_size_from_lsb(uint *size, DecodeInfo *decInfo)
{
    unsigned char buffer[32];
    fread(buffer, 1, 32, decInfo->fptr_stego_image);

    uint val = 0;

    for (int i = 0; i < 32; i++)
    {
        val |= ((buffer[i] & 1) << i);
    }

    *size = val;
    return e_success;
}


Status decode_file_extn(DecodeInfo *decInfo)
{
    for (int i = 0; i < decInfo->file_extn_size; i++)
    {
        fread(decInfo->data_buffer, 1, 8, decInfo->fptr_stego_image);
        decode_byte_from_lsb(decInfo->data_buffer, &decInfo->file_extn[i]);
    }

    decInfo->file_extn[decInfo->file_extn_size] = '\0';
    printf(BLUE"Decoded file extension: %s\n"RESET, decInfo->file_extn);

    return e_success;
}


Status decode_secret_file_size(DecodeInfo *decInfo)
{
    uint size;
    decode_size_from_lsb(&size, decInfo);
    decInfo->secret_file_size = size;

    printf(BLUE"Decoded secret file size: %ld\n"RESET, decInfo->secret_file_size);
    return e_success;
}



Status decode_secret_file_data(DecodeInfo *decInfo)
{
    /* final output filename */
    sprintf(decInfo->secret_fname, "decoded%s", decInfo->file_extn);

    /* open file */
    decInfo->fptr_secret = fopen(decInfo->secret_fname, "wb");
    if (decInfo->fptr_secret == NULL)
    {
        printf(RED"Unable to create output file\n"RESET);
        return e_failure;
    }

    char ch;

    for (int i = 0; i < decInfo->secret_file_size; i++)
    {
        fread(decInfo->data_buffer, 1, 8, decInfo->fptr_stego_image);
        decode_byte_from_lsb(decInfo->data_buffer, &ch);
        fwrite(&ch, 1, 1, decInfo->fptr_secret);
    }

    printf(BLUE"Secret file extracted: %s\n"RESET, decInfo->secret_fname);
    return e_success;
}


