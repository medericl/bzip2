CC = gcc
CFLAGS = -Wall -Werror -Wextra -std=c99 -pedantic -Wvla -g -fsanitize=address

SRC = bwt.c
OBJS = bwt.o

all : main

main :$(OBJS)

clean :
	$(RM) *.o main
