// SPDX-License-Identifier: GPL-3.0-or-later
// Behaviour: sets an alarm slot's callback, interval and argument (a null callback removes it), then reprograms timer 2. Returns 0x80008002 for a stale handle and
// 0x80000010 for the alarm whose callback is running.
#include "types.h"
#include "alarm.h"
#include "ps2inline.h"
extern AlarmState g_alarmpool;
extern s64 func_0023A1D0(void);
extern void InsertTimerAlarm(AlarmSlot *);
extern AlarmSlot *RemoveTimerAlarm(AlarmSlot *);
extern void SetNextTimerCompare(s64);
s32 func_0023A420(u32 handle, s64 time, void (*callback)(void), void *argument)
{
    AlarmSlot *slot = (AlarmSlot *)(uptr)((handle >> 10) << 6);
    if ((s32)handle < 0 || (handle & 0x3FF) != slot->id) return 0x80008002;
    if ((&g_alarmpool)->current == handle) return 0x80000010;
    if (slot->flags & 2) RemoveTimerAlarm(slot);
    slot->callback = (s32 (*)(u32, s64, s64, s32, s32))callback;
    if (callback == 0) {
        slot->flags &= ~2;
    } else {
        slot->time = time;
        slot->flags |= 2;
        StoreGlobalPointerClobber(&slot->globalPointer);
        slot->argument = (s32)argument;
        if (slot->flags & 1) InsertTimerAlarm(slot);
    }
    SetNextTimerCompare(func_0023A1D0());
    return 0;
}
