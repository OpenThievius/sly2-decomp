// SPDX-License-Identifier: GPL-3.0-or-later
// Behaviour: sets an alarm slot's callback, interval and argument (a null callback removes it), then reprograms timer 2. Returns 0x80008002 for a stale handle and
// 0x80000010 for the alarm whose callback is running.
#include "types.h"
#include "ps2inline.h"
typedef struct AlarmSlot {
    struct AlarmSlot *next;
    s32 field04;
    u32 id;
    u32 flags;
    s64 interval;
    s64 base;
    s64 time;
    void (*callback)(void);
    u32 globalPointer;
    void *argument;
} AlarmSlot;
typedef struct AlarmState {
    s64 ticks;
    s32 field08;
    s32 generation;
    s32 count;
    AlarmSlot *freeList;
    AlarmSlot *head;
    volatile u32 current; // volatile-ok: set and cleared by the alarm interrupt handler func_00239F28 (sw at 0x23A02C, 0x23A0E0)
} AlarmState;
extern AlarmState D_002C5A30;
extern s64 func_0023A1D0(void);
extern void func_00239E68(AlarmSlot *);
extern AlarmSlot *func_00239EF0(AlarmSlot *);
extern void func_00239CD8(s64);
s32 func_0023A420(u32 handle, s64 time, void (*callback)(void), void *argument)
{
    AlarmSlot *slot = (AlarmSlot *)(uptr)((handle >> 10) << 6);
    if ((s32)handle < 0 || (handle & 0x3FF) != slot->id) return 0x80008002;
    if ((&D_002C5A30)->current == handle) return 0x80000010;
    if (slot->flags & 2) func_00239EF0(slot);
    slot->callback = callback;
    if (callback == 0) {
        slot->flags &= ~2;
    } else {
        slot->time = time;
        slot->flags |= 2;
        StoreGlobalPointerClobber(&slot->globalPointer);
        slot->argument = argument;
        if (slot->flags & 1) func_00239E68(slot);
    }
    func_00239CD8(func_0023A1D0());
    return 0;
}
