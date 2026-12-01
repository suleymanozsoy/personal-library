#include "database.h"
#include <sqlite3.h>
#include <stdlib.h>


struct Database
{
   
    sqlite3 *connection;

};


Database *database_open(const char *path)
{
    if (path == NULL)
        return NULL;

    Database *db = malloc(sizeof(Database));

    if (db == NULL)
        return NULL;

    db->connection = NULL;

    if (sqlite3_open(path, &db->connection) != SQLITE_OK)
    {
        if (db->connection != NULL)
            sqlite3_close(db->connection);

        free(db);
        return NULL;
    }

    int result = sqlite3_exec(
        db->connection,
        "PRAGMA foreign_keys = ON;",
        NULL,
        NULL,
        NULL);

    if (result != SQLITE_OK)
    {
        sqlite3_close(db->connection);
        free(db);
        return NULL;
    }

    return db;
}

void database_close(Database *db)
{
    if (db == NULL)
        return;

    sqlite3_close(db->connection);

    free(db);
}

bool database_init_schema(Database *db)
{
    if (db == NULL || db->connection == NULL)
        return false;

    const char *sql =

        "CREATE TABLE IF NOT EXISTS books ("
        "book_id INTEGER PRIMARY KEY,"
        "title TEXT NOT NULL,"
        "author TEXT,"
        "isbn TEXT UNIQUE,"
        "total_pages INTEGER NOT NULL "
        "CHECK(total_pages > 0),"
        "current_page INTEGER NOT NULL DEFAULT 0 "
        "CHECK(current_page >= 0 "
        "AND current_page <= total_pages),"
        "quantity INTEGER NOT NULL DEFAULT 1 "
        "CHECK(quantity >= 0),"
        "status INTEGER NOT NULL DEFAULT 0"
        ");"

        "CREATE TABLE IF NOT EXISTS reading_logs ("
        "log_id INTEGER PRIMARY KEY,"
        "book_id INTEGER NOT NULL,"
        "date TEXT NOT NULL,"
        "start_page INTEGER NOT NULL "
        "CHECK(start_page >= 0),"
        "end_page INTEGER NOT NULL "
        "CHECK(end_page > start_page),"
        "FOREIGN KEY (book_id) "
        "REFERENCES books(book_id) "
        "ON DELETE RESTRICT"
        ");";

    int result = sqlite3_exec(db->connection,sql,NULL,NULL,NULL);

    return result == SQLITE_OK;
}
