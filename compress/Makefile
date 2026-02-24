CC = gcc
CFLAGS = -Wall -Werror -Wextra -std=c99 -pedantic -Wvla -g -fsanitize=address

SRC = bwt.c move_to_front.c rle.c
OBJS = bwt.o move_to_front.o rle.o

all : main

main :$(OBJS)

clean :
	$(RM) *.o main
