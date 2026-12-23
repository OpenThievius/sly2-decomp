/* SPDX-License-Identifier: GPL-3.0-or-later */
/* libmpeg: walks the packs of an MPEG-2 program stream and hands every packet to the stream callback registered for its id */
#include "types.h"
#include "mpeg.h"
#include "ps2inline.h"

/* the demuxer's bit reader over a ring buffer (func_0024D5E8) */
typedef struct BitReader {
    u64 buffer;      /* 0x00, the next bits, left-aligned */
    u64 position;    /* 0x08, bits consumed since the start */
    u8 *base;        /* 0x10, the stream data, indexed by position / 8 */
    u8 *next;        /* 0x14, the next byte to load */
    s32 bitCount;    /* 0x18, valid bits in buffer */
    u8 *ringStart;   /* 0x1C */
    u8 *ringEnd;     /* 0x20 */
    s32 ringSize;    /* 0x24 */
} BitReader;

/* the pack header (func_0024CF40), then the packet header (func_0024D5E8) */
typedef struct PackHeader {
    u32 scrExtension;
    u32 scrLow;
    u32 scrHigh;
    s32 hasSystemHeader;
    s32 unknown_0x10[2];
} PackHeader;

typedef struct PacketHeader {
    u64 streamId;         /* 0x00 */
    s32 length;           /* 0x08 */
    s32 scrambling;       /* 0x0C */
    s64 pts;              /* 0x10 */
    s64 dts;              /* 0x18 */
    s32 payloadPosition;  /* 0x20 */
    s32 payloadLength;    /* 0x24 */
    s32 headerPosition;   /* 0x28 */
} PacketHeader;

typedef struct StreamHeaders {
    PackHeader pack;
    PacketHeader packet;
} StreamHeaders;

s32 func_0024CF40(BitReader *reader, PackHeader *header);
s32 func_0024D5E8(void *context, BitReader *reader, PacketHeader *header);

static inline void FlushBits(BitReader *reader, int count)
{
    reader->buffer <<= count;
    reader->bitCount -= count;
    while (reader->bitCount < 57) {
        reader->buffer |= (u64)*reader->next++ << (56 - reader->bitCount);
        if (reader->next >= reader->ringEnd)
            reader->next = reader->ringStart;
        reader->bitCount += 8;
    }
    reader->position += count;
}

static inline void OpenReader(BitReader *reader, u8 *base, u8 *ringStart, s32 ringSize)
{
    reader->base = base;
    reader->position = 0;
    reader->bitCount = 0;
    reader->buffer = 0;
    reader->next = base;
    reader->ringSize = ringSize;
    reader->ringStart = ringStart;
    reader->ringEnd = ringStart + ringSize;
    FlushBits(reader, 0);
}

static inline u8 *AddressOfBit(BitReader *reader, s32 position)
{
    u8 *address = reader->base + (position >> 3);
    if (address >= reader->ringEnd)
        address -= reader->ringSize;
    return address;
}

static inline u32 PeekBits(BitReader *reader, int count)
{
    return (u32)(reader->buffer >> (64 - count));
}

s32 func_0024F390(MPEGHANDLE *handle, u8 *base, s32 size, u8 *ringStart, s32 ringSize)
{
    BitReader readerStorage;
    StreamHeaders headerStorage;
    MPEGSTREAMDATA data;
    BitReader *reader;
    MPEGSTREAMSTATE *state = (MPEGSTREAMSTATE *)handle->state;
    s32 defaultArgument = 0;
    MPEGSTREAMENTRY *entries = state->entries;
    MPEGSTREAMCALLBACK defaultCallback = 0;
    s32 running = 1;
    s32 bitSize = size << 3;
    s32 consumed = 0;
    StreamHeaders *headers = &headerStorage;
    void *defaultGlobalPointer = 0;
    s32 index;

    OpenReader(&readerStorage, base, ringStart, ringSize);
    reader = &readerStorage;
    for (index = 0; defaultCallback == 0 && index < state->count; index++) {
        if (entries[index].key == 0xBDFF000000UL) {
            defaultCallback = entries[index].callback;
            defaultArgument = entries[index].argument;
            defaultGlobalPointer = entries[index].globalPointer;
        }
    }
    for (;;) {
        if (PeekBits(reader, 32) == 0x1BA)
            func_0024CF40(reader, &headers->pack);
        while (PeekBits(reader, 24) == 1 && PeekBits(reader, 32) != 0x1BA && PeekBits(reader, 32) != 0x1B9) {
            if ((s32)reader->position < bitSize && running) {
                func_0024D5E8(state, reader, &headers->packet);
                if ((s32)reader->position <= bitSize) {
                    for (index = 0; index < state->count; index++) {
                        if (entries[index].key == (headers->packet.streamId & entries[index].mask)) {
                            u32 savedGlobalPointer;
                            s32 headerPosition = headers->packet.headerPosition;
                            data.type = 6;
                            data.header = AddressOfBit(reader, headerPosition);
                            data.data = AddressOfBit(reader, headers->packet.payloadPosition);
                            data.length = headers->packet.payloadLength;
                            data.pts = headers->packet.pts;
                            data.dts = headers->packet.dts;
                            savedGlobalPointer = SwapGlobalPointerFromRegisterClobber((u32)entries[index].globalPointer);
                            running = entries[index].callback(handle, &data, entries[index].argument);
                            ReadGlobalPointerClobber();
                            WriteGlobalPointerClobber(savedGlobalPointer);
                            break;
                        }
                    }
                    if (index == state->count && defaultCallback != 0) {
                        u32 savedGlobalPointer;
                        s32 headerPosition = headers->packet.headerPosition;
                        data.type = 6;
                        data.header = AddressOfBit(reader, headerPosition);
                        data.data = AddressOfBit(reader, headers->packet.payloadPosition);
                        data.length = headers->packet.payloadLength;
                        data.pts = headers->packet.pts;
                        data.dts = headers->packet.dts;
                        savedGlobalPointer = SwapGlobalPointerFromRegisterClobber((u32)defaultGlobalPointer);
                        running = defaultCallback(handle, &data, defaultArgument);
                        ReadGlobalPointerClobber();
                        WriteGlobalPointerClobber(savedGlobalPointer);
                    }
                    if (running)
                        consumed = (s32)(reader->position >> 3);
                }
            } else {
                break;
            }
        }
        if ((s32)reader->position > bitSize || PeekBits(reader, 32) != 0x1BA)
            break;
    }
    return consumed;
}
