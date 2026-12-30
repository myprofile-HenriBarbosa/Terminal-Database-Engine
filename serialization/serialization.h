#include <stdbool.h>
#include <inttypes.h>
#include <stdio.h>
#include "../database/database.h"
#ifndef SERIALIZATION_H
#define SERIALIZATION_H

void encode_u32_le(uint32_t value, uint8_t bytes[4]);

void encode_record(Record *record, uint8_t buf[28]);

void encode_i32_le(int32_t value, uint8_t buffer[4]);

int32_t decode_i32_le(const uint8_t buffer[4]);

uint32_t decode_u32_le(const uint8_t bytes[4]);

void decode_record(const uint8_t buf[28], Record *record);

#endif
