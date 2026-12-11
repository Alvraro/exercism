#include "reverse_string.h"
#include <stdlib.h>
#include <string.h>

char *reverse(const char *value)
{
     char* reversed = (char*) calloc(strlen(value), sizeof(char));

    for(int i=0; i<(int)strlen(value); ++i)
        reversed[i] = value[strlen(value)-i-1];
    
    return reversed;
}