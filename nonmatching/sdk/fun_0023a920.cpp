/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "types.h"
#include "ps2inline.h"

struct CallbackEntry {
    void (*fn)(void *, s32);
    s32 arg;
    u32 gp;
    u32 reserved;
};

extern CallbackEntry B_0044E708[32];
extern CallbackEntry *D_002C5A50;
extern s32 D_002C5A54;

u32 func_0023A920(s32 useTable, void *a1) {
    CallbackEntry *table;
    CallbackEntry *entry;
    s32 count;
    s32 remaining;
    u32 savedGlobalPointer;
    u32 result;

    if (useTable) {
        count = 32;
        table = B_0044E708;
    } else {
        table = D_002C5A50;
        count = D_002C5A54;
    }
    savedGlobalPointer = ReadGlobalPointerClobber();
    if (count > 0) {
        entry = table;
        remaining = count;
        do {
            if (entry->fn != 0) {
                SwapGlobalPointerFromRegisterClobber(entry->gp);
                entry->fn(a1, entry->arg);
            }
            remaining--;
            entry++;
        } while (remaining != 0);
    }
    result = ReadGlobalPointerClobber();
    WriteGlobalPointerClobber(savedGlobalPointer);
    return result;
}
