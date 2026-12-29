#include "types.h"
#define EE_REGISTER(type, address) (*(type *)(address))
#include "ps2inline.h"
#include "alarm.h"
#include "sdk_api.h"
extern AlarmState g_alarmpool;
extern "C" void SetT2Mode(int value);
extern "C" void SetNextTimerCompare(u64 now);
extern "C" void InsertTimerAlarm(AlarmSlot *);

static inline s64 ReadAlarmTime(void)
{
    u32 count = EE_REGISTER(volatile u32, 0x10001000);
    u32 mode = EE_REGISTER(volatile u32, 0x10001010);
    if (mode & 0x800) {
        g_alarmpool.ticks++;
        SetT2Mode(mode & 0xFFFFFBFF);
        count = EE_REGISTER(volatile u32, 0x10001000);
    }
    return (((s64)g_alarmpool.ticks << 16) | count) << ((mode & 3) * 4);
}

s32 HandleTimerInterrupt(s32 channel, s32 cause, s32 argument)
{
    AlarmSlot *slot;
    AlarmSlot *next;
    s64 now;
    s64 result;
    s64 key;
    s64 lateness;

    if (EE_REGISTER(volatile u32, 0x10001010) & 0x400) {
        slot = g_alarmpool.head;
        while (slot != 0) {
            key = slot->time + slot->interval - slot->base;
            now = ReadAlarmTime();
            if (now < (u64)key) break;
            next = RemoveTimerAlarm(slot);
            lateness = now + slot->base - slot->interval;
            g_alarmpool.current = ((u32)slot << 4) | slot->id;
            LoadGlobalPointer((const u32 *)&slot->globalPointer);
            result = slot->callback(((u32)slot << 4) | slot->id, slot->time,
                                    lateness, slot->argument, argument);
            if (result == 0) {
                slot->flags &= 0xFFFFFFFD;
            } else if (result == -1) {
                slot->id = 0;
                slot->flags = 0;
                slot->next = g_alarmpool.freeList;
                g_alarmpool.freeList = slot;
                g_alarmpool.count--;
            } else {
                if ((u64)result < 0x3999) result = 0x3999;
                slot->time += result;
                InsertTimerAlarm(slot);
            }
            slot = next;
        }
    }
    g_alarmpool.current = -1;
    SetNextTimerCompare(ReadAlarmTime());
    now = ReadAlarmTime();
    MemoryBarrier();
    EnableInterrupts();
    return 0;
}
