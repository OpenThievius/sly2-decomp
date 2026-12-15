#include "types.h"
#include "ps2inline.h"

struct Node23A420 {
    u8 unknown_0x0[0x8];
    s32 field8;
    s32 flagsC;
    u8 unknown_0x10[0xC];
    s32 field1C;
    s64 field20;
    s32 field28;
    u32 globalPointer;
    s32 field30;
};

extern void func_00239CD8(s32);
extern void func_00239E68(struct Node23A420 *);
extern void func_00239EF0(struct Node23A420 *);
extern s32 func_0023A1D0(void);
struct AlarmControl {
    s64 ticks;
    s32 field08, generation, count;
    void *freeList, *head;
    volatile s32 current; // volatile-ok: updated by the alarm interrupt handler
};
extern struct AlarmControl D_002C5A30;

s32 func_0023A420(u32 arg0, s64 arg1, s32 arg2, s32 arg3)
{
    struct Node23A420 *node;
    s32 result;

    node = (struct Node23A420 *)(((s32)(arg0 >> 0xA)) << 6);
    if ((s32)arg0 < 0 || (arg0 & 0x3FF) != node->field8) {
        result = 0x80008002;
    } else if ((&D_002C5A30)->current == arg0) {
        result = 0x80000010;
    } else {
        if (node->flagsC & 2) {
            func_00239EF0(node);
        }
        node->field28 = arg2;
        if (arg2 == 0) {
            node->flagsC = node->flagsC & 0xFFFFFFFD;
        } else {
            node->field20 = arg1;
            node->flagsC = node->flagsC | 2;
            node->globalPointer = ReadGlobalPointerClobber();
            node->field30 = arg3;
            if (node->flagsC & 1) {
                func_00239E68(node);
            }
        }
        func_00239CD8(func_0023A1D0());
        result = 0;
    }
    return result;
}
