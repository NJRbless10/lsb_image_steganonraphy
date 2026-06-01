// #include <stdio.h>
// #include "encode.h"
// #include<string.h>
// #include "types.h"


// /* Check operation type */


// OperationType check_operation_type(char *argv[])  // implement in main.c
// {
//    if(strcmp(argv[1], "-e")==0)
//    {
//         return e_encode; // if it is for encoding return 0
//    }
//    else if(strcmp(argv[1], "-d")==0)
//    {
//         return e_decode;  // if it is for decoding return 1
//    }     
//    else
//    {
//         return e_unsupported; // if it is unsupported return 2
//    }        
// }
// int main(int argc, char *argv[])
// {
//     EncodeInfo encInfo;         // here struct is accessed using variable encInfo
//     //DecodeINfo decInfo;
//     uint img_size;

//     int ret=check_operation_type(argv);  // why &argv is used here because argv is array of pointers and function parameter is pointer to pointer

//     if(ret==0)     // if it returns 0 it is for encoding, but argc count should be atleast 3 or 4
//     {
//         if(argc>=4)
//         {
//             if(read_and_validate_encode_args(argv, &encInfo) == e_success)
//             {
//                 if(do_encoding(&encInfo) == e_success)
//                 {

//                 }
//                 else
//                 {
//                     printf("Error");
//                 }
//             }
//             else
//             {
//                 printf("Error");
//             }
//         }
//         else
//         {
//             printf("Error");
//         }

//     }
//     else if(ret==1)
//     {
//         // read_and_validate_decode_args(&argv, &decInfo); //       need to be implemented in decode.h
//     }
//     else
//     {
//         //  error messages need to be printed
//         return 0;
//     }



//     return 0;
// }



#include <stdio.h>
#include "encode.h"
#include "types.h"
#include <string.h>
#include "decode.h"



OperationType check_operation_type(char *argv[])
{
    if(strcmp(argv[1],"-e")==0) //if second argument is -e 
     {
        return e_encode; //return e_encode
     }
     else if(strcmp(argv[1],"-d")==0) // return second argument is -d
     {
        return e_decode; // return e_decode
     }
     else
     {
        return e_unsupported;
     }
 }  

int main(int argc,char *argv[])
{
   if(argc < 3)
   {
      printf("Error : Give sufficient argument pass\n");
      printf("----------------------------------------\n");
      printf("-------------FOR ENCODING----------------\n");
      printf("./a.out -e <source_image_file> <secret_file> <output_image(optional)>\n");
      printf("----------------------------------------\n");

      printf("\n");
      printf("----------------------------------------\n");
      printf("-------------FOR DECODING----------------\n");
      printf("./a.out -d <output_image_file>  <output_file(optional)>\n");
      printf("----------------------------------------\n");

      return 0;

   }
    
   
     int ret=check_operation_type(argv);
     if(ret==0) //if return is encode 
     {
      if((argc == 4) || (argc == 5)) //it must have 4 or more parameters
      {
         EncodeInfo encInfo;
         if(read_and_validate_encode_args(argv,&encInfo)==e_success) //validate
         {
            do_encoding(&encInfo);// call encoding
         }
         else
         {
            printf("Error : Read and validate fail\n");
         }
      }
      else
      {
         printf("Error : give sufficient arguments\n");
      }
     }
     else if(ret==1) //return decode
     {
        if((argc == 3) || (argc == 4))
        {
         DecodeInfo decInfo;
         if (read_and_validate_decode_args(argv,&decInfo)==e_success) //call decode validation
         {
            //printf("\nsucces");
            do_decoding(&decInfo); //call decode function
         }
         else
         {
            printf("Error : Read and validate fail\n");
         }
        }
        else
        {
          printf("Error : give sufficient arguments\n"); 
        }
     }
     else
     {
         printf("Error : give sufficient arguments\n");
     }

    return 0;
}