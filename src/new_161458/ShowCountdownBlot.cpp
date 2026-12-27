#include "sw.h"
#include "blot.h"
#include "clock.h"
extern "C" {
void ShowCountdownBlot(SW *psw, float delay) {
    BLOT *pblot = (BLOT *)psw->ahudblot[3].plo;
    if (pblot != 0) {
        pblot->field_0x8C = 0;
        pblot->Select(-1);
    }
    psw->tEmit = g_2dded0.t + delay;
}
}
