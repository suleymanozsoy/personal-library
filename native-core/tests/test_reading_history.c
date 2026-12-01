#include <assert.h>
#include "book.h"
#include "reading_log.h"
#include "reading_history.h"
#include <string.h>

int main(void)
{
    Book *book = book_create("Ruh Adam", NULL, 248, NULL);

    assert(book != NULL);

    ReadingHistory *h = reading_history_create(book, 2);

    assert(h != NULL);

    assert(h->book == book);
    assert(h->count == 0);
    assert(h->capacity == 2);

    ReadingLog *log1 = reading_log_create(book, "2026-11-01", 0, 35);

    ReadingLog *log2 = reading_log_create(book, "2026-11-02", 35, 85);

    ReadingLog *log3 = reading_log_create(book, "2026-11-03", 85, 110);

    assert(log1 != NULL);
    assert(log2 != NULL);
    assert(log3 != NULL);

    bool added = reading_history_add_log(h, log1);
    assert(added == true);

    assert(h->count == 1);
    assert(h->capacity == 2);

    added = reading_history_add_log(h, log2);
    assert(added == true);

    assert(h->count == 2);
    assert(h->capacity == 2);

    added = reading_history_add_log(h, log3);
    assert(added == true);

    assert(h->count == 3);
    assert(h->capacity == 4);

    assert(h->logs[0] == log1);
    assert(h->logs[1] == log2);
    assert(h->logs[2] == log3);

    // Testing DUPLICATE LOG

    bool duplicateAdded = reading_history_add_log(h, log2);

    assert(duplicateAdded == false);

    assert(h->count == 3);
    assert(h->capacity == 4);

    // Testing LOG BELONGING TO ANOTHER BOOK

    Book *otherBook = book_create("The Prince", NULL, 150, NULL);
    assert(otherBook != NULL);

    ReadingLog *otherLog = reading_log_create(otherBook, "2026-11-04", 0, 25);

    assert(otherLog != NULL);

    bool wrongBookAdded = reading_history_add_log(h, otherLog);

    assert(wrongBookAdded == false);

    assert(h->count == 3);
    assert(h->capacity == 4);

    // Testing NULL INPUTS

    bool nullHistoryAdded = reading_history_add_log(NULL, log1);
    bool nullLogAdded = reading_history_add_log(h, NULL);

    assert(nullHistoryAdded == false);
    assert(nullLogAdded == false);

    assert(h->count == 3);

    assert(h->logs[0] == log1);
    assert(h->logs[1] == log2);
    assert(h->logs[2] == log3);

    reading_log_destroy(otherLog);
    book_destroy(otherBook);

    ReadingLog *log4 = reading_log_create(book, "2026-11-04", 110, 145);

    ReadingLog *log5 = reading_log_create(book, "2026-11-05", 145, 180);

    assert(log4 != NULL);
    assert(log5 != NULL);

    bool added4 = reading_history_add_log(h, log4);

    assert(added4 == true);
    assert(h->count == 4);
    assert(h->capacity == 4);

    bool added5 = reading_history_add_log(h, log5);

    assert(added5 == true);
    assert(h->count == 5);
    assert(h->capacity == 8);

    assert(h->logs[0] == log1);
    assert(h->logs[1] == log2);
    assert(h->logs[2] == log3);
    assert(h->logs[3] == log4);
    assert(h->logs[4] == log5);

    reading_history_destroy(h);
    book_destroy(book);

    // TEST: RECORD READING PROGRESS

    Book *progressBook = book_create("Ruh Adam", NULL, 248, NULL);
    assert(progressBook != NULL);

    ReadingHistory *progressHistory = reading_history_create(progressBook, 2);
    assert(progressHistory != NULL);

    assert(progressBook->current_page == 0);

    bool recorded = reading_history_record_progress(progressHistory, "2026-11-08", 35);

    assert(recorded == true);

    assert(progressBook->current_page == 35);
    assert(progressHistory->count == 1);
    assert(progressHistory->logs[0]->book == progressBook);
    assert(progressHistory->logs[0]->start_page == 0);
    assert(progressHistory->logs[0]->end_page == 35);
    assert(strcmp(progressHistory->logs[0]->date, "2026-11-08") == 0);

    // TEST: SECOND READING SESSION

    recorded = reading_history_record_progress(progressHistory, "2026-11-09", 85);

    assert(recorded == true);

    assert(progressBook->current_page == 85);
    assert(progressHistory->count == 2);
    assert(progressHistory->capacity == 2);

    assert(progressHistory->logs[1]->book == progressBook);
    assert(progressHistory->logs[1]->start_page == 35);
    assert(progressHistory->logs[1]->end_page == 85);
    assert(strcmp(progressHistory->logs[1]->date, "2026-11-09") == 0);

    // TEST: INVALID PROGRESS RECORDS

    recorded = reading_history_record_progress(progressHistory, "2026-11-10", 85);

    assert(recorded == false);

    recorded = reading_history_record_progress(progressHistory, "2026-11-10", 60);

    assert(recorded == false);

    recorded = reading_history_record_progress(progressHistory, "2026-11-10", 300);

    assert(recorded == false);

    recorded = reading_history_record_progress(progressHistory, "2026/11/10", 110);

    assert(recorded == false);

    assert(progressBook->current_page == 85);

    assert(progressHistory->count == 2);

    assert(progressHistory->capacity == 2);

    reading_history_destroy(progressHistory);
    book_destroy(progressBook);

    return 0;
}