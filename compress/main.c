#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "compress.h"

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

    fseek(file, 0, SEEK_END);
    long size = ftell(file);
    rewind(file);

    char* text = malloc((size + 1) * sizeof(char));
    fread(text, 1, size, file);
    text[size] = '\0';

    printf("-----------text:%s\n", text);
    for (size_t i = 0; i < strlen(text); i++) {
        unsigned char byte = (unsigned char)text[i];
        printf("%d ", byte);
    }


    FILE *file2 = fopen("output.txt", "w");  // "w" = write mode
    if (file2 == NULL) {
        perror("Error opening file");
        return 1;
    }

    fprintf(file2, text);
    fclose(file2);  // Always close when done

    if (text == NULL) {
        perror("Memory allocation failed");
        fclose(file);
        return 1;
    }

    char* bwt_code = bwt_compress(text, size);
    printf("bwt: \n%s\n size:%ld\n", bwt_code, strlen(bwt_code));

    size+=1;
    char* rle_code_frombwt = bwt_to_rle(bwt_code, size);
    printf("\nrle from bwt:\n%s\nsize:%ld\n", rle_code_frombwt, strlen(rle_code_frombwt));

    int* mtf_code = move_to_front(bwt_code, size);

    printf("\nmove to front:\n");
    for (long i = 0; i < size; i++) {
        printf("%d", mtf_code[i]);
    }
    printf("\n");


    free(rle_code_frombwt);
    free(bwt_code);
    free(text);
    free(mtf_code);
    fclose(file);

    return 0;
}
