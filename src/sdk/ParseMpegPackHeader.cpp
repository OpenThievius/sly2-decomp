// SPDX-License-Identifier: GPL-3.0-or-later
#include "types.h"
#include "bitreader.h"
extern "C" {
int ParseMpegSystemHeader(BitReader *reader, void *pheader);

static inline void SkipBits(BitReader *reader, int count) {
    reader->buffer <<= count;
    reader->bitCount -= count;
    while (reader->bitCount < 57) {
        reader->buffer |= (u64)*reader->next++ << (56 - reader->bitCount);
        if (reader->next >= reader->ringEnd) {
            reader->next = reader->ringStart;
        }
        reader->bitCount += 8;
    }
    reader->position += count;
}

static inline u32 GetBits(BitReader *reader, int count) {
    u32 value = (u32)(reader->buffer >> (64 - count));
    SkipBits(reader, count);
    return value;
}

int ParseMpegPackHeader(BitReader *reader, PackHeader *header) {
    SkipBits(reader, 34);
    u32 high = GetBits(reader, 3);
    SkipBits(reader, 1);
    u32 middle = GetBits(reader, 15);
    SkipBits(reader, 1);
    u32 low = GetBits(reader, 15);
    SkipBits(reader, 1);
    header->scrExtension = GetBits(reader, 9);
    SkipBits(reader, 30);
    u32 stuffing = GetBits(reader, 3);
    header->scrLow = (high << 30) | (middle << 15) | low;
    header->scrHigh = high >> 2;
    for (u32 index = 0; index < stuffing; index++) {
        SkipBits(reader, 8);
    }
    if ((s32)(reader->buffer >> 32) == 0x1BB) {
        header->hasSystemHeader = 1;
        ParseMpegSystemHeader(reader, header);
    } else {
        header->hasSystemHeader = 0;
    }
    return 1;
}
}
