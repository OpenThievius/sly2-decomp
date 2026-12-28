#include "types.h"
#include "interrupts.h"
#include "alarm.h"
extern AlarmCall *B_0044E700;
extern int func_0023A298(void);
extern s32 func_0023A3A0(int);
extern s32 func_0023A518(int, int, void (*)(void), AlarmCall *);
extern int AlarmCallTrampoline(void);
static inline AlarmCall *SlotPop(void) {
    AlarmCall *head = B_0044E700;
    if (head != 0) {
        B_0044E700 = head->next;
    }
    return head;
}
static inline void SlotPush(AlarmCall *entry) {
    entry->next = B_0044E700;
    B_0044E700 = entry;
    entry->id = 0;
}
int func_0023A6C8(int arg0, int arg1, int arg2) {
    int flag;
    AlarmCall *slot;
    int id;
    if (arg1 == 0) {
        return 0x80000016;
    }
    flag = DIntr();
    slot = SlotPop();
    if (slot == 0) {
        if (flag != 0) {
            EIntr();
        }
        return 0x80008005;
    }
    id = func_0023A298();
    if (id < 0) {
        SlotPush(slot);
        if (flag == 0) {
            return id;
        }
        EIntr();
        return id;
    }
    slot->function = (s32 (*)(s32, s32, s32, s32))arg1;
    slot->argument = arg2;
    slot->id = id;
    func_0023A518(id, arg0, AlarmCallTrampoline, slot);
    func_0023A3A0(id);
    if (flag != 0) {
        EIntr();
    }
    return ((sptr)slot << 4) | (id & 0xFE) | 1;
}
