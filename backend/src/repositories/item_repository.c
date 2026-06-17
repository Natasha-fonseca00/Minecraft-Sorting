#include <stdio.h>
#include <string.h>
#include "item_repository.h"
#include "../db/db.h"

void item_repository_find_all(Item *out, int *count) {
    *count = 0;
    sqlite3 *db = db_get_handle();

    const char *sql = "SELECT id, name, type, rarity, attack, price, image_url FROM items;";
    sqlite3_stmt *stmt;

    if (sqlite3_prepare_v2(db, sql, -1, &stmt, NULL) != SQLITE_OK) {
        fprintf(stderr, "Erro ao preparar query: %s\n", sqlite3_errmsg(db));
        return;
    }

    while (sqlite3_step(stmt) == SQLITE_ROW) {
        Item *item = &out[*count];
        item->id     = sqlite3_column_int(stmt, 0);
        strncpy(item->name,      (const char *)sqlite3_column_text(stmt, 1), sizeof(item->name) - 1);
        strncpy(item->type,      (const char *)sqlite3_column_text(stmt, 2), sizeof(item->type) - 1);
        strncpy(item->rarity,    (const char *)sqlite3_column_text(stmt, 3), sizeof(item->rarity) - 1);
        item->attack = (float)sqlite3_column_double(stmt, 4);
        item->price  = (float)sqlite3_column_double(stmt, 5);
        strncpy(item->image_url, (const char *)sqlite3_column_text(stmt, 6), sizeof(item->image_url) - 1);
        (*count)++;
    }

    sqlite3_finalize(stmt);
}
