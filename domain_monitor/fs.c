#include<stdlib.h>
#include<stdio.h>
#include<uv.h>
#include<string.h>

#include"monitor.h"

struct file_ctx {
    char *file_name;
    uv_buf_t *buf;
};

char *compute_file_path(char *dest, const char *dir, const char* file_name) {
   size_t dir_len = strlen(dir);
   size_t file_len = strlen(file_name);
   size_t full_len = dir_len + file_len + 2; // 1 for \0 un the end, second 1 for Slash

   dest = calloc(full_len, sizeof(char));

   int res = snprintf(dest, full_len, "%s/%s", dir, file_name);

   if(res < 0) {
       printf("Error comoposing path Bro\n");
       return NULL;
   }

   return dest;
}

void on_scan_domain_dir(uv_fs_t *req) {
    if(req->result < 0) {
        printf("There is an error with opening dir %s\n", req->path);
        return;
    }
    
    int scandir_res = 1;
    do {
        uv_dirent_t entity;//const char* name; uv_dirent_type_t type; INDSIDE
        char *file_path;

        scandir_res = uv_fs_scandir_next(req, &entity);

        if (scandir_res == UV_EOF) break;
        if (scandir_res != 0) { fprintf(stderr, "scandir_next: %s\n", uv_strerror(scandir_res)); break; }
        if (entity.type != UV_DIRENT_FILE) continue;   // skip dirs/links

        file_path = compute_file_path(file_path, req->path, entity.name);

        uv_fs_t *open_req = malloc(sizeof(uv_fs_t));
        uv_fs_open(req->loop, open_req, file_path, O_RDONLY, 0, on_domain_file_open);
        printf("Entity path %s\n", file_path);
    } while(scandir_res != UV_EOF);

}

void on_domain_file_open(uv_fs_t *req) {
    if(req->result < 0) {
        printf("Cannot open file %s\n", req->path);
        return;
    }    

    uv_fs_t *read_req = malloc(sizeof(uv_fs_t));

    size_t file_name_len = strlen(req->path) + 1;
    struct file_ctx *ctx = malloc(sizeof(struct file_ctx));
    ctx->buf = malloc(sizeof(uv_buf_t));            // ONE buf struct
    ctx->buf->base = malloc(4096);                  // actual bytes
    ctx->buf->len = 4096;
    ctx->file_name = calloc(file_name_len, sizeof(char));
    memcpy(ctx->file_name, req->path,file_name_len);

    read_req->data = (void*)ctx;
    uv_fs_read(req->loop, read_req, req->result, ctx->buf, 1, 0, on_domain_file_read);

    uv_fs_req_cleanup(req);
    free(req);
}

void on_file_close(uv_fs_t *req) {
    uv_fs_req_cleanup(req);
    free(req);
}

void on_domain_file_read(uv_fs_t *req) {
    if(req->result < 0) {
        printf("Cannot open file %s\n", req->path);
        return;
    }

    struct file_ctx *ctx = (struct file_ctx*)req->data;
    printf("file Read! %s\n", ctx->file_name);

    size_t domain_actual_len = strlen(ctx->buf->base);
    char *domain = calloc(domain_actual_len, sizeof(char));
    memcpy(domain,ctx->buf->base,domain_actual_len);
    domain[domain_actual_len-1] = '\0'; // exchanged \r to \0

    printf("Domain to look up is %s\n", domain);

    uv_fs_t *close_req = malloc(sizeof(uv_fs_t));
    check_domain(req->loop, domain, domain_actual_len);
    uv_fs_close(req->loop, close_req, req->result, on_file_close); 

    uv_fs_req_cleanup(req);
    free(req);
}

