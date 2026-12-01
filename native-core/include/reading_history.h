#ifndef READING_HISTORY_H
#define READING_HISTORY_H

#include <stddef.h>
#include <stdbool.h>
#include "reading_log.h"

typedef struct{

    Book *book;
    ReadingLog **logs;
    size_t count;
    size_t capacity;

}   ReadingHistory;

ReadingHistory *reading_history_create(Book *book, size_t initial_capacity);

void reading_history_destroy(ReadingHistory *h);

bool reading_history_add_log(ReadingHistory *h,ReadingLog *log);

bool reading_history_record_progress(ReadingHistory *h, const char *date,int32_t end_page);

int64_t reading_history_total_pages(const ReadingHistory *h);

int64_t reading_history_pages_on_date(const ReadingHistory *h,const char *date);

#endif