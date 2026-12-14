#include<uv.h>

#ifndef MONITOR_H
#define MONITOR_H

typedef struct {
    char *domain;
    char *ip;
    size_t domain_str_size;
    size_t ip_size;
    int is_active; // 0 if not active, 1 if active
} domain_record;

// ------- fs part ---------
void on_scan_domain_dir(uv_fs_t *req);
void on_domain_file_open(uv_fs_t *req);
void on_domain_file_read(uv_fs_t *req);

// ------- domain part ---------
void check_domain(uv_loop_t *loop, const char *domain, const size_t domain_len);
void on_resolved(uv_getaddrinfo_t *resolver, int status, struct addrinfo *res);

// ------- report part ---------
void write_to_csv(domain_record *rec);

#endif
