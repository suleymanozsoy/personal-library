#ifndef DATABASE_H
#define DATABASE_H

#include <stdbool.h>

typedef struct Database Database;

Database *database_open(const char *path);

void database_close(Database *db);

bool database_init_schema(Database *db);

#endif

