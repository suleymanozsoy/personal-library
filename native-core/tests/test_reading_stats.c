#include <assert.h>
#include "book.h"
#include "reading_history.h"
#include "reading_stats.h"

int main(void)
{
    Book *b1 = book_create("Ruh Adam", NULL, 248, NULL);
    Book *b2 = book_create("The Prince", NULL, 150, NULL);

    assert(b1 != NULL);
    assert(b2 != NULL);

    ReadingHistory *h1 = reading_history_create(b1, 2);
    ReadingHistory *h2 = reading_history_create(b2, 2);

    assert(h1 != NULL);
    assert(h2 != NULL);

    bool ok;

    ok = reading_history_record_progress(h1, "2026-11-10", 35);
    assert(ok == true);

    ok = reading_history_record_progress(h2, "2026-11-10", 20);
    assert(ok == true);

    ok = reading_history_record_progress(h1, "2026-11-11", 50);
    assert(ok == true);

    ReadingHistory *histories[] = {h1, h2};

    assert(reading_stats_total_pages(histories, 2) == 70);

    assert(reading_stats_pages_on_date(histories, 2, "2026-11-10") == 55);

    assert(reading_stats_pages_on_date(histories, 2, "2026-11-11") == 15);

    reading_history_destroy(h1);
    reading_history_destroy(h2);

    book_destroy(b1);
    book_destroy(b2);

    return 0;
}