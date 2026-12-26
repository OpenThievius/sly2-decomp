/* SPDX-License-Identifier: GPL-3.0-or-later */
/* The demuxer of the SDK's MPEG library (0x24CD70 to 0x24F4xx): its bit reader over a ring buffer, and what a pack header holds
   (func_0024CF40 reads one, func_0024F390 walks the packs). C and C++. */
#ifndef SLY2_BITREADER_H
#define SLY2_BITREADER_H
#include "types.h"

typedef struct BitReader {
    /* 0x00 */ u64 buffer;    /* the next bits, left-aligned */
    /* 0x08 */ u64 position;  /* bits consumed since the start */
    /* 0x10 */ u8 *base;      /* the stream data, indexed by position / 8 */
    /* 0x14 */ u8 *next;      /* the next byte to load */
    /* 0x18 */ s32 bitCount;  /* valid bits in buffer */
    /* 0x1C */ u8 *ringStart;
    /* 0x20 */ u8 *ringEnd;
    /* 0x24 */ s32 ringSize;
} BitReader;

typedef struct PackHeader {
    /* 0x00 */ u32 scrExtension;
    /* 0x04 */ u32 scrLow;
    /* 0x08 */ u32 scrHigh;
    /* 0x0C */ s32 hasSystemHeader;
    u8 unknown_0x10[0x8];
} PackHeader;
#endif
