#include "blot.h"
#include "clock.h"

extern "C" void func_00212A30(BLOT *pblot) {
    if (pblot->blots == BLOT_STATE_VISIBLE) {
        pblot->time = g_2dded0.tReal;
    }
}
