#include <assert.h>
#include "library.h"

int main(void)
{

    Library *lib = library_create(5);

    assert(lib != NULL);

    assert(lib->books != NULL);

    assert(lib->count == 0);

    assert(lib->capacity == 5);

    assert(library_create(0) == NULL);

    library_destroy(NULL);

    library_destroy(lib);

    Library *library = library_create(2);

    Book *book1 = book_create("Yaşam Bilgeliği Üzerine Aforizmalar", NULL, 150, NULL);

    assert(library != NULL);

    assert(book1 != NULL);

    assert(library_add_book(library, book1));

    assert(library->count == 1);

    assert(library->books[0] == book1);

    assert(library->capacity == 2);

    assert(library_add_book(library, book1) == false);

    assert(library->count == 1);

    library_destroy(library);

    Library *growthLib = library_create(2);

    assert(growthLib != NULL);

    assert(growthLib->count == 0);

    assert(growthLib->capacity == 2);

    Book *growthBook1 = book_create("The Prince", NULL, 150, NULL);

    assert(growthBook1 != NULL);

    bool added1 = library_add_book(growthLib, growthBook1);

    assert(added1 == true);

    assert(growthLib->count == 1);

    assert(growthLib->capacity == 2);

    Book *growthBook2 = book_create("Ruh Adam", NULL, 248, NULL);

    assert(growthBook2 != NULL);

    bool added2 = library_add_book(growthLib, growthBook2);

    assert(added2 == true);

    assert(growthLib->count == 2);

    assert(growthLib->capacity == 2);

    Book *growthBook3 = book_create("1984", NULL, 328, NULL);

    assert(growthBook3 != NULL);

    bool added3 = library_add_book(growthLib, growthBook3);

    assert(added3 == true);

    assert(growthLib->count == 3);

    assert(growthLib->capacity == 4);

    assert(growthLib->books[0] == growthBook1);

    assert(growthLib->books[1] == growthBook2);

    assert(growthLib->books[2] == growthBook3);

    Book *growthBook4 = book_create("Ivan İlyich'in Ölümü", NULL, 89, NULL);

    assert(growthBook4 != NULL);

    bool added4 = library_add_book(growthLib, growthBook4);

    assert(added4 == true);

    assert(growthLib->count == 4);

    assert(growthLib->capacity == 4);

    Book *growthBook5 = book_create("Paranın Psikolojisi", NULL, 280, NULL);

    assert(growthBook5 != NULL);

    bool added5 = library_add_book(growthLib, growthBook5);

    assert(added5 == true);

    assert(growthLib->count == 5);

    assert(growthLib->capacity == 8);

    assert(growthLib->books[0] == growthBook1);

    assert(growthLib->books[1] == growthBook2);

    assert(growthLib->books[2] == growthBook3);

    assert(growthLib->books[3] == growthBook4);

    assert(growthLib->books[4] == growthBook5);

    library_destroy(growthLib);

    Library *searchLib = library_create(2);

    Book *searchBook = book_create("Türk Ülküsü", NULL, 147, "9780306406157");

    assert(searchLib != NULL);

    assert(searchBook != NULL);

    bool added = library_add_book(searchLib, searchBook);

    assert(added == true);

    assert(library_find_by_isbn(searchLib, "9780306406157") == searchBook);

    assert(library_find_by_isbn(searchLib, "0306406152") == searchBook);

    assert(library_find_by_isbn(searchLib, "9780110002224") == NULL);

    assert(library_find_by_isbn(searchLib, "12345") == NULL);

    library_destroy(searchLib);

    Library *duplicateLib = library_create(2);

    Book *b1 = book_create("Book A", NULL, 200, "9780306406157");

    Book *b2 = book_create("Book B", NULL, 150, "0306406152");

    assert(duplicateLib != NULL);

    assert(b1 != NULL);

    assert(b2 != NULL);

    bool firstAdded = library_add_book(duplicateLib, b1);

    bool secondAdded = library_add_book(duplicateLib, b2);

    assert(firstAdded == true);

    assert(secondAdded == false);

    assert(duplicateLib->count == 1);

    book_destroy(b2);

    library_destroy(duplicateLib);

    Library *noIsbnLib = library_create(2);

    assert(noIsbnLib != NULL);

    Book *noIsbn1 = book_create("Kitap A", NULL, 120, NULL);

    Book *noIsbn2 = book_create("Kitap B", NULL, 200, NULL);

    assert(noIsbn1 != NULL);

    assert(noIsbn2 != NULL);

    bool added_noIsbn = library_add_book(noIsbnLib, noIsbn1);

    bool added_noIsbn_2 = library_add_book(noIsbnLib, noIsbn2);

    assert(added_noIsbn == true);

    assert(added_noIsbn_2 == true);

    assert(noIsbnLib->count == 2);

    library_destroy(noIsbnLib);

    Library *quantityLib = library_create(2);

    assert(quantityLib != NULL);

    Book *quantityBook = book_create("Ruh Adam", NULL, 248, "9780306406157");

    assert(quantityBook != NULL);

    bool quantityAdded = library_add_book(quantityLib, quantityBook);

    assert(quantityAdded == true);

    assert(quantityBook->quantity == 1);

    bool incremented = library_increment_quantity(quantityLib, "0306406152");

    assert(incremented == true);

    assert(quantityBook->quantity == 2);

    assert(quantityLib->count == 1);

    library_destroy(quantityLib);

    Library *decrementLib = library_create(2);

    assert(decrementLib != NULL);

    Book *decrementBook = book_create("Ruh Adam", NULL, 248, "9780306406157");

    assert(decrementBook != NULL);

    bool decrementAdded = library_add_book(decrementLib, decrementBook);

    assert(decrementAdded == true);

    bool decreased = library_decrement_quantity(decrementLib, "9780306406157");

    assert(decreased == true);

    assert(decrementBook->quantity == 0);

    bool decreased2 = library_decrement_quantity(decrementLib, "9780306406157");

    assert(decreased2 == false);

    assert(decrementBook->quantity == 0);

    bool increased = library_increment_quantity(decrementLib, "0306406152");

    assert(increased == true);

    assert(decrementBook->quantity == 1);

    bool decreased3 = library_decrement_quantity(decrementLib, "9780131103627");

    assert(decreased3 == false);

    assert(decrementBook->quantity == 1);

    assert(decrementLib->count == 1);

    assert(decrementLib->books[0] == decrementBook);

    library_destroy(decrementLib);

    // TESTS for the library_remove_book function(remove the book in the middle)

    Library *removeLib = library_create(4);

    assert(removeLib != NULL);

    Book *removeA = book_create("Book A", NULL, 100, NULL);
    Book *removeB = book_create("Book B", NULL, 200, NULL);
    Book *removeC = book_create("Book C", NULL, 300, NULL);
    Book *removeD = book_create("Book D", NULL, 400, NULL);

    assert(removeA != NULL);
    assert(removeB != NULL);
    assert(removeC != NULL);
    assert(removeD != NULL);

    bool ok;

    ok = library_add_book(removeLib, removeA);
    assert(ok == true);

    ok = library_add_book(removeLib, removeB);
    assert(ok == true);

    ok = library_add_book(removeLib, removeC);
    assert(ok == true);

    ok = library_add_book(removeLib, removeD);
    assert(ok == true);

    assert(removeLib->count == 4);
    assert(removeLib->capacity == 4);

    bool removed = library_remove_book(removeLib, removeB);

    assert(removed == true);

    assert(removeLib->count == 3);

    assert(removeLib->capacity == 4);

    assert(removeLib->books[0] == removeA);

    assert(removeLib->books[1] == removeC);

    assert(removeLib->books[2] == removeD);

    assert(removeLib->books[3] == NULL);

    library_destroy(removeLib);

    // TESTS for the library_remove_book function(remove the first book)

    Library *firstLib = library_create(3);

    assert(firstLib != NULL);

    Book *firstA = book_create("Book A", NULL, 100, NULL);
    Book *firstB = book_create("Book B", NULL, 200, NULL);
    Book *firstC = book_create("Book C", NULL, 300, NULL);

    assert(firstA != NULL);
    assert(firstB != NULL);
    assert(firstC != NULL);

    bool okFirst;

    okFirst = library_add_book(firstLib, firstA);
    assert(okFirst == true);

    okFirst = library_add_book(firstLib, firstB);
    assert(okFirst == true);

    okFirst = library_add_book(firstLib, firstC);
    assert(okFirst == true);

    assert(firstLib->count == 3);

    bool firstRemoved = library_remove_book(firstLib, firstA);

    assert(firstRemoved == true);

    assert(firstLib->count == 2);

    assert(firstLib->books[0] == firstB);

    assert(firstLib->books[1] == firstC);

    assert(firstLib->books[2] == NULL);

    library_destroy(firstLib);

    // TESTS for the library_remove_book function(remove last book)

    Library *lastLib = library_create(3);
    assert(lastLib != NULL);

    Book *lastA = book_create("Book A", NULL, 100, NULL);
    Book *lastB = book_create("Book B", NULL, 200, NULL);
    Book *lastC = book_create("Book C", NULL, 300, NULL);

    assert(lastA != NULL);
    assert(lastB != NULL);
    assert(lastC != NULL);

    bool okLast;

    okLast = library_add_book(lastLib, lastA);
    assert(okLast == true);

    okLast = library_add_book(lastLib, lastB);
    assert(okLast == true);

    okLast = library_add_book(lastLib, lastC);
    assert(okLast == true);

    assert(lastLib->count == 3);

    bool lastRemoved = library_remove_book(lastLib, lastC);

    assert(lastRemoved == true);

    assert(lastLib->count == 2);

    assert(lastLib->books[0] == lastA);

    assert(lastLib->books[1] == lastB);

    assert(lastLib->books[2] == NULL);

    library_destroy(lastLib);

    // TESTS for the library_remove_book function(remove only book)

    Library *singleLib = library_create(1);
    assert(singleLib != NULL);

    Book *singleBook = book_create("Ruh Adam", NULL, 248, "9780306406157");

    assert(singleBook != NULL);

    bool singleAdded = library_add_book(singleLib, singleBook);
    assert(singleAdded == true);

    assert(singleLib->count == 1);
    assert(singleLib->capacity == 1);

    bool singleRemoved = library_remove_book(singleLib, singleBook);

    assert(singleRemoved == true);

    assert(singleLib->count == 0);

    assert(singleLib->capacity == 1);

    assert(singleLib->books[0] == NULL);

    assert(library_find_by_isbn(singleLib, "9780306406157") == NULL);

    // TEST for REUSEING LIBRARY AFTER REMOVAL

    Book *newBook = book_create("The Prince", NULL, 150, "9780306406157");

    assert(newBook != NULL);

    bool readded = library_add_book(singleLib, newBook);

    assert(readded == true);
    assert(singleLib->count == 1);
    assert(singleLib->capacity == 1);
    assert(singleLib->books[0] == newBook);

    // TEST 6: REMOVE NONEXISTENT BOOK

    Book *outsider = book_create("Ruh Adam", NULL, 248, NULL);

    assert(outsider != NULL);

    bool removedMissing = library_remove_book(singleLib, outsider);

    assert(removedMissing == false);

    assert(singleLib->count == 1);

    assert(singleLib->books[0] == newBook);

    assert(singleLib->capacity == 1);

    book_destroy(outsider);

    library_destroy(singleLib);

    return 0;
}