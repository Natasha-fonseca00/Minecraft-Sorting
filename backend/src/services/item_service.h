#ifndef ITEM_SERVICE_H
#define ITEM_SERVICE_H

#include "../models/item.h"

void item_service_get_items(
    const char *sort_by,
    const char *order,
    Item *out,
    int *count
);

#endif
