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

    int result = sqlite3_exec(db->connection, sql, NULL, NULL, NULL);

    return result == SQLITE_OK;
}

bool database_insert_book(Database *db, Book *book)
{
    if (db == NULL || db->connection == NULL || book == NULL)
        return false;

    if (book->title == NULL || book->title[0] == '\0')
        return false;

    const char *sql =
        "INSERT INTO books ("
        "title, author, isbn, total_pages, "
        "current_page, quantity, status"
        ") VALUES (?, ?, ?, ?, ?, ?, ?);";

    sqlite3_stmt *stmt = NULL;

    if (sqlite3_prepare_v2(
            db->connection, sql, -1, &stmt, NULL) != SQLITE_OK)
    {
        sqlite3_finalize(stmt);
        return false;
    }

    int result = sqlite3_bind_text(
        stmt, 1, book->title, -1, SQLITE_TRANSIENT);

    if (result == SQLITE_OK)
    {
        if (book->author != NULL && book->author[0] != '\0')
            result = sqlite3_bind_text(
                stmt, 2, book->author, -1, SQLITE_TRANSIENT);
        else
            result = sqlite3_bind_null(stmt, 2);
    }

    if (result == SQLITE_OK)
    {
        if (book->isbn[0] != '\0')
            result = sqlite3_bind_text(
                stmt, 3, book->isbn, -1, SQLITE_TRANSIENT);
        else
            result = sqlite3_bind_null(stmt, 3);
    }

    if (result == SQLITE_OK)
        result = sqlite3_bind_int(stmt, 4, book->total_pages);

    if (result == SQLITE_OK)
        result = sqlite3_bind_int(stmt, 5, book->current_page);

    if (result == SQLITE_OK)
        result = sqlite3_bind_int(stmt, 6, book->quantity);

    if (result == SQLITE_OK)
        result = sqlite3_bind_int(stmt, 7, book->status);

    if (result != SQLITE_OK)
    {
        sqlite3_finalize(stmt);
        return false;
    }

    int step_result = sqlite3_step(stmt);

    sqlite3_int64 new_id = 0;

    if (step_result == SQLITE_DONE)
    {
        new_id = sqlite3_last_insert_rowid(db->connection);
    }

    int finalize_result = sqlite3_finalize(stmt);

    if (step_result != SQLITE_DONE ||
        finalize_result != SQLITE_OK ||
        new_id <= 0)
    {
        return false;
    }

    book->book_id = new_id;

    return true;
}

Library *database_load_books(Database *db)
{
    if (db == NULL || db->connection == NULL)
        return NULL;

    const char *sql =
        "SELECT book_id, title, author, isbn, "
        "total_pages, current_page, quantity, status "
        "FROM books ORDER BY book_id;";

    sqlite3_stmt *stmt = NULL;

    if (sqlite3_prepare_v2(
            db->connection, sql, -1, &stmt, NULL) != SQLITE_OK)
    {
        sqlite3_finalize(stmt);
        return NULL;
    }

    Library *lib = library_create(8);

    if (lib == NULL)
    {
        sqlite3_finalize(stmt);
        return NULL;
    }

    int result;

    while ((result = sqlite3_step(stmt)) == SQLITE_ROW)
    {
        int32_t book_id = sqlite3_column_int(stmt, 0);

        const char *title =
            (const char *)sqlite3_column_text(stmt, 1);

        const char *author =
            (const char *)sqlite3_column_text(stmt, 2);

        const char *isbn =
            (const char *)sqlite3_column_text(stmt, 3);

        int32_t total_pages = sqlite3_column_int(stmt, 4);
        int32_t current_page = sqlite3_column_int(stmt, 5);
        int32_t quantity = sqlite3_column_int(stmt, 6);
        int status = sqlite3_column_int(stmt, 7);

        Book *book = book_create(
            title,
            author,
            total_pages,
            isbn);

        if (book == NULL)
        {
            sqlite3_finalize(stmt);
            library_destroy(lib);
            return NULL;
        }

        book->book_id = book_id;
        book->current_page = current_page;
        book->quantity = quantity;
        book->status = status;

        if (!library_add_book(lib, book))
        {
            book_destroy(book);
            sqlite3_finalize(stmt);
            library_destroy(lib);
            return NULL;
        }
    }

    int finalize_result = sqlite3_finalize(stmt);

    if (result != SQLITE_DONE ||
        finalize_result != SQLITE_OK)
    {
        library_destroy(lib);
        return NULL;
    }

    return lib;
}

bool database_set_book_progress(Database *db, Book *book, int32_t new_page)
{
    if (db == NULL || db->connection == NULL || book == NULL)
        return false;

    if (book->book_id <= 0 ||
        new_page < 0 ||
        new_page > book->total_pages)
        return false;

    const char *sql =
        "UPDATE books "
        "SET current_page = ? "
        "WHERE book_id = ?;";

    sqlite3_stmt *stmt = NULL;

    if (sqlite3_prepare_v2(
            db->connection, sql, -1, &stmt, NULL) != SQLITE_OK)
    {
        sqlite3_finalize(stmt);
        return false;
    }

    int result = sqlite3_bind_int(stmt, 1, new_page);

    if (result == SQLITE_OK)
    {
        result = sqlite3_bind_int64(
            stmt, 2, (sqlite3_int64)book->book_id);
    }

    if (result != SQLITE_OK)
    {
        sqlite3_finalize(stmt);
        return false;
    }

    int step_result = sqlite3_step(stmt);

    int changed = 0;

    if (step_result == SQLITE_DONE)
        changed = sqlite3_changes(db->connection);

    int finalize_result = sqlite3_finalize(stmt);

    if (step_result != SQLITE_DONE ||
        finalize_result != SQLITE_OK ||
        changed != 1)
    {
        return false;
    }

    book->current_page = new_page;

    return true;
}
