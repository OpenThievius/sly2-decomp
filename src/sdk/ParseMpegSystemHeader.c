#include "types.h"
#include "bitreader.h"
/* SPDX-License-Identifier: GPL-3.0-or-later */

static inline void Consume(BitReader *reader, int count)
{
    reader->buffer <<= count;
    reader->bitCount -= count;
    while (reader->bitCount <= 0x38) {
        reader->buffer |= (s64)*reader->next++ << (0x38 - reader->bitCount);
        if (reader->next >= reader->ringEnd)
            reader->next = reader->ringStart;
        reader->bitCount += 8;
    }
    reader->position += count;
}

int ParseMpegSystemHeader(BitReader *reader, void *pheader)
{
    u64 top;
    Consume(reader, 0x38);
    Consume(reader, 0x28);
    if ((unsigned int)(reader->buffer >> 0x3F) == 1) {
        do {
            Consume(reader, 0x18);
            top = reader->buffer >> 0x3F;
        } while (top == 1);
    }
    return 1;
}
