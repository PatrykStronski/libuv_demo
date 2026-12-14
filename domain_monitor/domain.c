#include<stdlib.h>
#include<stdio.h>
#include<uv.h>

#include"monitor.h"

void check_domain(uv_loop_t *loop, const char *domain, const size_t domain_len) {
    uv_getaddrinfo_t *resolver = malloc(sizeof(uv_getaddrinfo_t));
    struct addrinfo hints;
    memset(&hints, 0, sizeof(hints));
    hints.ai_family = PF_INET;
    hints.ai_socktype = SOCK_STREAM;
    hints.ai_protocol = IPPROTO_TCP;
    hints.ai_flags = AI_CANONNAME; 

    printf("Check_domain %s\n", domain);

    int r = uv_getaddrinfo(loop, resolver, on_resolved, domain, "443", &hints);

    if (r) {
        fprintf(stderr, "getaddrinfo call error %s\n", uv_err_name(r));
    }
}

void on_resolved(uv_getaddrinfo_t *resolver, int status, struct addrinfo *res) {
    if(status != 0) {
        printf("Domain does not exist\n");
        return;
    }

    char *addr = calloc(17, sizeof(char));
    uv_ip4_name((struct sockaddr_in*) res->ai_addr, addr,16);
    printf("\nAddress for %s is: %s\n", res->ai_canonname, addr);

    size_t canonname_len = strlen(res->ai_canonname) + 1;
    size_t addr_len = strlen(addr) + 1;

    domain_record *rec = malloc(sizeof(domain_record));
    rec->domain_str_size = canonname_len;
    rec->domain = calloc(canonname_len, sizeof(char));
    memcpy(rec->domain, res->ai_canonname, canonname_len);

    rec->ip_size = addr_len;
    rec->ip = calloc(addr_len, sizeof(char));
    memcpy(rec->ip, addr, addr_len);

    rec->is_active = 1;

    write_to_csv(rec);
}
