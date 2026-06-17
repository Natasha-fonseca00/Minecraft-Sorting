#include <stdio.h>
#include <stdlib.h>
#include "db.h"

static sqlite3 *g_db = NULL;

void db_init(const char *path) {
    if (sqlite3_open(path, &g_db) != SQLITE_OK) {
        fprintf(stderr, "Erro ao abrir banco: %s\n", sqlite3_errmsg(g_db));
        exit(1);
    }

    const char *sql =
        "CREATE TABLE IF NOT EXISTS items ("
        "  id        INTEGER PRIMARY KEY,"
        "  name      TEXT NOT NULL,"
        "  type      TEXT NOT NULL,"
        "  rarity    TEXT NOT NULL,"
        "  attack    REAL NOT NULL,"
        "  price     REAL NOT NULL,"
        "  image_url TEXT NOT NULL"
        ");";

    char *err = NULL;
    if (sqlite3_exec(g_db, sql, NULL, NULL, &err) != SQLITE_OK) {
        fprintf(stderr, "Erro ao criar tabela: %s\n", err);
        sqlite3_free(err);
        exit(1);
    }
}

void db_seed(void) {
    const char *check = "SELECT COUNT(*) FROM items;";
    sqlite3_stmt *stmt;
    sqlite3_prepare_v2(g_db, check, -1, &stmt, NULL);
    sqlite3_step(stmt);
    int count = sqlite3_column_int(stmt, 0);
    sqlite3_finalize(stmt);

    if (count > 0) return;

    const char *base = "https://minecraft.wiki/images/";

    struct { int id; const char *name; const char *type; const char *rarity; float attack; float price; const char *img; } seeds[] = {
        /* --- itens originais (nomes em portugues) --- */
        { 1, "Espada de Diamante",   "sword",    "rare",     7.0f,  320.0f, "Diamond_Sword_JE3_BE3.png"},
        { 2, "Espada de Netherita",  "sword",    "epic",     8.0f,  850.0f, "Netherite_Sword_JE2_BE2.png"},
        { 3, "Machado de Diamante",  "axe",      "rare",     9.0f,  380.0f, "Diamond_Axe_JE3_BE3.png"},
        { 4, "Arco",                 "bow",      "common",   6.0f,   90.0f, "Bow_JE2_BE1.png"},
        { 5, "Besta",                "crossbow", "uncommon", 6.5f,  150.0f, "Crossbow.png"},
        { 6, "Tridente",             "trident",  "epic",     9.0f,  700.0f, "thumb/Trident.png/160px-Trident.png"},
        { 7, "Espada de Ferro",      "sword",    "common",   6.0f,   80.0f, "Iron_Sword_JE2_BE2.png"},
        { 8, "Picareta de Diamante", "pickaxe",  "rare",     5.0f,  290.0f, "Diamond_Pickaxe_JE3_BE3.png"},
        { 9, "Espada de Ouro",       "sword",    "uncommon", 4.0f,   60.0f, "Golden_Sword_JE3_BE2.png"},
        {10, "Escudo",               "shield",   "uncommon", 0.0f,  110.0f, "Shield_JE2_BE1.png"},
        {11, "Espada de Madeira",    "sword",    "common",   4.0f,   15.0f, "Wooden_Sword_JE2_BE2.png"},
        {12, "Espada de Pedra",      "sword",    "common",   5.0f,   30.0f, "Stone_Sword_JE2_BE2.png"},
        {13, "Machado de Ferro",     "axe",      "common",   7.0f,  180.0f, "Iron_Axe_JE5_BE2.png"},
        {14, "Machado de Pedra",     "axe",      "common",   7.0f,   40.0f, "Stone_Axe_JE2_BE2.png"},
        {15, "Machado de Ouro",      "axe",      "uncommon", 5.0f,   70.0f, "Golden_Axe_JE3_BE2.png"},
        {16, "Machado de Netherita", "axe",      "epic",    10.0f,  950.0f, "Netherite_Axe_JE2_BE2.png"},
        {17, "Picareta de Ferro",    "pickaxe",  "common",   4.0f,  140.0f, "Iron_Pickaxe_JE3_BE2.png"},
        {18, "Picareta de Pedra",    "pickaxe",  "common",   3.0f,   35.0f, "Stone_Pickaxe_JE2_BE2.png"},
        {19, "Picareta de Netherita","pickaxe",  "epic",     6.0f,  800.0f, "Netherite_Pickaxe_JE3_BE2.png"},
        {20, "Pa de Ferro",          "shovel",   "common",   3.5f,   60.0f, "Iron_Shovel_JE3_BE2.png"},
        {21, "Pa de Diamante",       "shovel",   "rare",     5.5f,  220.0f, "Diamond_Shovel_JE3_BE3.png"},
        {22, "Machado de Madeira",   "axe",      "common",   5.0f,   20.0f, "Wooden_Axe_JE2_BE2.png"},
        {23, "Pederneira",           "tool",     "common",   0.0f,   50.0f, "Flint_and_Steel_JE4_BE2.png"},
        {24, "Perola do Fim",        "tool",     "uncommon", 0.0f,  120.0f, "Ender_Pearl_JE3_BE2.png"},
        {25, "Totem da Imortalidade","tool",     "epic",     0.0f, 1200.0f, "Totem_of_Undying_JE2_BE2.png"},
    };

    const int total = sizeof(seeds) / sizeof(seeds[0]);

    const char *sql =
        "INSERT INTO items (id, name, type, rarity, attack, price, image_url) "
        "VALUES (?, ?, ?, ?, ?, ?, ?);";

    for (int i = 0; i < total; i++) {
        sqlite3_stmt *ins;
        sqlite3_prepare_v2(g_db, sql, -1, &ins, NULL);
        sqlite3_bind_int(ins,  1, seeds[i].id);
        sqlite3_bind_text(ins, 2, seeds[i].name,   -1, SQLITE_STATIC);
        sqlite3_bind_text(ins, 3, seeds[i].type,   -1, SQLITE_STATIC);
        sqlite3_bind_text(ins, 4, seeds[i].rarity, -1, SQLITE_STATIC);
        sqlite3_bind_double(ins, 5, (double)seeds[i].attack);
        sqlite3_bind_double(ins, 6, (double)seeds[i].price);

        char image_url[512];
        snprintf(image_url, sizeof(image_url), "%s%s", base, seeds[i].img);
        sqlite3_bind_text(ins, 7, image_url, -1, SQLITE_TRANSIENT);

        sqlite3_step(ins);
        sqlite3_finalize(ins);
    }

    printf("Banco populado com %d itens.\n", total);
}

sqlite3 *db_get_handle(void) {
    return g_db;
}
