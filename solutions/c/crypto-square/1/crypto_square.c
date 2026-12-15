#define DEBUG 0

#include "crypto_square.h"
#include <string.h>
#include <stdlib.h>
#include <math.h>

#ifdef DEBUG
#include <stdio.h>
#endif

char *ciphertext(const char *input)
{
    int input_length = (int) strlen(input);

    if(input_length == 0)
    {
        return (char*) calloc(1, sizeof(char));
    }

    char* normalized = (char*) calloc(input_length + 1, sizeof(char));
    
    // Normalize
    int j = 0;
    for(int i=0; i<input_length; ++i)
    {
        char next = input[i];
        if(next >= 'A' && next <= 'Z')
            next = next - 'A' + 'a';
        
        if((next >= 'a' && next <= 'z') || (next >= '0' && next <= '9'))
            normalized[j++] = next;
    }

    #ifdef DEBUG
    {        
        printf("Normalized:\n%s\n", normalized);
    }
    #endif

    int normalized_size = (int) strlen(normalized);
    if (normalized_size == 0)
    {
        return (char *)calloc(1, sizeof(char));
    }

    // Calculate rectangle's size
    int c = normalized_size;
    int curr_c = c;
    int r = 1;
    int curr_r = r;
    for (curr_c = 1; curr_c <= normalized_size; ++curr_c)
    {
        curr_r = (int) ceilf(normalized_size / (float) curr_c);
        if((curr_r * curr_c >= normalized_size) && (curr_c >= curr_r) && (curr_c - curr_r <= 1))
        {
            r = curr_r;
            c = curr_c;
            break;
        }
    }

    // Fill rectangle
    char** rectangle = (char**) calloc(r, sizeof(char*));
    for(int row=0; row<r; ++row)
        rectangle[row] = (char*) calloc(c + 1, sizeof(char));

    int i = 0;
    for(int row=0; row<r; ++row)
    {
        for(int col=0; col<c; ++col)
        {
            if(i < normalized_size)
                rectangle[row][col] = normalized[i++];
            else
                rectangle[row][col] = ' ';            
        }
    }

    #ifdef DEBUG
    {
        printf("Rectangle:\n");
        for (int row = 0; row < r; ++row)
        {
            for (int col = 0; col < c; ++col)
            {
                printf("%c", rectangle[row][col]);
            }
            printf("\n");
        }
    }
    #endif

    // Code
    char *ciphered = (char*) calloc(c * (r + 1), sizeof(char));
    i = 0;
    for(int col=0; col<c; ++col)
    {
        for(int row=0; row<r; ++row)
        {
            ciphered[i++] = rectangle[row][col];
        }

        // Separator
        if(col != c-1)
            ciphered[i++] = ' ';
    }

    free(normalized);
    normalized = NULL;

    for(int row=0; row<r; ++row)
    {
        free(rectangle[row]);
        rectangle[row] = NULL;
    }
    free(rectangle);
    rectangle = NULL;
    
    return ciphered;
}