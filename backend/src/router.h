#ifndef ROUTER_H
#define ROUTER_H

#include "../lib/mongoose.h"

void router_handle(struct mg_connection *c, int ev, void *ev_data);

#endif
