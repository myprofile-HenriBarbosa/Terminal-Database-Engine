#ifndef DATABASE_H
#define DATABASE_H

#include <stddef.h>
#include <stdio.h>

typedef enum {
    DB_SUCCESS,
    DB_NOTFOUND = -404,
    DB_ERR_NAME_LENGTH = -3,
    DB_ERR_DUPLICATE = -2,
    DB_FAILURE = -1
} DBResult;

typedef struct {
    unsigned int id;
    int score;
    char name[20];
} Record;
//record 28 bytes of size

typedef struct {
    Record *records;
    size_t size;
    size_t capacity;
    unsigned int nextId;
} Database;

DBResult db_delete(Database *db, const char *name);

void db_destroy(Database *db);

DBResult db_insert(Database *db, const char *name, int score);

DBResult replaceScore(Database *db, const char *name, int val);
#endif