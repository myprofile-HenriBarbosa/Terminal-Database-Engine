#include "storage.h"
#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>

#define MAGIC_NUM "DBIN"
#define MAGIC_NUM_SIZE (sizeof(MAGIC_NUM) - 1)

                                            //  something.bin
DBResult db_save(const Database *db, const char *filename) {
    FILE *file = fopen(filename, "wb");
    if (file == NULL) {
        return DB_FAILURE;
    }

    if (fwrite(MAGIC_NUM, 1, MAGIC_NUM_SIZE ,file) != MAGIC_NUM_SIZE) {
        fclose(file);
        return DB_FAILURE;
    }

    /*
    size and next id in the file with the right offset
    so accessing it in save func becomes easier
    */
    if (fwrite(&db->size, sizeof(size_t), 1, file) != 1) {
        fclose(file);
        return DB_FAILURE;
    }

    if (fwrite(&db->nextId, sizeof(unsigned int), 1, file) != 1) {
        fclose(file);
        return DB_FAILURE;
    }

    if (db->size > 0) {
        if (fwrite(db->records, sizeof(Record), db->size, file) != db->size) {
        fclose(file);
        return DB_FAILURE;
        }   
    }

    printf("Saved successfully\n");
    if (fclose(file) == EOF) {
        return DB_FAILURE;
    }
    return DB_SUCCESS;
}

DBResult db_load(Database *db, const char *filename) {
    FILE *file = fopen(filename, "rb");
    if (file == NULL) {
        fclose(file);
        return DB_FAILURE;
    }

    char magic[MAGIC_NUM_SIZE] = {0};

    if (fread(magic, 1, 4, file) != 4) {
        fclose(file);
        return DB_FAILURE;
    }

    if (memcmp(magic, MAGIC_NUM, MAGIC_NUM_SIZE) != 0) {
        fclose(file);
        return DB_FAILURE;
    }

    size_t size;
    unsigned int nextId;

    if (fread(&size, sizeof(size_t), 1, file) != 1) {
        fclose(file);
        return DB_FAILURE;
    }

    size_t capacity = size < 2 ? 2 : size;

    if (capacity > SIZE_MAX / sizeof(Record)) {
        fclose(file);
        return DB_FAILURE;
    }

    Record *recordsMalloc = malloc(capacity * sizeof(Record));

    if (recordsMalloc == NULL) {
        fclose(file);
        return DB_FAILURE;
    }

    if (fread(&nextId, sizeof(unsigned int), 1, file) != 1) {
        fclose(file);
        return DB_FAILURE;
    }

    //file position: size (8bytes) nextid (4)
    //offset 12

    if (size > 0) {
        if (fread(recordsMalloc, sizeof(Record), size, file) != size) {
            free(recordsMalloc);
            fclose(file);
            return DB_FAILURE;
        }
    }

    free(db->records);

    db->records = recordsMalloc;
    db->size = size;
    db->capacity = capacity;
    db->nextId = nextId;

    return DB_SUCCESS;
}

