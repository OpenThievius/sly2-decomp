/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "types.h"
#include "ps2inline.h"
typedef struct CallbackEntry { s32 (*callback)(void *, s32 *, s32); s32 argument; u32 globalPointer; } CallbackEntry;
typedef struct CallbackTable { u8 unknown_0x0[0xC]; CallbackEntry entries[1]; } CallbackTable;
typedef struct CallbackOwner { u8 unknown_0x0[0x40]; CallbackTable *table; } CallbackOwner;
s32 func_0024B670(CallbackOwner *owner, s32 *index)
{
    s32 result = 0;
    CallbackTable *table;
    u32 saved;
    s32 (*callback)(void *, s32 *, s32);
    if (owner != 0) {
        table = owner->table;
        if (table != 0) {
            callback = table->entries[*index].callback;
            if (callback != 0) {
                saved = SwapGlobalPointerFromRegisterClobber(table->entries[*index].globalPointer);
                result = callback(owner, index, table->entries[*index].argument);
                ReadGlobalPointerClobber();
                WriteGlobalPointerClobber(saved);
            }
        }
    }
    return result;
}
