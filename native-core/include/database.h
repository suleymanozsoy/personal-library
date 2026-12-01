#ifndef DATABASE_H
#define DATABASE_H

#include <stdbool.h>
#include "book.h"
#include "library.h"

typedef struct Database Database;

Database *database_open(const char *path);

void database_close(Database *db);

bool database_init_schema(Database *db);

bool database_insert_book(Database *db, Book *book);

Library *database_load_books(Database *db);

#endif

