#include "types.h"
#include "ee.h"
#include "interrupts.h"
extern "C" {
struct AlarmBlock_44C300 { AlarmBlock_44C300 *next; u8 unknown_0x4[0x3C]; };
struct AlarmState_2C5A30 { s64 ticks; s32 handlerId; s32 pad0C; s32 field10; AlarmBlock_44C300 *pool; };
s32 AddIntcHandler2(s32, void *, s32, s32);
s32 EnableIntc(s32);
void SetT2Count(s32);
void SetT2Mode(s32);
void SetT2Comp(s32);
s32 InitAlarmCallPool(void);
void *memset(void *, s32, u32);
extern AlarmBlock_44C300 g_aalarmslot[128];
extern AlarmState_2C5A30 g_alarmpool;
extern char HandleTimerInterrupt[];
s32 InitAlarmTimer(s32 flags) {
    if (g_alarmpool.handlerId >= 0) {
        return 0x80008001;
    }
    g_alarmpool.ticks = 0;
    g_alarmpool.field10 = 0;
    memset(g_aalarmslot, 0, 0x2000);
    g_alarmpool.pool = g_aalarmslot;
    for (s32 i = 0x7F; i >= 0; i--) {
        g_aalarmslot[i].next = &g_aalarmslot[i + 1];
    }
    g_aalarmslot[0x7F].next = 0;
    InitAlarmCallPool();
    s32 handlerId = AddIntcHandler2(0xB, HandleTimerInterrupt, 0, 0);
    if (handlerId < 0) {
        return 0x80009021;
    }
    g_alarmpool.handlerId = handlerId;
    s32 hadPending = DIntr();
    s32 control = EE_REGISTER(volatile s32, 0x10001010);
    control = (control & 0xFFFFFFFC) | flags;
    control |= 0x300;
    if (!(control & 0x80)) {
        SetT2Count(0);
        control |= 0xC80;
        SetT2Comp(0xFFFF);
    }
    SetT2Mode(control);
    EnableIntc(0xB);
    if (hadPending != 0) {
        EIntr();
    }
    return 0;
}
}
