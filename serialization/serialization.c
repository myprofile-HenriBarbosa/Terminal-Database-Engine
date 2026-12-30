#include <inttypes.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <string.h>
#include "../database/database.h"

void encode_u32_le(uint32_t value, uint8_t bytes[4]) {

    bytes[0] = value & 0xFF;
    bytes[1] = (value >> 8) & 0xFF;
    bytes[2] = (value >> 16) & 0xFF;
    bytes[3] = (value >> 24) & 0xFF;
}

uint32_t decode_u32_le(const uint8_t bytes[4]) {
    uint32_t val = 0;

    for (size_t i = 0; i < 4; i++) {
        val |= (uint32_t)bytes[i] << (i * 8); 
    }

    return val;
}

void encode_record(Record *record, uint8_t buf[28]) {

    encode_u32_le(record->id, buf);
    encode_u32_le((uint32_t)record->score, buf + 4);
    memcpy(buf + 8, record->name, 20);
}

int32_t decode_i32_le(const uint8_t buffer[4]) {
    uint32_t val = 0;

    for (int i = 0; i < 4; i++) {
        val |= (uint32_t)buffer[i] << (i * 8);
    }

    if (val <= INT32_MAX) {
        return (int32_t)val;
    }

    return (int32_t)((int64_t)val - 4294967296LL);
}

void decode_record(const uint8_t buffer[28], Record *record) {
    record->id = decode_u32_le(buffer);
    record->score = decode_i32_le(buffer + 4);
    memcpy(record->name, buffer + 8, 20);
}

