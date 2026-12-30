#ifndef DATABASE_H
#define DATABASE_H

#include <stddef.h>
#include <stdio.h>
#include <inttypes.h>

typedef enum {
    DB_SUCCESS,
    DB_NOTFOUND = -404,
    DB_ERR_NAME_LENGTH = -3,
    DB_ERR_DUPLICATE = -2,
    DB_WRITE_ERR = -4,
    DB_FILE_ERR = -5,
    DB_READ_ERR = -6,
    DB_OVERFLOW = -7,
    DB_MEMORY_ERR = -8
} DBResult;

typedef struct {
    uint32_t id;
    int32_t score;
    char name[20];
} Record;
//record 28 bytes of size

typedef struct {
    Record *records;
    size_t size;
    size_t capacity;
    uint32_t nextId;
} Database;

DBResult db_delete(Database *db, const char *name);

void db_destroy(Database *db);

DBResult db_insert(Database *db, const char *name, int score);

DBResult replaceScore(Database *db, const char *name, int val);

#endif