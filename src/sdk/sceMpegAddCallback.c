/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "types.h"
#include "ps2inline.h"
#include "mpegcallback.h"
s32 sceMpegAddCallback(MPEGHANDLE *owner, s32 type, s32 callback, s32 argument)
{
    CallbackTable *table = (CallbackTable *)owner->state;
    s32 previous = (s32)table->entries[type].callback;
    table->entries[type].callback = (s32 (*)(void *, sceMpegCbData *, s32))callback;
    table->entries[type].argument = argument;
    table->entries[type].globalPointer = ReadGlobalPointer();
    return previous;
}
