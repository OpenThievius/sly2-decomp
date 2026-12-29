// SPDX-License-Identifier: GPL-3.0-or-later
#include "sohit.h"
#include "sw.h"
extern "C" {
struct SO;
void InitSo(SO *so);
extern QW g_vecSoHitKnockDefault;
extern LM g_lmSoHitKnockDefault;

void SoHit_Init(SOHIT *pso) {
    InitSo(pso);
    pso->hpMax = 10;
    pso->vecKnock = g_vecSoHitKnockDefault;
    pso->lmKnock = g_lmSoHitKnockDefault;
    if (!(pso->grfSw & 1)) {
        pso->pgrfentry->grf |= 2;
    } else {
        pso->grfSw |= 2;
    }
}
}
