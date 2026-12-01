#ifndef BOOK_H
#define BOOK_H
#include <stdint.h>
#include <stdbool.h>

typedef enum
{

    UNREAD,
    READİNG,
    FINISHED

} reading_status;

typedef struct
{

    int64_t book_id;

    char isbn[14];

    char *title;

    char *author;

    int32_t total_pages;

    int32_t current_page;

    int32_t quantity;

    reading_status status;

} Book;

Book *book_create(const char *title, const char *author, int32_t total_pages, const char *isbn);

void book_destroy(Book *book);

bool book_update_progress(Book *book, int32_t newPages);



#endif