/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "types.h"
#include "ps2inline.h"
#include "mpegcallback.h"
extern s32 func_0024AE90(MPEGDEC *state, s32 mode);
extern s32 func_0024B828(MPEGDEC *state);
extern void OutputMpegPicture(MPEGDEC *state, s32 a, s32 b);
extern s32 DecodeHeadersUntilPicture(MPEGDEC *state);
extern int FlushMpegLastPicture(MPEGHANDLE *owner);

s32 GetMpegFieldPicture(MPEGHANDLE *owner, s32 low, s32 high)
{
    MPEGDEC *state = owner->state;
    s32 taken = 0;
    s32 result;
    sceMpegCbData request;
    s32 stepped;
    s32 found;
    CallbackTable *table;
    CallbackEntry *entry;
    u32 saved;
    s32 (*callback)(void *, sceMpegCbData *, s32);
    if (high == -1 || low < high) {
        if (state->field_0x8 == 0) {
            owner->field_0x8 = 0;
            state->field_0x8 = 1;
        }
        found = func_0024AE90(state, 0);
        stepped = 0;
        if (found) stepped = func_0024B828(state) != 0;
        result = stepped;
    } else {
        result = func_0024AE90(state, 0);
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
                taken = 1;
            }
        }
        taken = 1;
    }
    if (state->field_0x878 != 0) return 0;
    OutputMpegPicture(state, state->field_0x128, state->field_0x4);
    if (state->pictureStructure != 3 && taken == 0) {
        state->field_0x130 = state->field_0x130 == 0;
    }
    owner->field_0x8 = state->field_0x128 - state->field_0xC0;
    if (state->field_0x130 == 0) {
        state->field_0x128++;
        state->field_0x4++;
    }
    return result;
}
