#include <errno.h>
#include <stdlib.h>
#include <string.h>
#include "utils.h"
#include <limits.h>
#include <stdbool.h>


bool parseInt(const char *input, int *out)
{
    if (input == NULL)
        return false;

    char *end;
    errno = 0;

    long value = strtol(input, &end, 10);

    if (end == input || *end != '\0')
        return false;

    if (errno == ERANGE)
        return false;

    if (value < INT_MIN || value > INT_MAX)
        return false;

    *out = (int)value;

    return true;
}

int findIndexByName(Database *db, const char *name) {
    for (size_t i = 0; i < db->size; i++) {
        if (strcmp(db->records[i].name, name) == 0) {
            return (int)i;
        }
    }
    return DB_NOTFOUND;
}

const char *db_handlerror(DBResult result) {

    switch (result) {
        case DB_ERR_DUPLICATE:
            return "\nError: This record already exists\n";

        case DB_ERR_NAME_LENGTH:
            return "\nError: Record's name must not surpass 19 characters\n";

        case DB_NOTFOUND:
            return "\nError: Not Found (didn't find what you were looking for)\n";

        case DB_FILE_ERR:
            return "\nError: Closing the file returned EOF or NULL\n";

        case DB_MEMORY_ERR:
            return "\nError: Memory unavailable or returned NULL\n";

        case DB_OVERFLOW:
            return "\nError: Integer overflow\n";

        case DB_READ_ERR:
            return "\nError: Retrieving info from file has failed\n";

        case DB_WRITE_ERR:
            return "\nError: Writing info onto the file has failed\n";

        case DB_SUCCESS:
            return "\nCommand successfully executed\n";
        
        default:
            return "Error\n";

        }
}