/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "types.h"
#include "ps2inline.h"
typedef struct CallbackEntry {
    s32 (*callback)(void *, void *, s32);
    s32 argument;
    u32 globalPointer;
} CallbackEntry;
typedef struct MpegState {
    s32 field_0x0;
    s32 field_0x4;
    s32 field_0x8;
    CallbackEntry entries[1];
    u8 unknown_0x18[0xA8];
    s32 field_0xC0;
    u8 unknown_0xC4[0x24];
    s32 field_0xE8;
    u8 unknown_0xEC[0x3C];
    s32 field_0x128;
    u8 unknown_0x12C[4];
    s32 field_0x130;
    u8 unknown_0x134[0x50];
    s32 field_0x184;
    u8 unknown_0x188[0x6F0];
    s32 field_0x878;
} MpegState;
typedef struct MpegOwner {
    u8 unknown_0x0[8];
    s32 field_0x8;
    u8 unknown_0xC[0x34];
    MpegState *state;
} MpegOwner;
extern s32 func_0024AE90(MpegState *state, s32 mode);
extern s32 func_0024B828(MpegState *state);
extern void func_0024C420(MpegState *state, s32 a, s32 b);
extern s32 func_002544C8(MpegState *state);
extern void func_0024C360(MpegOwner *owner);

typedef struct sceMpegCbData {
    s32 type;
    u8 unknown_0x4[0x1C];
} sceMpegCbData;

extern s32 func_002544C8(MpegState *state);
s32 func_0024B2B8(MpegOwner *owner, s32 low, s32 high)
{
    MpegState *state = owner->state;
    s32 sent;
    s32 forward = 1;
    s32 status;
    s32 expected;
    MpegState *table;
    u32 saved;
    s32 found;
    s32 (*callback)(void *, void *, s32);
    state->field_0x130 = 0;
    if (high != -1 && low >= high) {
        forward = 0;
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
        state->field_0x0 = 1;
        return 0;
    }
    expected = 2;
    if (state->field_0xE8 != 1) expected = 1;
    if (state->field_0x184 != expected) return -1;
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
            table = owner->state;
            if (table == 0) return sent;
            callback = table->entries[1].callback;
            if (callback != 0) {
                saved = SwapGlobalPointerFromRegisterClobber(table->entries[1].globalPointer);
                callback(owner, &request, table->entries[request.type].argument);
                ReadGlobalPointerClobber();
                WriteGlobalPointerClobber(saved);
            }
        }
    }
    return sent;
}
