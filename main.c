#include <stdio.h>
#include <string.h>
#include "encode.h"
#include "types.h"
#include "decode.h"

// Function prototype to check whether operation is encode or decode
OperationType check_operation_type(char *);

int main(int argc, char *argv[])
{
    // Check for ENCODING operation
    // argc >= 4 ensures minimum required arguments are passed
    // argv[1] should be "-e"
    if (argc >= 4 && check_operation_type(argv[1]) == e_encode)
    {
        // Declare structure variable for encoding information
        EncodeInfo enc_info;

        // Validate encoding arguments
        if (read_and_validate_encode_args(argv, &enc_info) == e_failure)
        {
            // Print error message if arguments are invalid
            printf("ERROR: Invalid encoding arguments\n");

            // Show correct usage for encoding
            printf("Usage:\n");
            printf("./a.out -e <source.bmp> <secret.txt> <output.bmp>\n");

            // Exit program with failure
            return 1;
        }

        // Perform encoding operation
        if (do_encoding(&enc_info) == e_failure)
        {
            // Print error if encoding fails
            printf("ERROR: Encoding failed\n");
            return 1;
        }

        // Print success message after encoding completes
        printf("Encoding successful\n");
    }

    // Check for DECODING operation
    // argc >= 3 ensures minimum required arguments are passed
    // argv[1] should be "-d"
    else if (argc >= 3 && check_operation_type(argv[1]) == e_decode)
    {
        // Declare structure variable for decoding information
        DecodeInfo dec_info;

        // Validate decoding arguments
        if (read_and_validate_decode_args(argv, &dec_info) == e_failure)
        {
            // Print error message if arguments are invalid
            printf("ERROR: Invalid decoding arguments\n");

            // Show correct usage for decoding
            printf("Usage:\n");
            printf("./a.out -d <stego.bmp> <decoded.txt>\n");

            // Exit program with failure
            return 1;
        }

        // Perform decoding operation
        if (do_decoding(&dec_info) == e_failure)
        {
            // Print error if decoding fails
            printf("ERROR: Decoding failed\n");
            return 1;
        }

        // Print success message after decoding completes
        printf("Decoding successful\n");
    }

    // If command line arguments are incorrect
    else
    {
        // Print error message for invalid input
        printf("ERROR: Invalid command line arguments\n");

        // Show correct usage for both encoding and decoding
        printf("Usage:\n");
        printf("Encoding : ./a.out -e <source.bmp> <secret.txt> <output.bmp>\n");
        printf("Decoding : ./a.out -d <stego.bmp> <decoded.txt>\n");

        // Exit program with failure
        return 1;
    }

    // Return success status to operating system
    return 0;
}

// Function to determine operation type based on command line argument
OperationType check_operation_type(char *symbol)
{
    // Compare argument with "-e"
    if (strcmp(symbol, "-e") == 0)
    {
        // Return encode operation type
        return e_encode;
    }

    // Compare argument with "-d"
    else if (strcmp(symbol, "-d") == 0)
    {
        // Return decode operation type
        return e_decode;
    }

    // If neither encode nor decode, return unsupported
    return e_unsupported;
}
