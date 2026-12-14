#include<stdlib.h>
#include<stdio.h>
#include<uv.h>

static int should_carry_on;

void stupid_counting(uv_idle_t *handle) {
    if (!should_carry_on) {
        printf("\nDONE, no more stupid counting!\n");
        uv_idle_stop(handle);
    }
    long int i = (long int)handle->data;

    printf("STarting with: %ld\n", i);

    i++;
    if( i % 500 == 0 ) printf("i is %ld\n", i);

    handle->data = (void *)i;

}

void after_timeout(uv_timer_t *req) {
    should_carry_on = 0;
    printf("STOP!");
    uv_timer_stop(req);
}

int main() {
    should_carry_on = 1;
    uv_loop_t *loop = uv_default_loop();

    uv_timer_t timer_req;
    uv_timer_init(loop,&timer_req);
    uv_timer_start(&timer_req, after_timeout, 400, 0);

    uv_idle_t idler;

    idler.data = 0;
    uv_idle_init(loop, &idler);
    uv_idle_start(&idler, stupid_counting);

    uv_run(loop, UV_RUN_DEFAULT);
    return 0;
}
