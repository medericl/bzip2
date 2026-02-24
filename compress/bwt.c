#include "compress.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static void print_matrix(char **matrix, size_t len)
{
    for (size_t i = 0; i < len; i++) {
        for (size_t j = 0; j < len; j++) {
            if (matrix[i][j] == '\n')
                printf("n");
            else
                printf("%c", matrix[i][j]);
        }
        printf("\n");
    }
}

static void print_matrix2(char **matrix, size_t len)
{
    for (size_t i = 0; i < len; i++) {
        for (size_t j = 0; j < len; j++) {
            if (matrix[i][j] == '\n')
                printf("n");
            if (j == len - 1)
                printf("|%c|", matrix[i][j]);
            else
                printf("%c", matrix[i][j]);
        }
        printf("\n");
    }
}


static void free_matrix(char **matrix, size_t len)
{
    for (size_t j = 0; j < len; j++) {
        free(matrix[j]);
    }
    free(matrix);
}

static char *decal(char *original, size_t len)
{
    char *decal = malloc((len + 1) * sizeof(char));
    strcpy(decal, original);

    char tmp = original[len - 1];

    for (size_t i = len - 1; i > 0; i--) {
        decal[i] = decal[i - 1];
    }
    decal[0] = tmp;
    decal[len] = '\0';

    return decal;
}

static char** all_rotations(char* text, size_t len)
{

    char **matrix = calloc(len, sizeof(char*));
    text[len - 1] = '$';
    text[len] = '\0';
    matrix[0] = text;

    for (size_t i = 1; i < len; i++) {
        matrix[i] = decal(matrix[i-1], len);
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

static char* code(char** matrix, size_t len)
{
    char *res = calloc(len + 1, sizeof(char));
    for (size_t i = 0; i < len; i++) {
        res[i] = matrix[i][len - 1];
    }
    return res;
}

char* bwt_compress(char* text, size_t size)
{
    int print = 0;
    size_t len = size + 1;
    char* input = malloc((len + 1) * sizeof(char));
    strcpy(input, text);
    input[len - 1] = '$';
    input[len] = '\0';

    char** matrix = all_rotations(input, len);
    if (print) {
        printf("all rotations:\n");
        print_matrix(matrix, len);
        printf("\nlexicographic order:\n");
    }

    lexico_order(matrix, len);
    if (print) {
        print_matrix2(matrix, len);
        printf("\n");
    }

    char* res = code(matrix, len);
    free_matrix(matrix, len);
    return res;
}
