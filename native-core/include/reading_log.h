#ifndef READING_LOG_H
#define READING_LOG_H

#include <stdint.h>
#include "book.h"

typedef struct{

    Book *book;
    char date[11];
    int32_t start_page;
    int32_t end_page;

}   ReadingLog;

ReadingLog *reading_log_create(Book *book,const char *date,int32_t start_page,int32_t end_page);

void reading_log_destroy(ReadingLog *log);

#endif






