/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "types.h"
#include "ps2inline.h"
/* The record the libmpeg callbacks receive as their second argument (retail's symbols for the registered callbacks name it
   sceMpegCbData, e.g. FMpegDecodeVideo__FP7sceMpegP13sceMpegCbDataP5CMpeg). The game's callbacks read no field of it; this function
   sets its first word to the callback's slot number, and the frame shows it is 0x20 bytes. */
typedef struct sceMpegCbData {
    s32 type;
    u8 unknown_0x4[0x1C];
} sceMpegCbData;
typedef struct CallbackEntry {
    s32 (*callback)(void *, sceMpegCbData *, s32);
    s32 argument;
    u32 globalPointer;
} CallbackEntry;
typedef struct CallbackTable {
    u8 unknown_0x0[0xC];
    CallbackEntry entries[1];
} CallbackTable;
typedef struct CallbackOwner {
    u8 unknown_0x0[0x40];
    CallbackTable *table;
} CallbackOwner;
s32 func_0024B6E8(CallbackOwner *owner)
{
    sceMpegCbData request;
    CallbackTable *table;
    u32 saved;
    s32 (*callback)(void *, sceMpegCbData *, s32);
    request.type = 1;
    if (owner != 0) {
        table = owner->table;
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
    return 1;
}
