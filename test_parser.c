#include <stdio.h>
#include <stdlib.h>
#include "parser.h"

int main() {
    char* inputString;
    int length;

    printf("vvedite virazhenie:\n");
    input(&inputString, &length);
        
    
    format(inputString, &length);
           
    printf("formated:\n%s\n", inputString);

    free(inputString);
    return 0;
}