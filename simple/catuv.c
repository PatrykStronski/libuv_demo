#include<stdio.h>
#include<stdlib.h>
#include<uv.h>

static char buffer[1024];
static uv_buf_t iov;
static uv_fs_t open_req, read_req, write_req;

void on_read(uv_fs_t *req);

void on_write(uv_fs_t *req) {
    if(req->result < 0) {
        fprintf(stderr, "Write error: %s\n", uv_strerror((int)req->result));
        return;
    }

    uv_fs_read(uv_default_loop(), &read_req, open_req.result, &iov, 1, -1, on_read);
}

void on_close(uv_fs_t *req) {
    printf("The file is closing Brother!");
}

void on_read(uv_fs_t *req) {
    if(req->result < 0) {
        fprintf(stderr, "Read error: %s\n", uv_strerror(req->result));
        return;
    }

    if(req->result == 0) {
        uv_fs_t close_req;
        uv_fs_close(uv_default_loop(), &close_req, open_req.result, on_close);
        return;
    }

    iov.len = req->result;
    uv_fs_write(uv_default_loop(), &write_req, 1, &iov, 1, -1, on_write);
}

void on_open(uv_fs_t *req) {
    if(req->result < 0) {
        fprintf(stderr, "error opening file: %s\n", uv_strerror((int)req->result));
        return;
    }

    iov = uv_buf_init(buffer, sizeof(buffer));
    uv_fs_read(uv_default_loop(), &read_req, req->result,&iov, 1, -1, on_read);
}

int main(int argc, char **argv) {
    if(argc < 2) {
        printf("too little arguments passed");
        return 0;
    }

    uv_fs_open(uv_default_loop(), &open_req, argv[1], O_RDONLY, 0, on_open);
    uv_run(uv_default_loop(), UV_RUN_DEFAULT);

    uv_fs_req_cleanup(&open_req);
    uv_fs_req_cleanup(&read_req);
    uv_fs_req_cleanup(&write_req);
    return 0;
}
