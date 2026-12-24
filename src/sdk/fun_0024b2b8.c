/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "types.h"
#include "mpeg.h"
#include "ps2inline.h"
/* what a callback is given; only the kind is written here */
typedef struct sceMpegCbData {
    s32 type;
    u8 unknown_0x4[0x1C];
} sceMpegCbData;
typedef struct CallbackEntry {
    s32 (*callback)(void *, sceMpegCbData *, s32);
    s32 argument;
    u32 globalPointer;
} CallbackEntry;
/* the decoder as the table of callbacks it starts with, one entry per kind (func_0024B670) */
typedef struct CallbackTable {
    u8 unknown_0x0[0xC];
    CallbackEntry entries[1];
} CallbackTable;
extern s32 func_0024AE90(MPEGDEC *state, s32 mode);
extern s32 func_0024B828(MPEGDEC *state);
extern void func_0024C420(MPEGDEC *state, s32 a, s32 b);
extern s32 func_002544C8(MPEGDEC *state);
extern void func_0024C360(MPEGHANDLE *owner);

/* Decodes one picture (func_002544C8) and hands it on (func_0024B828) when `high` is -1 or above `low`; otherwise calls the callback of kind 1. */
s32 func_0024B2B8(MPEGHANDLE *owner, s32 low, s32 high)
{
    MPEGDEC *state = owner->state;
    s32 forward = 0;
    s32 sent;
    s32 status;
    s32 expected;
    CallbackTable *table;
    u32 saved;
    s32 found;
    s32 (*callback)(void *, sceMpegCbData *, s32);
    state->field_0x130 = 0;
    if (high == -1 || low < high) {
        forward = 1;
    }
    if (state->field_0x8 == 0) {
        owner->field_0x8 = 0;
        state->field_0x8 = 1;
    }
    if (func_0024AE90(state, 0) != 0 && forward != 0) {
        func_0024B828(state);
    }
    if (state->field_0x878 != 0) return 0;
    state->field_0x130 = 1;
    status = func_002544C8(state);
    if (status == 0) {
        func_0024C360(owner);
        state->done = 1;
        return 0;
    }
    expected = 2;
    if (state->targetE8 != 1) expected = 1;
    if (state->pictureStructure != expected) return -1;
    found = 0;
    if (func_0024AE90(state, 1) != 0) found = 1;
    sent = 0;
    if (found && forward != 0) {
        if (func_0024B828(state) != 0) sent = 1;
    }
    if (state->field_0x878 != 0) return 0;
    func_0024C420(state, state->field_0x128, state->field_0x4);
    state->field_0x130 = 0;
    owner->field_0x8 = state->field_0x128 - state->field_0xC0;
    state->field_0x128++;
    state->field_0x4++;
    if (forward == 0) {
        sceMpegCbData request;
        request.type = 1;
        if (owner != 0) {
            table = (CallbackTable *)owner->state;
            if (table != 0) {
                callback = table->entries[1].callback;
                if (callback != 0) {
                    saved = SwapGlobalPointerFromRegisterClobber(table->entries[1].globalPointer);
                    callback(owner, &request, table->entries[request.type].argument);
                    ReadGlobalPointerClobber();
                    WriteGlobalPointerClobber(saved);
                }
            }
        }
    }
    return sent;
}
