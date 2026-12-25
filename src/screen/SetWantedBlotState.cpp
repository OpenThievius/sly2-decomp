#include "blot.h"
#include "clock.h"

extern "C" void SetWantedBlotState(BLOT *arg0, s32 arg1) {
    if (arg0->field_0x64 != arg1) {
        arg0->field_0x64 = arg1;
        arg0->tLast = g_2dded0.tReal;
    }
}
