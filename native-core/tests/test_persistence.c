
#include <assert.h>
#include <stdio.h>
#include <string.h>

#include "book.h"
#include "library.h"
#include "database.h"

int main(void)
{
    const char *path = "test_persistence.db";

    remove(path);

    Database *db = database_open(path);
    assert(db != NULL);
    assert(database_init_schema(db));

    Book *book = book_create("Ruh Adam","Hüseyin Nihal Atsız",248,NULL);

    assert(book != NULL);
    
    assert(database_insert_book(db, book));

    assert(book->book_id > 0);

    assert(database_set_book_progress(db, book, 75));

    book_destroy(book);
    
    database_close(db);

    db = database_open(path);
   
    assert(db != NULL);

    Library *lib = database_load_books(db);

    assert(lib != NULL);
    
    assert(lib->count == 1);

    Book *loaded = lib->books[0];

    assert(strcmp(loaded->title, "Ruh Adam") == 0);
    
    assert(loaded->total_pages == 248);

    assert(loaded->current_page == 75); 

    printf("Book has been saved successfuly and reloaded!\n");

    library_destroy(lib);
    database_close(db);

    remove(path);

    return 0;
}
