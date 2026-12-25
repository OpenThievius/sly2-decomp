/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "types.h"
#include "ps2inline.h"

/* what ReferThreadStatus fills in */
typedef struct ThreadStatus {
    /* 0x00 */ int state; /* 0x10: dormant */
    /* 0x04 */ int entry;
    /* 0x08 */ u8 *stack;
    /* 0x0C */ int stackSize;
    /* 0x10 */ int fields_0x10[8];
} ThreadStatus;

typedef union SavedRegister {
    QW quad;
    s32 word;
    s64 value[2];
} SavedRegister;

/* the register context a thread starts from, at the top of its stack */
typedef struct ThreadContext {
    /* 0x000 */ SavedRegister registers[28];
    /* 0x1C0 */ SavedRegister gp;
    /* 0x1D0 */ SavedRegister sp;
    /* 0x1E0 */ SavedRegister fp;
    /* 0x1F0 */ SavedRegister ra;
    /* 0x200 */ QW floats[8];
    u8 unknown_0x280[0x20];
} ThreadContext;

extern int func_00235100(void);
extern int func_00239450(void);
extern int func_002394A0(void);
extern int ReferThreadStatus(int threadId, ThreadStatus *status);
extern int StartThread(int threadId, int argument);

int func_002355E0(int threadId, int argument)
{
    ThreadStatus status;
    ThreadContext *context;
    int result;

    if (func_00235100() != 0)
        return -1;
    if (func_00239450() == 0)
        return -1;
    result = ReferThreadStatus(threadId, &status);
    if (result < 0) {
        func_002394A0();
        return result;
    }
    if (status.state != 0x10) {
        func_002394A0();
        return -1;
    }
    context = (ThreadContext *)(status.stack + status.stackSize - sizeof(ThreadContext));
    StoreZeroQuadword(context, 0x0);
    StoreZeroQuadword(context, 0x10);
    StoreZeroQuadword(context, 0x20);
    StoreZeroQuadword(context, 0x30);
    StoreZeroQuadword(context, 0x40);
    StoreZeroQuadword(context, 0x50);
    StoreZeroQuadword(context, 0x60);
    StoreZeroQuadword(context, 0x70);
    StoreZeroQuadword(context, 0x80);
    StoreZeroQuadword(context, 0x90);
    StoreZeroQuadword(context, 0xa0);
    StoreZeroQuadword(context, 0xb0);
    StoreZeroQuadword(context, 0xc0);
    StoreZeroQuadword(context, 0xd0);
    StoreZeroQuadword(context, 0xe0);
    StoreZeroQuadword(context, 0xf0);
    StoreZeroQuadword(context, 0x100);
    StoreZeroQuadword(context, 0x110);
    StoreZeroQuadword(context, 0x120);
    StoreZeroQuadword(context, 0x130);
    StoreZeroQuadword(context, 0x140);
    StoreZeroQuadword(context, 0x150);
    StoreZeroQuadword(context, 0x160);
    StoreZeroQuadword(context, 0x170);
    StoreZeroQuadword(context, 0x180);
    StoreZeroQuadword(context, 0x190);
    StoreZeroQuadword(context, 0x1a0);
    StoreZeroQuadword(context, 0x1b0);
    StoreZeroQuadword(context, 0x200);
    StoreZeroQuadword(context, 0x210);
    StoreZeroQuadword(context, 0x220);
    StoreZeroQuadword(context, 0x230);
    StoreZeroQuadword(context, 0x240);
    StoreZeroQuadword(context, 0x250);
    StoreZeroQuadword(context, 0x260);
    StoreZeroQuadword(context, 0x270);
    StoreWidenedWord(context, 0x40, argument);
    WidenSavedWord(context, 0x1C0);
    WidenSavedWord(context, 0x1D0);
    WidenSavedWord(context, 0x1E0);
    WidenSavedWord(context, 0x1F0);
    func_002394A0();
    return StartThread(threadId, argument);
}
