#pragma once
#include <stdio.h>

// bwt.c
char* bwt_compress(char* text, size_t size);

// move_to_front.c
int *move_to_front(char* btw_code, size_t size);

// rle.c
char* bwt_to_rle(char* bwt_code, size_t size);
