#include "types.h"
#define EE_REGISTER(type, address) (*(type *)(address))
#include "ps2inline.h"
typedef struct AlarmSlot {
    struct AlarmSlot *next;
    s32 field04;
    u32 id;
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
    volatile s64 ticks; // volatile-ok: advanced by this handler and read by the alarm routines
    s32 field08;
    s32 generation;
    volatile s32 count; // volatile-ok: alarm count changed by this interrupt handler and the alarm routines
    AlarmSlot *freeList;
    AlarmSlot *head;
    volatile s32 current; // volatile-ok: set and cleared by this alarm interrupt handler
} AlarmState;
extern AlarmState D_002C5A30;
extern void func_00239AC0(u32);
extern void func_00239CD8(s64);
extern void func_00239E68(AlarmSlot *);
extern AlarmSlot *func_00239EF0(AlarmSlot *);

static inline s64 ReadAlarmTime(void)
{
    u32 mode;
    u32 count;
    count = EE_REGISTER(volatile u32, 0x10001000);
    mode = EE_REGISTER(volatile u32, 0x10001010);
    if (mode & 0x800) {
        D_002C5A30.ticks++;
        func_00239AC0(mode & 0xFFFFFBFF);
        count = EE_REGISTER(volatile u32, 0x10001000);
    }
    return (((s64)D_002C5A30.ticks << 16) | count) << ((mode & 3) * 4);
}

s32 func_00239F28(s32 channel, s32 cause, s32 argument)
{
    AlarmSlot *slot;
    AlarmSlot *next;
    s64 now;
    s64 result;
    s64 key;
    s64 lateness;

    if (EE_REGISTER(volatile u32, 0x10001010) & 0x400) {
        slot = D_002C5A30.head;
        while (slot != 0) {
            key = slot->time + slot->interval - slot->base;
            now = ReadAlarmTime();
            if (now < (u64)key) break;
            next = func_00239EF0(slot);
            lateness = now + slot->base - slot->interval;
            D_002C5A30.current = ((u32)slot << 4) | slot->id;
            LoadGlobalPointer((const u32 *)&slot->globalPointer);
            result = slot->callback(((u32)slot << 4) | slot->id, slot->time,
                                    lateness, slot->argument, argument);
            if (result == 0) {
                slot->flags &= 0xFFFFFFFD;
            } else if (result == -1) {
                slot->id = 0;
                slot->flags = 0;
                slot->next = D_002C5A30.freeList;
                D_002C5A30.freeList = slot;
                D_002C5A30.count--;
            } else {
                if ((u64)result < 0x3999) result = 0x3999;
                slot->time += result;
                func_00239E68(slot);
            }
            slot = next;
        }
    }
    D_002C5A30.current = -1;
    func_00239CD8(ReadAlarmTime());
    now = ReadAlarmTime();
    MemoryBarrier();
    EnableInterrupts();
    return 0;
}
