#include<stdlib.h>
#include<stdio.h>
#include<uv.h>

int counter = 0; //32 bit guaranteed

void wait_a_lil(uv_idle_t *handle) {
    counter++;

    if(counter % 100000 == 0) {
        printf("%d...\n", counter/100000);
    }

    if(counter >= 10e5) {
        printf("Counter reached:%d\n", counter);
        uv_idle_stop(handle);
    }
}

int main() {
    uv_idle_t idler;

    uv_idle_init(uv_default_loop(), &idler);
    uv_idle_start(&idler, wait_a_lil);

    printf("Indling...\n");

    uv_run(uv_default_loop(),UV_RUN_DEFAULT);
    uv_loop_close(uv_default_loop());

    return 0;
}
