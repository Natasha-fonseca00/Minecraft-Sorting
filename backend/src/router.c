#include <string.h>
#include "router.h"
#include "controllers/item_controller.h"

void router_handle(struct mg_connection *c, int ev, void *ev_data) {
    if (ev != MG_EV_HTTP_MSG) return;

    struct mg_http_message *hm = (struct mg_http_message *)ev_data;

    if (mg_match(hm->uri, mg_str("/api/items"), NULL) &&
        mg_match(hm->method, mg_str("GET"), NULL)) {
        item_controller_get_items(c, hm);
    } else {
        mg_http_reply(c, 404,
            "Content-Type: application/json\r\n"
            "Access-Control-Allow-Origin: *\r\n",
            "{\"error\":\"not found\"}");
    }
}
