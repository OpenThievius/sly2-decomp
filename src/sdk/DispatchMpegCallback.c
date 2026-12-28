/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "types.h"
#include "ps2inline.h"
#include "mpegcallback.h"
s32 DispatchMpegCallback(MPEGHANDLE *owner, sceMpegCbData *data)
{
    s32 result = 0;
    CallbackTable *table;
    u32 saved;
    s32 (*callback)(void *, sceMpegCbData *, s32);
    if (owner != 0) {
        table = (CallbackTable *)owner->state;
        if (table != 0) {
            callback = table->entries[data->type].callback;
            if (callback != 0) {
                saved = SwapGlobalPointerFromRegisterClobber(table->entries[data->type].globalPointer);
                result = callback(owner, data, table->entries[data->type].argument);
                ReadGlobalPointerClobber();
                WriteGlobalPointerClobber(saved);
            }
        }
    }
    return result;
}
