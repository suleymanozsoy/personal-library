#include <assert.h>
#include <stddef.h>
#include "book.h"
#include "reading_log.h"

int main(void)
{
    
    //Tests for creating a new reading-log

    Book *book = book_create("Ruh Adam", NULL, 248, NULL);

    assert(book != NULL);

    ReadingLog *log = reading_log_create(book, "2026-11-02", 85, 110);

    assert(log != NULL);

    assert(log->book == book);

    assert(log->start_page == 85);

    assert(log->end_page == 110);

    // TESTS INVALID READING LOG INPUTS

    // Book NULL
    assert(reading_log_create(NULL, "2026-11-02", 85, 110) == NULL);

    // Date NULL
    assert(reading_log_create(book, NULL, 85, 110) == NULL);

    // Negative start page
    assert(reading_log_create(book, "2026-11-02", -5, 110) == NULL);

    // End page smaller than start page
    assert(reading_log_create(book, "2026-11-02", 110, 85) == NULL);

    // Start and end pages are equal
    assert(reading_log_create(book, "2026-11-02", 85, 85) == NULL);

    // End page exceeds total pages 
    assert(reading_log_create(book, "2026-11-02", 85, 300) == NULL);

    // Invalid date separator
    assert(reading_log_create(book, "2026/11/02", 85, 110) == NULL);

    // non-numeric date characters
    assert(reading_log_create(book, "2026-AB-02", 85, 110) == NULL);

    // Invalid date length
    assert(reading_log_create(book, "2026-1-2", 85, 110) == NULL);

    reading_log_destroy(NULL);

    reading_log_destroy(log);

    book_destroy(book);

    return 0;
}