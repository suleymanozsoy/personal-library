#include "reading_history.h"
#include "reading_log.h"
#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>
#include <string.h>

ReadingHistory *reading_history_create(Book *book, size_t initial_capacity)
{

    if (book == NULL || initial_capacity == 0)
        return NULL;

    if ((initial_capacity > SIZE_MAX / sizeof(ReadingLog *)))
        return NULL;

    ReadingHistory *h = malloc(sizeof(ReadingHistory));

    if (h == NULL)
        return NULL;

    h->logs = malloc(initial_capacity * sizeof(*h->logs));

    if (h->logs == NULL)
    {
        free(h);
        return NULL;
    }

    h->book = book;
    h->capacity = initial_capacity;
    h->count = 0;

    return h;
}

void reading_history_destroy(ReadingHistory *h)
{

    if (h == NULL)
        return;

    for (size_t i = 0; i < h->count; i++)
        reading_log_destroy(h->logs[i]);

    free(h->logs);

    free(h);
}

bool reading_history_add_log(ReadingHistory *h, ReadingLog *log)
{

    if (h == NULL || log == NULL)
        return false;

    if (log->book != h->book)
        return false;

    for (size_t i = 0; i < h->count; i++)
    {
        if (h->logs[i] == log)
            return false;
    }

    if (h->count >= h->capacity)
    {
        if (h->capacity > SIZE_MAX / sizeof(*h->logs) / 2)
            return false;

        size_t newCapacity = h->capacity * 2;

        ReadingLog **temp = realloc(h->logs, newCapacity * sizeof(*h->logs));

        if (temp == NULL)
            return false;

        h->logs = temp;
        h->capacity = newCapacity;
    }

    h->logs[h->count] = log;

    h->count++;

    return true;
}

bool reading_history_record_progress(ReadingHistory *h, const char *date, int32_t end_page)
{
    if (h == NULL || date == NULL)
        return false;

    if (h->book == NULL)
        return false;

    int32_t start_page = h->book->current_page;

    if (end_page > h->book->total_pages || end_page <= start_page)
        return false;

    ReadingLog *l = reading_log_create(h->book, date, start_page, end_page);

    if (l == NULL)
        return false;

    bool added = reading_history_add_log(h, l);

    if (!added)
    {
        reading_log_destroy(l);
        return false;
    }

    bool updated = book_update_progress(h->book, end_page);

    if (updated)
        return true;

    return false;
}

int64_t reading_history_total_pages(const ReadingHistory *h)
{

    if (h == NULL)
        return 0;

    int64_t total = 0;

    for (size_t i = 0; i < h->count; i++)
    {
        ReadingLog *log = h->logs[i];

        total += (int64_t)log->end_page - log->start_page;
    }

    return total;
}

int64_t reading_history_pages_on_date(const ReadingHistory *h, const char *date)
{

    if (h == NULL || date == NULL)
        return 0;

    int64_t total = 0;

    for (size_t i = 0; i < h->count; i++)
    {

        if (strcmp(h->logs[i]->date, date) == 0)
        {

            total += h->logs[i]->end_page - h->logs[i]->start_page;
        }
    }

    return total;
}
