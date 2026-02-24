#include "bwt.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static void print_matrix(char **matrix, size_t len, size_t index)
{
    for (size_t i = 0; i < len; i++) {
        for (size_t j = 0; j < len; j++) {
            if (matrix[i][j] == '\0')
                printf("0");
            else if (matrix[i][j] == '\n')
                printf("n");
            else
                printf("%c", matrix[i][j]);
        }
        if (i == index) {
            printf("   <--");
        }

        printf("\n");
    }
    printf("\n");
}

static void free_matrix(char **matrix, size_t len)
{
    for (size_t i = 0; i < len; i++) {
        free(matrix[i]);
    }
    free(matrix);
}

static char** init_matrix(size_t len)
{
    char** matrix = calloc(len, sizeof(char*));
    for (size_t i = 0; i < len; i++) {
        matrix[i] = calloc(len + 1, sizeof(char));
    }
    return matrix;
}

static void lexico_order(char** matrix, size_t len)
{
    char* mark_matrix = calloc(len, sizeof(int));
    for (size_t u = 0; u < len; u++) {
        mark_matrix[u] = 0;
    }
    for (size_t i = 0; i < len; i+=1) {
        size_t min = i;
        for (size_t j = i + 1; j < len; j+=1) {
            for (size_t u = j; u < len; u++) {
                mark_matrix[u] = 1;
            }

            for (size_t k = 0; k < len; k += 1) {
                if (matrix[min][k] < matrix[j][k] && mark_matrix[j] == 1) {
                    mark_matrix[j] = 0;
                }
                if (matrix[min][k] > matrix[j][k] && mark_matrix[j] == 1) {
                    mark_matrix[min] = 0;
                    min = j;
                }
            }
        }
        char* tmp = matrix[min];
        matrix[min] = matrix[i];
        matrix[i] = tmp;
    }
    free(mark_matrix);
}

static void create_matrix(char** matrix, char* code, size_t len, char print)
{
    for (size_t k = len; k > 0; k--) {
        for (size_t i = 0; i < len; i ++) {
            matrix[i][k - 1] = code[i];
        }
        if (print)
            print_matrix(matrix, len, 1000);
        lexico_order(matrix, len);
    }
}


static char* retrieve(char** matrix, size_t len, int print)
{
    size_t index = 0;
    while (index < len && matrix[index][len-1] != '$') {
        index+=1;
    }

    size_t len_res = len - 1;
    char* res = malloc((len_res + 1) * sizeof(char));
    for (size_t i = 0; i < len_res; i++) {
        res[i] = matrix[index][i];
    }
    res[len_res] = '\0';
    if (print)
        print_matrix(matrix, len, index);
    free_matrix(matrix, len);
    return res;
}

char* bwt_decompress(FILE* file)
{
    char print = 1;
    fseek(file, 0, SEEK_END);        // to know the size of the file
    size_t len = ftell(file);
    rewind(file);

    char *code = calloc((len + 1), sizeof(char));
    if (!code) {
        perror("malloc");
        fclose(file);
        return code;
    }


    if (!fgets(code, len + 1, file)) {  // read the code
        perror("fgets");
        fclose(file);
        return code;
    }

    if (print) {
        printf("the code:\n%s\n\n", code);
    }

    char** matrix = init_matrix(len);

    create_matrix(matrix, code, len, print);

    free(code);
    return retrieve(matrix, len, print);
}
