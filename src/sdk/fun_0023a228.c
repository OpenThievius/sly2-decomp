// SPDX-License-Identifier: GPL-3.0-or-later
// Behaviour: takes an alarm slot off the free list, clears it, gives it a fresh id and returns its handle (slot << 4 | id), or 0x80008005 when none is free.
#include "types.h"
#include "alarm.h"
extern AlarmState g_alarmpool;
s32 func_0023A228(void)
{
    AlarmSlot *slot = (&g_alarmpool)->freeList;
    if (slot == 0) {
        return 0x80008005;
    }
    (&g_alarmpool)->count++;
    slot->callback = 0;
    slot->flags = 0;
    (&g_alarmpool)->freeList = slot->next;
    (&g_alarmpool)->generation++;
    slot->base = 0;
    slot->id = (((&g_alarmpool)->generation * 2) & 0x3FE) | 1;
    return ((s32)slot << 4) | slot->id;
}
