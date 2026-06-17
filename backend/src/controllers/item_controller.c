#include <stdio.h>
#include <string.h>
#include "item_controller.h"
#include "../services/item_service.h"

void item_controller_get_items(struct mg_connection *c, struct mg_http_message *hm) {
    char sort_by[32] = {0};
    char order[16]   = {0};

    mg_http_get_var(&hm->query, "sort_by", sort_by, sizeof(sort_by));
    mg_http_get_var(&hm->query, "order",   order,   sizeof(order));

    Item items[64];
    int count = 0;
    item_service_get_items(
        sort_by[0] != '\0' ? sort_by : NULL,
        order[0]   != '\0' ? order   : NULL,
        items,
        &count
    );

    char body[16384];
    int  pos = 0;
    pos += snprintf(body + pos, sizeof(body) - pos, "[");

    for (int i = 0; i < count; i++) {
        if (i > 0) pos += snprintf(body + pos, sizeof(body) - pos, ",");
        pos += snprintf(body + pos, sizeof(body) - pos,
            "{"
            "\"id\":%d,"
            "\"name\":\"%s\","
            "\"type\":\"%s\","
            "\"rarity\":\"%s\","
            "\"attack\":%g,"
            "\"price\":%g,"
            "\"image_url\":\"%s\""
            "}",
            items[i].id,
            items[i].name,
            items[i].type,
            items[i].rarity,
            items[i].attack,
            items[i].price,
            items[i].image_url
        );
    }

    pos += snprintf(body + pos, sizeof(body) - pos, "]");

    mg_http_reply(c, 200,
        "Content-Type: application/json\r\n"
        "Access-Control-Allow-Origin: *\r\n",
        "%s", body);
}
