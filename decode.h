#ifndef DECODE_H
#define DECODE_H

#include "types.h"
#include <stdio.h>

typedef struct _DecodeInfo
{
    /* Input stego image */
    char *stego_image_fname;
    FILE *fptr_stego_image;

    /* Output secret file */
    char secret_fname[32];
    FILE *fptr_secret;

    /* Magic string buffer */
    char magic[32];
    uint file_extn_size;
    char file_extn[10];
    long secret_file_size;
    char data_buffer[8];

} DecodeInfo;



Status read_and_validate_decode_args(char *argv[], DecodeInfo *decInfo);

Status do_decoding(DecodeInfo *decInfo);

Status open_decode_files(DecodeInfo *decInfo);

Status decode_magic_string(DecodeInfo *decInfo);

Status decode_byte_from_lsb(char *image_buffer, char *data);

Status decode_size_from_lsb(uint *size, DecodeInfo *decInfo);

Status decode_file_extn(DecodeInfo *decInfo);

Status decode_secret_file_size(DecodeInfo *decInfo);

Status decode_secret_file_data(DecodeInfo *decInfo);

Status skip_bmp_header(FILE *fptr);

#endif
