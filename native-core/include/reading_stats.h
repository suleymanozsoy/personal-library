#ifndef READING_STATS_H
#define READING_STATS_H

#include <stdint.h>
#include <stddef.h>
#include "reading_history.h"

int64_t reading_stats_total_pages(ReadingHistory *const *histories,size_t count);

int64_t reading_stats_pages_on_date(ReadingHistory *const *histories,size_t count,const char *date);




#endif