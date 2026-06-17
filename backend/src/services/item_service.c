#include <string.h>
#include "item_service.h"
#include "../repositories/item_repository.h"

static void bubble_sort(Item *items, int count, const char *sort_by, int desc) {
    for (int i = 0; i < count - 1; i++) {
        for (int j = 0; j < count - 1 - i; j++) {
            int should_swap;
            if (sort_by && strcmp(sort_by, "price") == 0) {
                float a = items[j].price, b = items[j + 1].price;
                should_swap = desc ? (a < b) : (a > b);
            } else if (sort_by && strcmp(sort_by, "name") == 0) {
                int cmp = strcmp(items[j].name, items[j + 1].name);
                should_swap = desc ? (cmp < 0) : (cmp > 0);
            } else {
                float a = items[j].attack, b = items[j + 1].attack;
                should_swap = desc ? (a < b) : (a > b);
            }

            if (should_swap) {
                Item tmp     = items[j];
                items[j]     = items[j + 1];
                items[j + 1] = tmp;
            }
        }
    }
}

void item_service_get_items(
    const char *sort_by,
    const char *order,
    Item *out,
    int *count
) {
    item_repository_find_all(out, count);

    if (sort_by && sort_by[0] != '\0') {
        int desc = (order && strcmp(order, "desc") == 0) ? 1 : 0;
        bubble_sort(out, *count, sort_by, desc);
    }
}
