#include "alarm.h"
extern AlarmState D_002C5A30;
extern s64 func_0023A1D0(void);
extern void func_00239E68(AlarmSlot *);
extern void func_00239CD8(s64);
int func_0023A2F0(u32 handle) {
    AlarmSlot * slot = (AlarmSlot *)(uptr)((handle >> 10) << 6);
    s64 now;
    if ((int)handle < 0 || (handle & 0x3FF) != slot->id) return 0x80008002;
    if ((u32)(&D_002C5A30)->current == handle) return 0x80000010;
    if (slot->flags & 1) return 1;
    now = func_0023A1D0();
    slot->interval = now;
    slot->flags |= 1;
    if (slot->flags & 2) {
        func_00239E68(slot);
        func_00239CD8(now);
    }
    return 0;
}
