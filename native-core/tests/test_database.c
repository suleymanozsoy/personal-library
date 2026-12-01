#include <assert.h>
#include <stddef.h> 
#include "database.h"

int main(void){

    Database *db = database_open("library.db");

    assert(db != NULL);

    assert(database_init_schema(db));

    database_close(db);

    return 0;

}