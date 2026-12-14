#include<stdlib.h>
#include<stdio.h>
#include<uv.h>

#include"monitor.h"

static char DIR_TO_READ[] = "./domains";

/*
 * the program aims to take the domains from files in ./domains
 * read what is inside
 * check whether the domain from the file exists
 * write everything to the separate file report.csv 
*/
int main() {
    uv_fs_t *req = malloc(sizeof(uv_fs_t));
    uv_loop_t *loop = uv_default_loop();

    uv_fs_scandir(loop, req, DIR_TO_READ, 0, on_scan_domain_dir);
    printf("Before Running!\n");
    uv_run(loop, UV_RUN_DEFAULT);

    uv_fs_req_cleanup(req);
    free(req);

    return 0;
}
