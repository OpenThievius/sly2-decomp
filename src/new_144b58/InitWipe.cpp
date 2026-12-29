// SPDX-License-Identifier: GPL-3.0-or-later
#include "wipe.h"
#include "sw.h"

extern "C" {
void InitSo(SO *pso);
void SetAloFreezeMode(LO *plo, int freezeMode);

void InitWipe(WIPE *pwipe) {
    InitSo(pwipe);
    pwipe->wipes = -1;
    SetAloFreezeMode(pwipe, 1);
    if (!(pwipe->grfSw & 1)) {
        pwipe->pgrfentry->grf |= 0x102;
    } else {
        pwipe->grfSw |= 0x102;
    }
}
}
