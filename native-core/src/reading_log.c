#include "reading_log.h"
#include <stdlib.h>
#include <string.h>

ReadingLog *reading_log_create(Book *book, const char *date, int32_t start_page, int32_t end_page)
{

    if (book == NULL || date == NULL)
        return NULL;

    if (start_page < 0)
        return NULL;

    if (end_page <= start_page)
        return NULL;

    if (end_page > book->total_pages)
        return NULL;

    if (strlen(date) != 10 || date[4] != '-' || date[7] != '-')
        return NULL;

    for (size_t i = 0; i < 10; i++)
    {

        if (i == 4 || i == 7)
            continue;
        if (date[i] < '0' || date[i] > '9')
            return NULL;
    }

    ReadingLog *log = malloc(sizeof(ReadingLog));

    if (log == NULL)
        return NULL;

    log->book = book;
    log->start_page = start_page;
    log->end_page = end_page;

    

    strcpy(log->date, date);

    return log;

}

void reading_log_destroy(ReadingLog *log){

    if(log==NULL)
        return;
    
    free(log);

}