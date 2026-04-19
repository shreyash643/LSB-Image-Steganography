#include<stdio.h>
#include<string.h>
#include <stdlib.h>
#include"types.h"
#include"encode.h"

Status read_and_validate_encode_args(char *argv[], EncodeInfo *encInfo)
{
    if(strstr(argv[2], ".bmp") != NULL)
    {
        printf(GREEN".bmp is present 👍\n"RESET);
        encInfo -> src_image_fname = argv[2];
    }
    else
    {
        printf(RED".bmp is Not present ⛔\n"RESET);
        return e_failure;
    }


    if(strstr(argv[3], ".txt") != NULL)
    {
        printf(GREEN".txt is present 👍 \n"RESET);
        encInfo -> secret_fname = argv[3];
    }
    else
    {
        printf(RED".txt is Not present ⛔\n"RESET);
        return e_failure;
    }


     if(strstr(argv[4], ".bmp") != NULL)
    {
        printf(GREEN"stego.bmp is present 👍\n"RESET);
        encInfo -> stego_image_fname = argv[4];
    }
    else
    {
         encInfo -> stego_image_fname = "stego.bmp";
    }


    return e_success;

}



Status do_encoding(EncodeInfo *encInfo)
{
    if(open_files(encInfo) == e_success)
    {
        printf(GREEN"All the files are opened successfully 👍 \n"RESET);
    }
    else 
    {
        printf(RED"Files are Not opened ⛔\n"RESET);
        return e_failure;
    }

   if(check_capacity(encInfo)==e_success)
    {
      printf(GREEN"check capacity is successfully 👍\n"RESET);
    }
   else
    {
      printf(RED"Check capacity is un-successful ❌\n"RESET);
      return e_failure;
    }

    if(copy_bmp_header(encInfo->fptr_src_image, encInfo-> fptr_stego_image)==e_success)
    {
        printf(BLUE"Header copied successfully 👍\n"RESET);
    }
    else 
    {
        printf(RED"Header does not copied ❌\n"RESET);
        return e_failure;
    }

    if(encode_magic_string(encInfo)== e_success)
    {
        printf(BLUE"Magic string encoded successfully 👍\n"RESET);
    }
    else
    {
        printf(RED"Magic string is Not encoded ⛔\n"RESET);
        return e_failure;
    }

    char *ext = strchr(encInfo->secret_fname, '.'); 
    int  size = strlen(ext); 

    if(encode_size_to_lsb(size, encInfo) == e_success)
    {
        printf(BLUE"Size of extension encoded successfully 👍\n"RESET);
    }
    else
    {
        printf(RED"Size of extn not encoded ⛔\n"RESET);
        return e_failure;
    }


    if(encode_secret_file_extn(ext, encInfo) == e_success)
    {
        printf(BLUE"Secret file extension encoded succesfully 👍 \n"RESET);
    }
    else
    {
        printf(RED"Secret file extension Not encoded ❌ \n"RESET);
        return e_failure;
    }
    
    if(encode_secret_file_size(encInfo->size_secret_file, encInfo) == e_success)
    {
        printf(BLUE"Secret file size encoded successfully 👍\n"RESET);
    }
    else
    {
        printf(RED"Sercert file Size encoded failed ❌\n"RESET);
        return e_failure;
    }

    if(encode_secret_file_data(encInfo) == e_success)
    {
        printf(BLUE"Secret file data encoded successfully 👍\n"RESET);
    }
    else
    {
        printf(RED"Secret file data Not encoded ❌\n"RESET);
        return e_failure;
    }

    if(copy_remaining_img_data(encInfo->fptr_src_image, encInfo->fptr_stego_image) == e_success)
    {
        printf(WHITE"Remaining Data is copied successfully 👍\n"RESET);
    }
    else 
    {
        printf(RED"Remaining Data is Not copied ❌\n"RESET);
        return e_failure;
    }

    return e_success;
}


