COMPILER := gcc
LIBUV_PREFIX := $(shell brew --prefix libuv)
FLAGS := -I$(LIBUV_PREFIX)/include -L$(LIBUV_PREFIX)/lib -luv

hello_world: hello_world.c 
	$(COMPILER) hello_world.c $(FLAGS) -o hello_world.out

idle: idle.c
	$(COMPILER) idle.c $(FLAGS) -o idle.out

catuv: catuv.c
	$(COMPILER) catuv.c $(FLAGS) -o catuv.out

read_multiple: read_multiple.c
	$(COMPILER) read_multiple.c $(FLAGS) -o read_mupltiple.out

resolve_address: resolve_address.c
	$(COMPILER) resolve_address.c $(FLAGS) -o resolve_address.out

timeout: timeout.c
	$(COMPILER) timeout.c $(FLAGS) -o timeout.out
