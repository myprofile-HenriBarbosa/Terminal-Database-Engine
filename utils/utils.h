#ifndef UTILS_H
#define UTILS_H
#include "../database/database.h"
#include <stdbool.h>


bool parseInt(const char *input, int *out);
int findIndexByName(Database *db, const char *name);
const char *db_handlerror(DBResult result);
#endif