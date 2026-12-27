// SPDX-License-Identifier: GPL-3.0-or-later
#include "sw.h"
#include "blot.h"
extern "C" {
void HideCountdownBlot(SW *psw) {
    BLOT *pblot = (BLOT *)psw->ahudblot[3].plo;
    if (pblot != 0) {
        pblot->Hide();
    }
    psw->tEmit = 0.0f;
}

}
