#include "fs.h"
#include "ui.h"
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <stdint.h>

#define CRCPOLY_REVERSED 0xEDB88320

typedef struct IHDR {
    uint32_t width; // 4 bytes
    uint32_t height; // 4 bytes
    uint8_t bit_depth; // 1 byte
    uint8_t color_type; // 1 byte
    uint8_t compression_method; // 1 byte
    uint8_t filter_method; // 1 byte
    uint8_t interlace_method; // 1 byte
} IHDR; // 13 bytes

typedef struct ZlibStream {
    uint16_t header;    // 2 bytes
    uint8_t block;      // 1 byte
    uint16_t len;       // 2 bytes
    uint16_t nlen;      // 2 bytes
    uint32_t adler32;   // 4 bytes
} ZlibStream;           // 11 bytes

typedef struct Chunk {
    uint32_t len; // 4 bytes
    char type[4]; // 4 bytes
} Chunk; // 12 bytes
// IHDR 25 bytes;
// IEND 12 bytes;

static size_t put_u8(uint8_t *buf, size_t pos, uint8_t v) {
    buf[pos] = v;
    return pos + 1;
}

static size_t put_u16(uint8_t *buf, size_t pos, uint16_t v) {
    pos = put_u8(buf, pos, (v >> 8) & 0xFF);
    return put_u8(buf, pos, v & 0xFF);
}

static size_t put_u32(uint8_t *buf, size_t pos, uint32_t v) {
    pos = put_u16(buf, pos, (v >> 16) & 0xFFFF);
    return put_u16(buf, pos, v & 0xFFFF);
}

static uint32_t crc32(uint8_t *buf, size_t len) {
    // CRC register starts with all 32 bits set to 1
    uint32_t crc = 0xFFFFFFFF;

    // Check agains chunk type and data
    for(size_t i = 4; i < 8 + len; i++) {
        crc ^= buf[i];

        for(int bit = 0; bit < 8; bit++) {
            if(crc & 1) {
                crc = (crc >> 1) ^ CRCPOLY_REVERSED;
            } else {
                crc >>= 1;
            }
        }
    }

    return crc ^ 0xFFFFFFFF;
}

static uint32_t adler32(uint8_t *buf, size_t len) {
    uint32_t a = 1, b = 0;
    for(size_t i = 0; i < len; i++) {
        a = (a + buf[i]) % 65521;
        b = (b + a) % 65521;
    }

    return (b << 16) | a;
}