Status open_files(EncodeInfo *encInfo)
{
    /* open source image in binary mode */
    encInfo->fptr_src_image = fopen(encInfo->src_image_fname, "r");
    if (encInfo->fptr_src_image == NULL)
    {
        printf(RED"Source image file not found ❌\n"RESET);
        return e_failure;
    }

    /* open secret text file in binary mode */
    encInfo->fptr_secret = fopen(encInfo->secret_fname, "r");
    if (encInfo->fptr_secret == NULL)
    {
        printf(RED"Secret file not found ❌\n"RESET);
        fclose(encInfo->fptr_src_image);
        return e_failure;
    }

    /* open output stego file in binary mode */
    encInfo->fptr_stego_image = fopen(encInfo->stego_image_fname, "w");
    if (encInfo->fptr_stego_image == NULL)
    {
        printf(RED"Unable to create stego image ❌\n"RESET);
        fclose(encInfo->fptr_src_image);
        fclose(encInfo->fptr_secret);
        return e_failure;
    }

    return e_success;
}



Status check_capacity(EncodeInfo *encInfo)
{
    encInfo->image_capacity = get_image_size_for_bmp(encInfo->fptr_src_image);

    encInfo->size_secret_file = get_file_size(encInfo-> fptr_secret);

    printf(YELLOW"Enter the Magic String : "RESET);
    scanf(" %[^\n]",encInfo->magic);

    if(encInfo->image_capacity > (strlen(encInfo->magic)*8+32+32+32+encInfo -> size_secret_file *8))
    return e_success;
    else
    {
        printf(RED"Image Capacity Failed ❌\n"RESET);
        return e_failure;
    }
}


uint get_file_size(FILE *fptr)
{
    fseek(fptr, 0, SEEK_END);
    return ftell(fptr);
}

uint get_image_size_for_bmp(FILE *fptr_image)
{
    uint width, height;

    fseek(fptr_image, 18, SEEK_SET);
    fread(&width, 4, 1, fptr_image);
    fread(&height, 4, 1, fptr_image);

    fseek(fptr_image, 54, SEEK_SET);  

    return width * height * 3;
}



Status copy_bmp_header(FILE *fptr_src_image, FILE *fptr_dest_image)
{
    rewind(fptr_src_image);

    char buffer[54];
    
    fread(buffer, 54, 1,fptr_src_image);
    fwrite(buffer, 54, 1, fptr_dest_image);


    return e_success;
}


Status encode_magic_string(EncodeInfo *encInfo)
{
    if(encode_data_to_image(encInfo->magic, strlen(encInfo->magic) ,encInfo) == e_success)
    {
        printf(BLUE"Magic string is encoded 👍\n"RESET);
        return e_success;
    }
    else
    {
        printf(RED"Magic string is Not encoded ❌\n"RESET);
        return e_failure;
    }
}

Status encode_data_to_image(char *data, int size, EncodeInfo *encInfo)
{
    for(int i=0;i<size;i++)
    {
    fread(encInfo->image_data, 8, 1, encInfo->fptr_src_image);
    encode_byte_to_lsb(data[i], encInfo->image_data);
    fwrite(encInfo->image_data, 8, 1, encInfo -> fptr_stego_image);
    }
    return e_success;
}

Status encode_byte_to_lsb(char data, char *image_buffer)
{
    for(int i=0;i<8;i++)
    {
        image_buffer[i]=(image_buffer[i] & 0xFE) | ((data & (1 << i)) >> i);
    }
}

Status encode_size_to_lsb(int size,  EncodeInfo *encInfo)
{
    char buffer[32];

    fread(buffer, 32, 1, encInfo->fptr_src_image);

    for(int i=0;i<32;i++)
    {
        buffer[i]=(buffer[i] & 0xFE) | ((size & (1 << i)) >> i);
    }

    fwrite(buffer, 32, 1, encInfo->fptr_stego_image);

    return e_success;

}

Status encode_secret_file_extn(char *file_extn, EncodeInfo *encInfo)
{
    if(encode_data_to_image(file_extn, strlen(file_extn), encInfo) == e_success)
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
    encode_size_to_lsb(file_size, encInfo);
    return e_success;
}

Status encode_secret_file_data(EncodeInfo *encInfo)
{
    char buffer[encInfo->size_secret_file];
    rewind(encInfo->fptr_secret);
    fread(buffer, encInfo->size_secret_file, 1, encInfo->fptr_secret);

    encode_data_to_image(buffer, encInfo->size_secret_file, encInfo);

    return e_success;
}

Status copy_remaining_img_data(FILE *fptr_src, FILE *fptr_dest)
{
    char ch;

    while(fread(&ch, 1, 1, fptr_src)==1)
    {
        fwrite(&ch, 1, 1, fptr_dest);
    }

    return e_success;    
}