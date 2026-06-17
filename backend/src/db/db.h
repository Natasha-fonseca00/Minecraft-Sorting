#ifndef DB_H
#define DB_H

#include "../../lib/sqlite3.h"

void     db_init(const char *path);
void     db_seed(void);
sqlite3 *db_get_handle(void);

#endif
