// SPDX-License-Identifier: GPL-3.0-or-later
#include "types.h"
struct SortItem { s32 a, b, key; };
struct SortList { SortItem **items; s32 count; };
extern "C" void func_0023F2D8(SortList *dest, SortList *src)
{
    s32 remaining = src->count;
    if (!remaining) return;
    s32 count = dest->count;
    s32 index = count - 1;
    s32 output = count + remaining - 1;
    while (remaining) {
        SortItem *item = src->items[--remaining];
        while (index >= 0 && dest->items[index]->key > item->key) {
            dest->items[output--] = dest->items[index--];
        }
        dest->items[output--] = item;
    }
    dest->count = count + src->count;
}
