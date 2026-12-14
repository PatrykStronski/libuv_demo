COMPILER := gcc
LIBUV_PREFIX := $(shell brew --prefix libuv)
FLAGS := -I$(LIBUV_PREFIX)/include -L$(LIBUV_PREFIX)/lib -luv

debug: main.c fs.c domain.c csv.c
	$(COMPILER) main.c fs.c domain.c csv.c $(FLAGS) -g -o domain_monitor.out

all: main.c fs.c domain.c csv.c
	$(COMPILER) main.c fs.c domain.c csv.c $(FLAGS) -o domain_monitor.out
