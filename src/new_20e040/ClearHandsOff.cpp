// SPDX-License-Identifier: GPL-3.0-or-later
#include "sw.h"
#include "joy.h"

extern "C" {
void DecrementSwBinocCount(SW *psw);
void DecrementSwShowCount(SW *psw);
void ClearPadSelectFlags(int grfusr);
void ForgetPadButtons(JOY *pjoy, int grfbtn);
extern JOY B_002DFC00;

void ClearHandsOff(SW *psw, int grf) {
    int chandsOff = psw->chandsOff - 1;
    psw->chandsOff = chandsOff;
    if (chandsOff == 0) {
        ClearPadSelectFlags(2);
        ForgetPadButtons(&B_002DFC00, 8);
    }
    if (grf & 1) {
        DecrementSwShowCount(psw);
    }
    if (grf & 2) {
        DecrementSwBinocCount(psw);
    }
}
}
