#ifndef ITEM_CONTROLLER_H
#define ITEM_CONTROLLER_H

#include "../../lib/mongoose.h"

void item_controller_get_items(struct mg_connection *c, struct mg_http_message *hm);

#endif
