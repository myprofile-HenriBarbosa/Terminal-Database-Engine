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
    return DB_FAILURE;
}
