// SPDX-License-Identifier: GPL-3.0-or-later
#include "types.h"
extern "C" {
struct FreeEntry_23A228 { FreeEntry_23A228 *next; int f_4; volatile int id; volatile int f_c; int f_10; int f_14; volatile s64 f_18; int f_20; int f_24; volatile int f_28; };  // volatile-ok: SDK semaphore-like table entry shared with interrupt handlers
struct Pool_23A228 { u8 unknown_0x0[0xC]; volatile int f_c; int f_10; FreeEntry_23A228 *head; };  // volatile-ok: SDK table counter shared with interrupt handlers
extern Pool_23A228 D_002C5A30;
s32 func_0023A228(void) {
    Pool_23A228 *pool = &D_002C5A30;
    FreeEntry_23A228 *entry = pool->head;
    if (entry == 0) {
        return 0x80008005;
    }
    s32 index = (s32) entry << 4;
    pool->f_10 = pool->f_10 + 1;
    entry->f_28 = 0;
    entry->f_c = 0;
    pool->head = entry->next;
    int count = pool->f_c + 1;
    entry->f_18 = 0;
    pool->f_c = count;
    entry->id = ((pool->f_c * 2) & 0x3FE) | 1;
    return index | entry->id;
}
}
