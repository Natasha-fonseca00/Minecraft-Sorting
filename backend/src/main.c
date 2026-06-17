#include <stdio.h>
#include "db/db.h"
#include "router.h"

#define PORT "8080"

int main(void) {
    db_init("data/market.db");
    db_seed();

    struct mg_mgr mgr;
    mg_mgr_init(&mgr);

    if (mg_http_listen(&mgr, "http://0.0.0.0:" PORT, router_handle, NULL) == NULL) {
        fprintf(stderr, "Erro ao iniciar servidor na porta %s\n", PORT);
        return 1;
    }

    printf("Servidor rodando em http://localhost:%s\n", PORT);

    for (;;) {
        mg_mgr_poll(&mgr, 1000);
    }

    mg_mgr_free(&mgr);
    return 0;
}
