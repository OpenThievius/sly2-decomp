/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "types.h"
#include "ps2inline.h"
typedef struct StreamFilter {
    u64 base;
    u64 mask;
} StreamFilter;
typedef struct StreamCallbackEntry {
    u64 key;
    u64 mask;
    s32 callback;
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
extern StreamFilter D_002C83D8[];
static inline u64 BuildKey(u32 type, u64 value)
{
    u64 key = 0;
    u64 shift;
    if (type < 10) {
        switch (D_002C83D8[type].mask) {
        case 0xFFFF000000ULL: shift = 24; break;
        case 0xFF00000000ULL: shift = 32; break;
        case 0xFFFFFFFFFFULL: shift = 0; break;
        default: return 0;
        }
        key = D_002C83D8[type].base | (value << shift);
    }
    return key;
}
s32 sceMpegAddStrCallback(StreamOwner *owner, u32 type, u64 value, s32 callback, s32 argument)
{
    StreamState *state = owner->state;
    StreamCallbackEntry *entries = state->entries;
    s32 previous = 0;
    u64 key = BuildKey(type, value);
    s32 index;
    for (index = 0; index < state->count; index++) {
        if (entries[index].key == key) {
            previous = entries[index].callback;
            break;
        }
    }
    if (index < 0x40) {
        entries[index].key = key;
        entries[index].callback = callback;
        entries[index].mask = D_002C83D8[type].mask;
        entries[index].argument = argument;
        entries[index].globalPointer = ReadGlobalPointer();
        state->count++;
    }
    return previous;
}
