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
    CallbackEntry *entry;
    u32 saved;
    if (owner != 0) {
        table = owner->table;
        if (table != 0) {
            entry = &table->entries[*index];
            if (entry->callback != 0) {
                saved = ReadGlobalPointer();
                WriteGlobalPointer(entry->globalPointer);
                result = entry->callback(owner, index, table->entries[*index].argument);
                ReadGlobalPointer();
                WriteGlobalPointer(saved);
            }
        }
    }
    return result;
}
