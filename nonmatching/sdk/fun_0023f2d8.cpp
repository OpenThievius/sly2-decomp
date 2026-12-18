// SPDX-License-Identifier: GPL-3.0-or-later
#include "types.h"
struct SortItem { s32 a, b, key; };
struct SortList { SortItem **items; s32 count; };
extern "C" void func_0023F2D8(SortList *dest, SortList *src)
{
    s32 remaining = src->count;
    if (remaining == 0)
        return;
    s32 count = dest->count;
    s32 left = count;
    SortItem **from = src->items + remaining;
    SortItem **end = dest->items + count;
    SortItem **out = end + remaining;
    do {
        SortItem *item = *--from;
        --remaining;
        while (left != 0 && end[-1]->key - item->key > 0) {
            *--out = *--end;
            --left;
        }
        *--out = item;
    } while (remaining != 0);
    dest->count = count + src->count;
}
