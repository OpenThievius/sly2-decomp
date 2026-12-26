/* SPDX-License-Identifier: GPL-3.0-or-later */


#include "alarm.h"
extern AlarmState D_002C5A30;

void func_00239AC0(u32 mode);
void func_00239AD0(u32 compare);

/* Programs timer 2's compare register for the earliest pending alarm. */
void func_00239CD8(u64 now)
{
    AlarmSlot *node;
    u32 mode;
    u32 shift;
    u64 bound;
    u64 candidate;

    node = D_002C5A30.head;
    if (D_002C5A30.current >= 0)
        return;
    mode = *(volatile u32 *)0x10001010;
    if (node == 0) {
        func_00239AD0(0);
        func_00239AC0(mode & ~0x800);
        return;
    }
    bound = node->time + node->interval - node->base;
    node = node->next;
    if (node != 0) {
        candidate = node->time + node->interval - node->base;
        if (candidate < bound + 0x7333) {
            bound = candidate;
            while ((node = node->next) != 0) {
                candidate = node->time + node->interval - node->base;
                if (candidate < bound + 0x7333)
                    bound = candidate;
                else
                    break;
            }
        }
    }
    shift = mode & 3;
    if ((s64)(bound - now) < 0x7333) {
        func_00239AD0(*(volatile u32 *)0x10001000 + (u32)(0x7333UL >> (shift << 2)));
        func_00239AC0(mode & ~0x800);
        return;
    }
    func_00239AC0(mode & ~0x800);
    func_00239AD0((u32)(bound >> (shift << 2)));
}
