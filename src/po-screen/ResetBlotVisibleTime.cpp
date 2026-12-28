#include "blot.h"
#include "clock.h"

extern "C" void ResetBlotVisibleTime(BLOT *pblot) {
    if (pblot->blots == BLOT_STATE_VISIBLE) {
        pblot->time = g_2dded0.tReal;
    }
}
