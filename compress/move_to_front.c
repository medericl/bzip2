#include "compress.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static void decal(char* string, size_t index)
{
    char buff = string[index];
    for (int i = index; i > 0; i--) {
        string[i] = string[i-1];
    }
    string[0] = buff;
}

static int find(char* ascii_table, char c)
{
    for (size_t i = 0; i < 128; i++) {
        if (ascii_table[i] == c) {
            return i;
        }
    }
    return -1;
}

int* move_to_front(char* btw_code, size_t size)
{
    char* ascii_table = malloc(128 * sizeof(char));
    for (int i = 0; i < 128; i++) {
        ascii_table[i] = (char)i;
    }

    int* res = malloc((size + 1)* sizeof(int));

    for (size_t i = 0; i < size; i++) {
        int index = find(ascii_table, btw_code[i]);
        if (index ==  -1) {
            fprintf(stderr, "character not found");
        }
        else
        {
            res[i] = index;
            decal(ascii_table, index);
        }
    }

    free(ascii_table);

    return res;
}
