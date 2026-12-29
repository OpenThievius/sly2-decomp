/* SPDX-License-Identifier: GPL-3.0-or-later */


#include "alarm.h"
extern AlarmState g_alarmpool;

void SetT2Mode(u32 mode);
void SetT2Comp(u32 compare);

/* Programs timer 2's compare register for the earliest pending alarm. */
void SetNextTimerCompare(u64 now)
{
    AlarmSlot *node;
    u32 mode;
    u32 shift;
    u64 bound;
    u64 candidate;

    node = g_alarmpool.head;
    if (g_alarmpool.current >= 0)
        return;
    mode = *(volatile u32 *)0x10001010;
    if (node == 0) {
        SetT2Comp(0);
        SetT2Mode(mode & ~0x800);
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
        SetT2Comp(*(volatile u32 *)0x10001000 + (u32)(0x7333UL >> (shift << 2)));
        SetT2Mode(mode & ~0x800);
        return;
    }
    SetT2Mode(mode & ~0x800);
    SetT2Comp((u32)(bound >> (shift << 2)));
}
