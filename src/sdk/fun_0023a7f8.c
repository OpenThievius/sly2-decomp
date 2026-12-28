#include "types.h"
#include "interrupts.h"
#include "alarm.h"
extern AlarmCall *B_0044E700;
extern int func_0023A228(void);
extern int func_0023A2F0(int);
extern s32 func_0023A420(int, int, void (*)(void), AlarmCall *);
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
int func_0023A7F8(int arg0, int arg1, int arg2) {
    AlarmCall *slot;
    int id;
    if (arg1 == 0) {
        return 0x80000016;
    }
    slot = SlotPop();
    if (slot == 0) {
        return 0x80008005;
    }
    id = func_0023A228();
    if (id < 0) {
        SlotPush(slot);
        return id;
    }
    slot->function = (s32 (*)(s32, s32, s32, s32))arg1;
    slot->argument = arg2;
    slot->id = id;
    func_0023A420(id, arg0, AlarmCallTrampoline, slot);
    func_0023A2F0(id);
    return ((sptr)slot << 4) | (id & 0xFE) | 1;
}
