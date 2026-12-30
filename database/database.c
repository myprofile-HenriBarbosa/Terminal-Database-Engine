#include <stdlib.h>
#include "database.h"
#include "../utils/utils.h"
#include <stdio.h>
#include <string.h>
#include <stdint.h>
#include "../storage/storage.h"

DBResult db_delete(Database *db, const char *name) {
    int id = findIndexByName(db, name);
    if (id == DB_NOTFOUND) return id; 

    size_t records_after = db->size - (size_t)id - 1;

    memmove(
        &db->records[id], // destination
        &db->records[id + 1], // source
        records_after * sizeof(Record)
    );

    db->size--;

    memset(&db->records[db->size], 0, sizeof(Record));
    return DB_SUCCESS;
} //memmove doesnt actually move, just copies

DBResult replaceScore(Database *db, const char *name, int val) {
    int id = findIndexByName(db, name);
    if (id == DB_NOTFOUND) return id; //not found error code

    db->records[id].score = val;
    return DB_SUCCESS;
}

void db_destroy(Database *db) {
    free(db->records);
    db->records = NULL;

    db->size = 0;
    db->capacity = 2;
    db->nextId = 0;
}

static DBResult growCapacity(Database *db) {
    if (db->capacity > SIZE_MAX / sizeof(Record) / 2) {
        return DB_OVERFLOW;
    }

    if (db->capacity == 0) {
        db->capacity = 2;
        return DB_SUCCESS;
    }


    size_t newCap = db->capacity * 2;

    Record *temp = realloc(db->records, newCap * sizeof(Record));
    if (temp == NULL) return DB_NOTFOUND;

    memset(
        temp + db->capacity,
        0,
        (newCap - db->capacity) * sizeof(Record)
        );

    db->records = temp;
    db->capacity = newCap;

    return DB_SUCCESS;
}

DBResult db_insert(Database *db, const char *name, int score) {
    if (strlen(name) >= sizeof(db->records->name)) {
        return DB_ERR_NAME_LENGTH; //code error for surpassing name length
    }

    if (findIndexByName(db,name) != DB_NOTFOUND) {
        return DB_ERR_DUPLICATE; //code error for duplicates
    }

    if (db->records == NULL) {
        db->records = calloc(db->capacity, sizeof(Record));
        if (db->records == NULL) return DB_NOTFOUND;
    }

    if (db->size == db->capacity) {
        DBResult result = growCapacity(db);
        if (result != DB_SUCCESS)
            return result;
    }

    
    Record usr = {.id = db->nextId++, .score = score};
    snprintf(usr.name, sizeof(usr.name), "%s", name);

    db->records[db->size++] = usr;
    return DB_SUCCESS;
}
//plz figure out why insert not working
