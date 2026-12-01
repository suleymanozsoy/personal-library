#include "reading_stats.h"

int64_t reading_stats_total_pages(ReadingHistory *const *histories,size_t count){

    if(histories==NULL)
        return 0;

    int64_t total = 0;

    for (size_t i = 0; i < count; i++)
    {

        if(histories[i]==NULL)
            continue;
        
        total+= reading_history_total_pages(histories[i]);

    }
    
    return total;

}

int64_t reading_stats_pages_on_date(ReadingHistory *const *histories,size_t count,const char *date){

    if(histories==NULL||date==NULL)
        return 0;

    int64_t total = 0;

    for (size_t i = 0; i < count; i++)
    {

        if(histories[i]==NULL)
            continue;

        total += reading_history_pages_on_date(histories[i],date);

    }
    
    return total;

}