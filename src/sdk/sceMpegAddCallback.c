/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "types.h"
#include "ps2inline.h"
typedef struct CallbackEntry { s32 callback; s32 argument; u32 globalPointer; } CallbackEntry;
typedef struct CallbackTable { u8 unknown_0x0[0xC]; CallbackEntry entries[1]; } CallbackTable;
typedef struct CallbackOwner { u8 unknown_0x0[0x40]; CallbackTable *table; } CallbackOwner;
s32 sceMpegAddCallback(CallbackOwner *owner, s32 type, s32 callback, s32 argument)
{
    CallbackTable *table = owner->table;
    s32 previous = table->entries[type].callback;
    table->entries[type].callback = callback;
    table->entries[type].argument = argument;
    table->entries[type].globalPointer = ReadGlobalPointer();
    return previous;
}
