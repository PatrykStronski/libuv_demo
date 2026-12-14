#include<stdio.h>
#include<stdlib.h>
#include<uv.h>

static char *DIR_TO_READ = "./to_read";

typedef struct {
    uv_loop_t *loop;      
} ctx_t;

void on_scan_dir(uv_fs_t *req) {
    if(req->result < 0) {
        fprintf(stderr, "Write error: %s\n", uv_strerror((int)req->result));
        return;
    }

   uv_dirent_t dir;

   while(uv_fs_scandir_next(req, &dir) != UV_EOF) {
       printf("file name: %s\n", dir.name);
   }
}


int main() {
    uv_loop_t *loop = malloc(sizeof(uv_loop_t));
    uv_fs_t *req = malloc(sizeof(uv_fs_t));
    ctx_t *ctx = malloc(sizeof(ctx_t));

    ctx->loop = loop;
    req->data = ctx;

    uv_loop_init(loop);

    uv_fs_scandir(loop, req, DIR_TO_READ, 0, on_scan_dir);

    uv_run(loop, UV_RUN_DEFAULT);
    uv_loop_close(loop);

    free(loop);
    uv_fs_req_cleanup(req);
    free(req);
    free(ctx);
}
