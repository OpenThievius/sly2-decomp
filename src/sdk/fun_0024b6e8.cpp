/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "types.h"
#include "sly2.h"
#include "ps2inline.h"

typedef struct CallbackEntry { u8 unknown_0x0[0x10]; s32 argument; } CallbackEntry;
typedef struct CallbackTable { u8 unknown_0x0[0x18]; s32 (*callback)(void *, s32 *, s32); s32 argument; u32 globalPointer; } CallbackTable;
typedef struct CallbackOwner { u8 unknown_0x0[0x40]; CallbackTable *table; } CallbackOwner;

extern "C" s32 func_0024B6E8(CallbackOwner *owner)
{
    CallbackTable *table;
    s32 (*callback)(void *, s32 *, s32);
    union IndexSlot { VECTOR vector; s32 index; } slot;
    VECTOR vecUnused; // frame: untouched 16-byte slot
    slot.index = 1;
    u32 saved;
    if (owner != 0) {
        table = owner->table;
        if (table != 0) {
            callback = table->callback;
            if (callback != 0) {
                saved = SwapGlobalPointerFromRegisterClobber(table->globalPointer);
                callback(owner, &slot.index, ((CallbackEntry *)((char *)table + slot.index * 12))->argument);
                ReadGlobalPointerClobber();
                WriteGlobalPointerClobber(saved);
            }
        }
    }
    return 1;
}
