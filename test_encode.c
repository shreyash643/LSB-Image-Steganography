#include <stdio.h>
#include<string.h>
#include "encode.h"
#include"decode.h"
#include "types.h"

int main(int argc, char *argv[])
{
    if(check_operation_type(argv)==e_encode)
    {
        printf(YELLOW"You have choosed Encoding \n"RESET);
        EncodeInfo encInfo;
        if(read_and_validate_encode_args(argv, &encInfo)==e_success)
        {
            printf(BLUE"Read and validate is successfull done 👍\n"RESET);

            if(do_encoding(&encInfo) == e_success)
            {
                printf(MAGENTA"Encoding is successfully done 👍\n"RESET);
            }
            else
            {
                printf(RED"Encoding is un-successfull 😢\n"RESET);
                return e_failure;
            }

        }
        else
        {
            printf(RED"Read and validate is Not successfull 😢\n"RESET);
            return e_failure;
        }
    }
    else if(check_operation_type(argv)==e_decode)
    {
            printf(BLUE"Read and validate is successfully done 👍\n"RESET);

        DecodeInfo dncInfo;
        if(read_and_validate_decode_args(argv,&dncInfo)==e_success)
        {
            printf(BLUE"Read and validate is successfully done 👍\n"RESET);

            if(do_decoding(&dncInfo)==e_success)
            {
              printf(MAGENTA"Decoding is successfully done 👍\n"RESET);

               
            }
            else
            {
                printf(RED"Decoding is un-successfull 😢\n"RESET);

                 return e_failure;
            }
        }
        else
        {
            printf(RED"Read and validate is Not successfull 😢\n"RESET);
            return e_failure;
        }
    }
    else
    {
        printf(MAGENTA"👉Pass correct arfgument\n"RESET);
        printf(MAGENTA"👉./a.out -e beautiful.bmp secret.txt --> for encoding\n"RESET);
        printf(MAGENTA"👉./a.out -d stego.bmp --> for decoding\n"RESET);
         return e_failure;
    }
    return e_success;

}

OperationType check_operation_type(char *argv[])
{
     if(strcmp(argv[1], "-e")==0)
        return e_encode;
     else if(strcmp(argv[1], "-d")==0)
        return e_decode;
     else
        return e_unsupported;
}
