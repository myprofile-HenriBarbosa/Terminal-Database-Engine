#include "storage.h"
#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include "../serialization/serialization.h"

#define MAGIC_NUM "DBIN"
#define MAGIC_NUM_SIZE (sizeof(MAGIC_NUM) - 1)

                                            //  something.bin
DBResult db_save(const Database *db, const char *filename) {
    if (db->size > UINT32_MAX) {
        return DB_OVERFLOW;
    }

    if (db->size > 0 && db->records == NULL) {
        return DB_MEMORY_ERR;
    }

    FILE *file = fopen(filename, "wb");
    if (file == NULL) {
        return DB_NOTFOUND;
    }

    if (fwrite(MAGIC_NUM, 1, MAGIC_NUM_SIZE ,file) != MAGIC_NUM_SIZE) {
        fclose(file);
        return DB_WRITE_ERR;
    }

    uint32_t storedSize = (uint32_t)db->size;
    uint8_t sizeBytes[4];
    encode_u32_le(storedSize, sizeBytes);

    if (fwrite(sizeBytes, 1, sizeof(sizeBytes), file) != sizeof(sizeBytes)) {
        fclose(file);
        return DB_WRITE_ERR;
    }

    uint8_t nextIdBytes[4];
    uint32_t storedNxtId = db->nextId;
    encode_u32_le(storedNxtId, nextIdBytes);

    if (fwrite(nextIdBytes, 1, sizeof(nextIdBytes), file) != sizeof(nextIdBytes)) {
        fclose(file);
        return DB_WRITE_ERR;
    }   

    if (db->size > 0) {
        for (size_t i = 0; i < db->size; i++) {
            uint8_t buf[28];
            Record *current = &db->records[i];

            encode_record(current, buf); 
            if (fwrite(buf, 1, sizeof(buf), file) != sizeof(buf)) {
                fclose(file);
                return DB_WRITE_ERR;
            }
        }
    }

    if (fclose(file) == EOF) {
        return DB_FILE_ERR;
    }

    return DB_SUCCESS;
}

DBResult db_load(Database *db, const char *filename) {
    FILE *file = fopen(filename, "rb");
    if (file == NULL) {
        return DB_NOTFOUND;
    }

    char magic[MAGIC_NUM_SIZE] = {0};

    if (fread(magic, 1, 4, file) != 4) {
        fclose(file);
        return DB_READ_ERR;
    }

    if (memcmp(magic, MAGIC_NUM, MAGIC_NUM_SIZE) != 0) {
        fclose(file);
        return DB_MEMORY_ERR;
    }

    uint8_t buf[4];
    
    if (fread(buf, 1, 4, file) != 4) {
        fclose(file);
        return DB_READ_ERR; 
    }

    size_t size = decode_u32_le(buf);

    uint8_t buf2[4];

    if (fread(buf2, 1, 4, file) != 4) {
        fclose(file);
        return DB_READ_ERR;
    }

    uint32_t nextId = decode_u32_le(buf2);

    size_t capacity = size < 2 ? 2 : size;
    if (capacity > SIZE_MAX / sizeof(Record)) {
        fclose(file);
        return DB_OVERFLOW;
    }

    Record *records = malloc(capacity * sizeof(Record));

    if (records == NULL) {
        fclose(file);
        return DB_MEMORY_ERR;
    }

    if (size > 0) {
        for (size_t i = 0; i < size; i++) {
            uint8_t recordBytes[28];

            if (fread(recordBytes, 1, sizeof(recordBytes), file) != sizeof(recordBytes)) {
                free(records);
                records = NULL;
                fclose(file);
                return DB_READ_ERR;
            }
            decode_record(recordBytes, &records[i]);
        }
    }

    db->size = size;
    db->nextId = nextId;
    db->records = records;
    db->capacity = capacity;

    if (fclose(file) == EOF) {
        return DB_FILE_ERR;
    }

    return DB_SUCCESS;
}

