#ifndef LIBRARY_H
#define LIBRARY_H

#include <stddef.h>
#include "book.h"
#include <stdbool.h>

typedef struct
{

    Book **books;

    size_t count;

    size_t capacity;

} Library;

Library *library_create(size_t initial_capacity);

void library_destroy(Library *lib);

bool library_add_book(Library *lib, Book *book);

Book *library_find_by_isbn(const Library *lib, const char *isbn);

bool library_increment_quantity(Library *lib, const char *isbn);

bool library_decrement_quantity(Library *lib, const char *isbn);

bool library_remove_book(Library *lib, Book *book);

#endif