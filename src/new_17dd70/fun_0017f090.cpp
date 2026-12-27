// SPDX-License-Identifier: GPL-3.0-or-later
#include "sohit.h"
#include "sw.h"
extern "C" {
struct SO;
void InitSo(SO *so);
extern QW D_002BE7D0;
extern LM D_002BE7E0;

void func_0017F090(SOHIT *pso) {
    InitSo(pso);
    pso->hpMax = 10;
    pso->vecKnock = D_002BE7D0;
    pso->lmKnock = D_002BE7E0;
    if (!(pso->grfSw & 1)) {
        pso->pgrfentry->grf |= 2;
    } else {
        pso->grfSw |= 2;
    }
}
}
