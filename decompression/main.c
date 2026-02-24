#include <stdio.h>
#include <stdlib.h>
#include "bwt.h"

int main(int argc, char** argv)
{
    if (argc != 2) {
        fprintf(stderr, "ERROR: Wrong number of arguments\n");
        return 1;
    }

    FILE *file = fopen(argv[1], "r");
    if (file == NULL) {
        fprintf(stderr, "ERROR: invalid file\n");
        return 1;
    }

    char* text = bwt_decompress(file);
    printf("decompressed file: \n%s\n", text);

    free(text);
    fclose(file);

    return 0;
}
