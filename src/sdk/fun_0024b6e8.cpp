/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "types.h"
#include "sly2.h"
#include "ps2inline.h"
#include "mpegcallback.h"

typedef struct CallbackOwner { u8 unknown_0x0[0x40]; CallbackTable *table; } CallbackOwner;

extern "C" s32 func_0024B6E8(CallbackOwner *owner)
{
    CallbackTable *table;
    s32 (*callback)(void *, s32 *, s32);
    union IndexSlot { VECTOR vector; s32 index; } slot;
    VECTOR vecUnused; // never used
    slot.index = 1;
    u32 saved;
    if (owner != 0) {
        table = owner->table;
        if (table != 0) {
            callback = (s32 (*)(void *, s32 *, s32))table->entries[1].callback;
            if (callback != 0) {
                saved = SwapGlobalPointerFromRegisterClobber(table->entries[1].globalPointer);
                callback(owner, &slot.index, table->entries[slot.index].argument);
                ReadGlobalPointerClobber();
                WriteGlobalPointerClobber(saved);
            }
        }
    }
    return 1;
}
