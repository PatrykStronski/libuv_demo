#include<stdlib.h>
#include<stdio.h>
#include<uv.h>

#include"monitor.h"

static int REPORT_FD = -1; //when closed becomes -1
static int WRITING_STATUS = 0; // tells how many processes are writing the file. If goes to 0 the file can be closed;
static char *REPORT_FILE_PATH = "./report.csv";

struct write_ctx {
    char *entry;
    size_t size;
};

void on_report_close(uv_fs_t *req) {
    printf("FILE: %s has been closed!\n", REPORT_FILE_PATH);
    uv_fs_req_cleanup(req);
    free(req);
}

void on_write(uv_fs_t *req) {
    WRITING_STATUS--;
    printf("file written!\n");

    if(WRITING_STATUS == 0) {
        printf("Closing file...\n");
        uv_fs_t *close_req = malloc(sizeof(uv_fs_t));
        uv_fs_close(uv_default_loop(), close_req, req->result, on_report_close); 
    } else {
        printf("File still in progress\n");
    }

    uv_fs_req_cleanup(req);
    free(req);
}

struct write_ctx *prepare_entry(domain_record *rec) {
    size_t entry_len = rec->domain_str_size + rec->ip_size + 4; // 2 ; one \n and one \0
    char *entry = calloc(entry_len, sizeof(char));

    snprintf(entry, entry_len, "%s;%s;%d\n", rec->domain, rec->ip, rec->is_active);
    
    struct write_ctx *ctx = malloc(sizeof(struct write_ctx));
    ctx->entry=entry;
    ctx->size = strlen(entry);;

    return ctx;
}

void on_report_file_open(uv_fs_t *req) {
    if(req->result < 0) {
        printf("Error while opening reprot file\n");
        return;
    }

    REPORT_FD = req->result;

    struct write_ctx *ctx = (struct write_ctx *)req->data;
    uv_fs_t *write_req = malloc(sizeof(uv_fs_t));
    uv_buf_t buf = { ctx->entry, ctx->size };
    uv_fs_write(uv_default_loop(), write_req, REPORT_FD, &buf, 1, -1, on_write);
}


void write_to_csv(domain_record *rec) {
    WRITING_STATUS++;
    struct write_ctx *entry = prepare_entry(rec);

    printf("%s\n", entry->entry);
    if(REPORT_FD < 0) { // it means file is not opened yet
        uv_fs_t *open_req = malloc(sizeof(uv_fs_t));
        open_req->data = (void*)entry;
        uv_fs_open(uv_default_loop(), open_req, REPORT_FILE_PATH, O_WRONLY | O_CREAT | O_APPEND, 0644, on_report_file_open);
        goto free;
    }

    uv_fs_t *write_req = malloc(sizeof(uv_fs_t));
    uv_buf_t buf = { entry->entry, entry->size };
    uv_fs_write(uv_default_loop(), write_req, REPORT_FD, &buf, 1, -1, on_write);

free:
    free(rec->domain);
    free(rec->ip);
    free(rec);
}



