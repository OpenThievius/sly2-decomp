/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "types.h"
#include "ps2inline.h"
typedef struct BitReader {
    u64 buffer;
    s32 consumedBits;
    s32 unknown_0xC;
    u8 *start;
    u8 *cursor;
    s32 bitCount;
    u8 *wrapTarget;
    u8 *end;
    s32 wrapSize;
} BitReader;
typedef struct StreamCallbackEntry {
    u64 key;
    u64 mask;
    s32 (*callback)(void *, void *, s32);
    s32 argument;
    u32 globalPointer;
    u32 unknown_0x1C;
} StreamCallbackEntry;
typedef struct StreamState {
    u8 unknown_0x0[0x60];
    StreamCallbackEntry *entries;
    s32 count;
} StreamState;
typedef struct StreamOwner {
    u8 unknown_0x0[0x40];
    StreamState *state;
} StreamOwner;
typedef struct PacketHeader {
    u8 unknown_0x0[0x18];
    u64 flags;
    u64 unknown_0x20;
    u64 timestamp;
    u64 timestampDecoding;
    s32 offset38;
    s32 offset3C;
    s32 offset40;
    u8 unknown_0x44[4];
} PacketHeader;
typedef struct PacketInfo {
    s32 type;
    u8 *start;
    u8 *end;
    s32 length;
    u64 timestamp;
    u64 timestampDecoding;
} PacketInfo;
extern void func_0024CF40(BitReader *reader, PacketHeader *header);
extern void func_0024D5E8(StreamState *state, BitReader *reader, void *header);
s32 func_0024F390(StreamOwner *owner, u8 *data, s32 limitBytes, u8 *wrapTarget, s32 wrapSize)
{
    BitReader readerStorage;
    BitReader *reader = &readerStorage;
    PacketHeader header;
    PacketInfo info;
    StreamState *state = owner->state;
    StreamCallbackEntry *entries = state->entries;
    s32 limitBits = limitBytes * 8;
    s32 result = 0;
    s32 keepGoing = 1;
    s32 index;
    s32 fallbackArgument = 0;
    u32 fallbackGlobalPointer = 0;
    s32 (*fallbackCallback)(void *, void *, s32) = 0;
    u32 savedGlobalPointer;
    reader->buffer = 0;
    reader->consumedBits = 0;
    reader->start = data;
    reader->cursor = data;
    reader->bitCount = 0;
    reader->wrapTarget = wrapTarget;
    reader->end = wrapTarget + wrapSize;
    reader->wrapSize = wrapSize;
    do {
        reader->buffer |= (u64)*reader->cursor << (wrapSize - reader->bitCount);
        reader->cursor++;
        if (reader->cursor >= reader->end) {
            reader->cursor = reader->wrapTarget;
        }
        reader->bitCount += 8;
    } while (reader->bitCount < 57);
    reader->consumedBits = 0;
    for (index = 0; index < state->count && fallbackCallback == 0; index++) {
        if (entries[index].key == 0xBDFF000000ULL) {
            fallbackGlobalPointer = entries[index].globalPointer;
            fallbackCallback = entries[index].callback;
            fallbackArgument = entries[index].argument;
        }
    }
    if ((reader->buffer >> 32) != 0x1BA) {
        func_0024CF40(reader, &header);
    }
    while ((reader->buffer >> 40) == 1 && reader->consumedBits < limitBits && keepGoing != 0) {
        if ((reader->buffer >> 32) == 0x1BA || (reader->buffer >> 32) == 0x1B9) {
            break;
        }
        func_0024D5E8(state, reader, &header.flags);
        for (index = 0; index < state->count; index++) {
            if (entries[index].key == (header.flags & entries[index].mask)) {
                break;
            }
        }
        if (index < state->count || fallbackCallback != 0) {
            StreamCallbackEntry *entry = &entries[index];
            info.type = 6;
            info.start = reader->start + (header.offset40 >> 3);
            info.end = reader->start + (header.offset38 >> 3);
            info.length = header.offset3C;
            info.timestamp = header.timestamp;
            info.timestampDecoding = header.timestampDecoding;
            if (index < state->count) {
                savedGlobalPointer = SwapGlobalPointer(&entry->globalPointer);
                keepGoing = entry->callback(owner, &info, entry->argument);
            } else {
                savedGlobalPointer = SwapGlobalPointer(&fallbackGlobalPointer);
                keepGoing = fallbackCallback(owner, &info, fallbackArgument);
            }
            WriteGlobalPointer(savedGlobalPointer);
        }
        if (keepGoing != 0) {
            result = (s32)(reader->buffer >> 3);
        }
    }
    if (limitBits >= reader->consumedBits && (reader->buffer >> 32) == 0x1BA) {
        func_0024CF40(reader, &header);
    }
    return result;
}
