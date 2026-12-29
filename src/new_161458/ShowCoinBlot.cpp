#include "sw.h"
#include "blot.h"
extern "C" {
void ShowCoinBlot(SW *psw) {
    BLOT *pblot = (BLOT *)psw->ahudblot[1].plo;
    if (pblot != 0) {
        pblot->Select(-1);
        ResetBlotVisibleTime(pblot);
    }
}
}
