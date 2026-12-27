#ifndef STORAGE_H
#define STORAGE_H
#include "../database/database.h"

DBResult db_save(const Database *db, const char *filename);
DBResult db_load(Database *db, const char *filename);
#endif