/* SPDX-License-Identifier: GPL-3.0-or-later */
/* libmpeg: registers a callback for one stream of a program stream, and returns the one it replaces */
#include "types.h"
#include "mpeg.h"
#include "ps2inline.h"

/* the id bits of one stream type and the bits of the packet's id they are compared under */
typedef struct StreamFilter {
    u64 base;
    u64 mask;
} StreamFilter;

extern StreamFilter g_astrcodeMpeg[];

/* the stream's id: the type's bits with the channel number in the field the type's mask leaves; 0 for an unknown type */
static inline u64 BuildKey(u32 type, s32 channel)
{
    u64 key = 0;
    int shift;
    if (type < 10) {
        switch (g_astrcodeMpeg[type].mask) {
        case 0xFFFFFFFFFFUL:
            shift = 0;
            break;
        case 0xFFFF000000UL:
            shift = 24;
            break;
        case 0xFF00000000UL:
            shift = 32;
            break;
        default:
            return 0;
        }
        key = g_astrcodeMpeg[type].base | ((u64)channel << shift);
    }
    return key;
}

MPEGSTREAMCALLBACK sceMpegAddStrCallback(MPEGHANDLE *handle, u32 type, s32 channel, MPEGSTREAMCALLBACK callback, s32 argument)
{
    MPEGSTREAMSTATE *state = (MPEGSTREAMSTATE *)handle->state;
    MPEGSTREAMCALLBACK previous = 0;
    MPEGSTREAMENTRY *entries = state->entries;
    u64 key = BuildKey(type, channel);
    s32 index;
    for (index = 0; index < state->count; index++) {
        if (key == entries[index].key) {
            previous = entries[index].callback;
            break;
        }
    }
    if (index < 0x40) {
        entries[index].key = key;
        entries[index].callback = callback;
        entries[index].mask = g_astrcodeMpeg[type].mask;
        entries[index].argument = argument;
        entries[index].globalPointer = (void *)ReadGlobalPointer();
        state->count++;
    }
    return previous;
}
