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

typedef struct Chunk {
    uint32_t len; // 4 bytes
    char type[4]; // 4 bytes
} Chunk; // 12 bytes
// IHDR 25 bytes;
// IEND 12 bytes;

typedef struct PixelData {
    uint8_t r;
    uint8_t g;
    uint8_t b;
} PixelData;

typedef struct Scanline {
    uint8_t filter;
    PixelData *pixels;
} Scanline;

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

void SaveDrawing(char *fileName) {
    strcat(fileName, ".png");
    printf("[INFO] File name: %s\n", fileName);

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
    for(int i = 0; i < 4; i++) {
        IHDR_Bytes[pos++] = IHDR_Chunk.type[i];
    }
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
    for(size_t i = 0; i < 4; i++) {
        IEND_Bytes[pos++] = IEND_Chunk.type[i];
    }
    pos = put_u32(IEND_Bytes, pos, crc32(IEND_Bytes, IEND_Chunk.len));

    // Scanlines
    Scanline *scanlines = malloc(sizeof(Scanline)*canvas.h);
    for(int i = 0; i < canvas.h; i++) {
        scanlines[i].filter = 0;
        // printf("Line %d: ", i);

        scanlines[i].pixels = malloc(sizeof(PixelData)*canvas.w);
        for(int j = 0; j < canvas.w; j++) {
            Pixel pixel = canvas.pixels[i][j];
            scanlines[i].pixels[j] = (PixelData){pixel.color.r, pixel.color.g, pixel.color.b};
            // printf("(%d %d %d) ", pixel.color.r, pixel.color.g, pixel.color.b);
        }
        // puts("");
    }

    // Debug only
    // printf("[INFO] IEND Bytes\n");
    // for(size_t i = 0; i < pos; i++) {
    //     printf("%02X ", IEND_Bytes[i]);
    // }
    // puts("");
}