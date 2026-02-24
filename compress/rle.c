#include "compress.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>


char* bwt_to_rle(char* bwt_code, size_t size)
{
    for (size_t i = 0; i < size - 3; i++) {
        if (bwt_code[i] == bwt_code[i + 1] && bwt_code[i] == bwt_code[i+2]) {
            int nb = 1;
            char rep = bwt_code[i];
            while (i < size - 1 && bwt_code[i] == bwt_code[i+1]) {
                bwt_code[i] = '\0';
                nb++;
                i++;
            }
            bwt_code[i-2] = '#';
            bwt_code[i-1] = nb + '0';
            bwt_code[i] = rep;
        }
    }
    
    char* res = calloc((size + 1), sizeof(char));
    size_t j = 0;
    for (size_t i = 0; i < size; i++) {
        if (bwt_code[i] != '\0') {
            res[j] = bwt_code[i];
            j+=1;
        }
    }

    return res;
}
