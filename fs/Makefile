CC := gcc

LIBUV_PREFIX := $(shell brew --prefix libuv)
FLAGS := -I$(LIBUV_PREFIX)/include -L$(LIBUV_PREFIX)/lib -luv

main: main.c write_fn.c
	$(CC) main.c write_fn.c $(FLAGS)
