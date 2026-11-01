#include "library.h"
#include "isbn.h"
#include <stdlib.h>
#include <stdint.h>
#include <string.h>

Library *library_create(size_t initial_capacity)
{

    if (initial_capacity == 0)
        return NULL;

    Library *lib = malloc(sizeof(Library));

    if (lib == NULL)
        return NULL;

    lib->books = malloc(initial_capacity * (sizeof(*lib->books)));

    if (lib->books == NULL)
    {
        free(lib);
        return NULL;
    }

    lib->count = 0;
    lib->capacity = initial_capacity;

    return lib;
}

void library_destroy(Library *lib)
{

    if (lib == NULL)
        return;

    for (size_t i = 0; i < lib->count; i++)
    {
        book_destroy(lib->books[i]);
    }

    free(lib->books);

    free(lib);
}

bool library_add_book(Library *lib, Book *book)
{

    if (lib == NULL || book == NULL)
        return false;

    for (size_t i = 0; i < lib->count; i++)
    {
        if (lib->books[i] == book)
            return false;

        if (strcmp(lib->books[i]->isbn, book->isbn) == 0 && book->isbn[0] != '\0')
            return false;
    }

    if (lib->count >= lib->capacity)
    {

        if (lib->capacity > SIZE_MAX / sizeof(*lib->books) / 2)
            return false;

        size_t newCapacity = lib->capacity * 2;

        Book **temp = realloc(lib->books, newCapacity * sizeof(*lib->books));

        if (temp == NULL)
            return false;

        lib->books = temp;

        lib->capacity = newCapacity;
    }

    lib->books[lib->count] = book;

    lib->count++;

    return true;
}

Book *library_find_by_isbn(const Library *lib, const char *isbn)
{

    if (lib == NULL || isbn == NULL)
        return NULL;

    if (strcmp(isbn, "") == 0)
        return NULL;

    char normalized[14];

    if (!isbn_normalize(isbn, normalized))
        return NULL;

    for (size_t i = 0; i < lib->count; i++)
    {

        if (strcmp(lib->books[i]->isbn, normalized) == 0)
            return lib->books[i];
    }

    return NULL;
};

bool library_increment_quantity(Library *lib, const char *isbn)
{

    Book *b1 = library_find_by_isbn(lib, isbn);

    if (b1 == NULL)
        return false;

    if (b1->quantity == INT32_MAX)
        return false;

    b1->quantity++;

    return true;
}

bool library_decrement_quantity(Library *lib, const char *isbn)
{

    Book *b1 = library_find_by_isbn(lib, isbn);

    if (b1 == NULL)
        return false;

    if (b1->quantity == 0)
        return false;

    b1->quantity--;

    return true;
}

bool library_remove_book(Library *lib, Book *book)
{

    if (lib == NULL || book == NULL)
        return false;

    for (size_t i = 0; i < lib->count; i++)
    {

        if (lib->books[i] == book)
        {

            book_destroy(lib->books[i]);

            for (size_t j = i; j < lib->count - 1; j++)
            {

                lib->books[j] = lib->books[j + 1];
            }

            lib->count--;

            lib->books[lib->count] = NULL;

            return true;
        }
    }

    return false;
}