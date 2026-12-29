#include "types.h"
#include "ps2inline.h"
#include "interrupts.h"
s32 DeleteSema(s32);
s32 SignalSema(s32);
void func_0023AE20(s32);
extern s32 D_002C6754;
extern s32 D_002C6760[];
extern s32 D_002C6768;
extern s32 g_idSemaCdScmd;
extern s32 D_002C6770;
extern s32 g_cdFuncCurrent;
void ShutdownCd(void) {
    s32 result;
    if (D_002C6754 != 0) {
        g_cdFuncCurrent = -1;
    SchedulingBarrier(); // fence-ok: keeps the first SignalSema call after the store of g_cdFuncCurrent, as retail orders them (6 words)
        SignalSema(D_002C6760[0]);
    }
    DeleteSema(D_002C6768);
    DeleteSema(g_idSemaCdScmd);
    DeleteSema(D_002C6770);
    DeleteSema(D_002C6760[0]);
    result = DIntr();
    func_0023AE20(0x80000012);
    if (result != 0) {
        EIntr();
    }
}
