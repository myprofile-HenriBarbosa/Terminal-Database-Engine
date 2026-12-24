#ifndef UTILS_H
#define UTILS_H
#include <stdbool.h>
#include <stddef.h>
#include "database.h"

bool parseInt(const char *input, int *out);
int findIndexByName(Database *db, const char *name);
#endif