#include "blot.h"
#include "clock.h"

extern "C" void SetWantedBlotState(BLOT *pblot, s32 state) {
    if (pblot->field_0x64 != state) {
        pblot->field_0x64 = state;
        pblot->tLast = g_2dded0.tReal;
    }
}
