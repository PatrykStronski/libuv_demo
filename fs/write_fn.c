#include<stdio.h>
#include<stdlib.h>
#include<uv.h>
#include"write_fn.h"

void on_write(uv_fs_t *req) {
    if(req->result < 0) {
        fprintf(stderr, "Write error: %s\n", uv_strerror((int)req->result));
        return;
    }

    uv_fs_read(uv_default_loop(), &read_req, open_req.result, &iov, 1, -1, on_read);
}

void on_read(uv_fs_t *req) {
    if(req->result < 0) {
        fprintf(stderr, "Read error: %s\n", uv_strerror(req->result));
        return;
    }

    if(req->result == 0) {
        uv_fs_t close_req;
        uv_fs_close(uv_default_loop(), &close_req, open_req.result, NULL);
        return;
    }

    iov.len = req->result;
    uv_fs_write(uv_default_loop(), &write_req, 1, &iov, 1, -1, on_write);
}

void on_open(uv_fs_t *req) {
    assert(req == &open_req);

    if(req->resul < 0) {
        fprintf(stderr, "error opening file: %s\n", uv_strerror((int)req->result));
        return;
    }

    iov = uv_buf_init(buffer, sizeof(buffer));
    uv_fs_read(uv_default_loop(), &read_req, req->result,&iov, 1, -1, on_read);
}
