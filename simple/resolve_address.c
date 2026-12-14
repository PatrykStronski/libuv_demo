#include<stdlib.h>
#include<stdio.h>
#include<uv.h>

void on_close(struct uv_handle_s *handle) {
    printf("Closing Gtrqcefully\n");
    free(handle);
}

void on_connect(struct uv_connect_s *request, int status) {
    if (status < 0) {
        fprintf(stderr, "New connection error %s\n", uv_strerror(status));
        // error!
        return;
    }

    printf("Connected\n");
    uv_close((uv_handle_t *)request->handle, on_close);
    free(request);
}

void on_resolved(uv_getaddrinfo_t *resolver, int status, struct addrinfo *res) {
    if(status<0) {
        printf("DOMAIN DOES NOT EXIST");
        return;
    }

    char *addr = calloc(17, sizeof(char));
    uv_ip4_name((struct sockaddr_in*) res->ai_addr, addr,16);
    printf("\nAddress is: %s\n", addr);
    
    uv_connect_t *connection_req = malloc(sizeof(uv_connect_t));
    uv_tcp_t *socket = malloc(sizeof(uv_tcp_t));

    uv_tcp_init(uv_default_loop(), socket);

    uv_tcp_connect(connection_req, socket, res->ai_addr, on_connect);

    free(addr);
    uv_freeaddrinfo(res);
}

int main(int argc, char **argv) {
    if(argc < 2) {
        printf("Too little arguments. Provide website addresses to resolve.");
        return 1;
    }

    uv_loop_t *loop = uv_default_loop();

    struct addrinfo hints;
    hints.ai_family = PF_INET;
    hints.ai_socktype = SOCK_STREAM;
    hints.ai_protocol = IPPROTO_TCP;
    hints.ai_flags = 0;

    uv_getaddrinfo_t resolver;
    int r = uv_getaddrinfo(loop, &resolver, on_resolved, argv[1], "443", &hints);

    if (r) {
        fprintf(stderr, "getaddrinfo call error %s\n", uv_err_name(r));
        return 1;
    }

    return uv_run(loop, UV_RUN_DEFAULT);
}
