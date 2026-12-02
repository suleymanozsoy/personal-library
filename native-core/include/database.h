#ifndef DATABASE_H
#define DATABASE_H

#include <stdbool.h>
#include "book.h"
#include "library.h"
#include "reading_history.h"

typedef struct Database Database;

Database *database_open(const char *path);

void database_close(Database *db);

bool database_init_schema(Database *db);

bool database_insert_book(Database *db, Book *book);

Library *database_load_books(Database *db);

bool database_set_book_progress(Database *db,Book *book,int32_t new_page);

bool database_record_reading(Database *db,Book *book,const char *date,int32_t end_page);

ReadingHistory *database_load_reading_history(Database *db,Book *book);

#endif

