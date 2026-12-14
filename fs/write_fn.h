#ifndef WRITE_FN_H
#define WRITE_FN_H

#include<uv.h>

void on_write(uv_fs_t *req);
void on_read(uv_fs_t *req);
void on_open(uv_fs_t *req);

#endif