void SaveDrawing(char *fileName) {
    strcat(fileName, ".png");
    // printf("[INFO] File name: %s\n", fileName);

    // Signature as per the PNG format specification
    uint8_t signature[8] = {137, 80, 78, 71, 13, 10, 26, 10};

    // IHDR data
    IHDR IHDR_Data;
    IHDR_Data.width = canvas.w;
    IHDR_Data.height = canvas.h;
    IHDR_Data.bit_depth = 8;
    IHDR_Data.color_type = 2;
    IHDR_Data.compression_method = 0;
    IHDR_Data.filter_method = 0;
    IHDR_Data.interlace_method = 0;

    // IHDR chunk
    Chunk IHDR_Chunk;
    IHDR_Chunk.len = 13;
    memcpy(IHDR_Chunk.type, "IHDR", 4);

    // IHDR bytes
    size_t pos = 0;
    uint8_t IHDR_Bytes[25] = {0};
    pos = put_u32(IHDR_Bytes, pos, IHDR_Chunk.len);
    memcpy(IHDR_Bytes + pos, IHDR_Chunk.type, 4);
    pos += 4;
    pos = put_u32(IHDR_Bytes, pos, IHDR_Data.width);
    pos = put_u32(IHDR_Bytes, pos, IHDR_Data.height);
    pos = put_u8(IHDR_Bytes, pos, IHDR_Data.bit_depth);
    pos = put_u8(IHDR_Bytes, pos, IHDR_Data.color_type);
    pos = put_u8(IHDR_Bytes, pos, IHDR_Data.compression_method);
    pos = put_u8(IHDR_Bytes, pos, IHDR_Data.filter_method);
    pos = put_u8(IHDR_Bytes, pos, IHDR_Data.interlace_method);
    pos = put_u32(IHDR_Bytes, pos, crc32(IHDR_Bytes, IHDR_Chunk.len));

    // Debug only
    // printf("[Info] IHDR_Bytes\n");
    // for(size_t i = 0; i < pos; i++) {
    //     printf("%02X ", IHDR_Bytes[i]);
    // }
    // puts("");

    // IEND chunk
    Chunk IEND_Chunk = {
        0,
        "IEND",
    };
    pos = 0;
    uint8_t IEND_Bytes[12] = {0};
    pos = put_u32(IEND_Bytes, pos, IEND_Chunk.len);
    memcpy(IEND_Bytes + pos, IEND_Chunk.type, 4);
    pos += 4;
    pos = put_u32(IEND_Bytes, pos, crc32(IEND_Bytes, IEND_Chunk.len));

    // Debug only
    // printf("[INFO] IEND Bytes\n");
    // for(size_t i = 0; i < pos; i++) {
    //     printf("%02X ", IEND_Bytes[i]);
    // }
    // puts("");

    // Scanlines
    size_t row_size = 1 + canvas.w*3;
    size_t raw_size = row_size*canvas.h;
    uint8_t *raw = malloc(raw_size);

    pos = 0;
    for(size_t i = 0; i < canvas.h; i++) {
        raw[pos++] = 0;

        for(int j = 0; j < canvas.w; j++) {
            Color c = canvas.pixels[i][j].color;
            raw[pos++] = c.r;
            raw[pos++] = c.g;
            raw[pos++] = c.b;
        }
    }

    // ZLIB stream
    ZlibStream zlibStream;
    zlibStream.header = 0x7801; // IA assisted
    zlibStream.block = 0x01;
    // Converting len to little endian
    zlibStream.len = (((raw_size << 8) & 0x00FF00) | (raw_size >> 8));
    zlibStream.nlen = ~zlibStream.len;
    zlibStream.adler32 = adler32(raw, raw_size);

    // zlibStream bytes
    const size_t IDAT_Size = 11 + raw_size;
    pos = 0;
    uint8_t *zlibStreamBytes = malloc(IDAT_Size);
    pos = put_u16(zlibStreamBytes, pos, zlibStream.header);
    pos = put_u8(zlibStreamBytes, pos, zlibStream.block);
    pos = put_u16(zlibStreamBytes, pos, zlibStream.len);
    pos = put_u16(zlibStreamBytes, pos, zlibStream.nlen);
    memcpy(zlibStreamBytes + pos, raw, raw_size);
    pos += raw_size;
    pos = put_u32(zlibStreamBytes, pos, zlibStream.adler32);

    // IDAT chunk
    Chunk IDAT_Chunk = {
        IDAT_Size,
        "IDAT",
    };

    // IDAT bytes
    size_t IDAT_Total = 12 + IDAT_Chunk.len;
    uint8_t *IDAT_Bytes = malloc(IDAT_Total);
    pos = 0;
    pos = put_u32(IDAT_Bytes, pos, IDAT_Chunk.len);
    memcpy(IDAT_Bytes + pos, IDAT_Chunk.type, 4);
    pos += 4;
    memcpy(IDAT_Bytes + pos, zlibStreamBytes, IDAT_Chunk.len);
    pos += IDAT_Chunk.len;
    pos = put_u32(IDAT_Bytes, pos, crc32(IDAT_Bytes, IDAT_Chunk.len));

    // Debug
    // printf("IDAT Bytes\n");
    // for(size_t i = 0; i < pos; i++) {
    //     printf("%02X ", IDAT_Bytes[i]);
    // }
    // puts("");

    // Debug
    // printf("[INFO] raw data size: %lu\n", raw_size);
    // printf("[INFO] raw size hex: %04lX\n", raw_size);
    // printf("[INFO] zlib len: %04X\n", zlibStream.len);
    // printf("[INFO] zlib nlen: %04X\n", zlibStream.nlen);
    // printf("[INFO] Adler32 Checksum: %u\n", zlibStream.adler32);

    FILE *f = fopen(fileName, "wb");

    if(f != NULL) {
        fwrite(signature, 1, sizeof(signature), f);
        fwrite(IHDR_Bytes, 1, sizeof(IHDR_Bytes), f);
        fwrite(IDAT_Bytes, 1, IDAT_Total, f);
        fwrite(IEND_Bytes, 1, sizeof(IEND_Bytes), f);
        fclose(f);
    } else {
        perror("Error opening file");
    }

    free(IDAT_Bytes);
    free(zlibStreamBytes);
    free(raw);
}