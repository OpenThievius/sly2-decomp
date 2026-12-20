// SPDX-License-Identifier: GPL-3.0-or-later
// Behaviour: takes an alarm slot off the free list, clears it, gives it a fresh id and returns its handle (slot << 4 | id), or 0x80008005 when none is free.
#include "types.h"
typedef struct AlarmSlot {
    struct AlarmSlot *next;
    s32 field04;
    volatile u32 id; // volatile-ok: cleared by the alarm interrupt handler func_00239F28 when a callback returns -1
    u32 flags;
    s64 interval;
    s64 base;
    s64 time;
    s32 (*callback)(u32, s64, s64, s32, s32);
    s32 globalPointer;
    s32 argument;
    s32 pad[3];
} AlarmSlot;
typedef struct AlarmState {
    volatile s64 ticks; // volatile-ok: advanced by the alarm interrupt handler func_00239F28 and read by the alarm routines
    s32 field08;
    volatile s32 generation; // volatile-ok: alarm state shared with the alarm interrupt handler func_00239F28; retail reloads it right after its store
    volatile s32 count; // volatile-ok: alarm count changed by the alarm interrupt handler func_00239F28 and the alarm routines
    AlarmSlot *freeList;
    AlarmSlot *head;
    volatile s32 current; // volatile-ok: set and cleared by the alarm interrupt handler func_00239F28
} AlarmState;
extern AlarmState D_002C5A30;
s32 func_0023A228(void)
{
    AlarmSlot *slot = (&D_002C5A30)->freeList;
    if (slot == 0) {
        return 0x80008005;
    }
    (&D_002C5A30)->count++;
    slot->callback = 0;
    slot->flags = 0;
    (&D_002C5A30)->freeList = slot->next;
    (&D_002C5A30)->generation++;
    slot->base = 0;
    slot->id = (((&D_002C5A30)->generation * 2) & 0x3FE) | 1;
    return ((s32)slot << 4) | slot->id;
}
