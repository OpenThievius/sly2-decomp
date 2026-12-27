// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "pmfarg.h"
#include "so.h"
#include "phys.h"
#include "sw.h"
extern "C" {
struct LO;
void RemoveLoHierarchy(LO *plo);
void CancelSwCallbacks(SW *, unsigned, SO *, PMFARG, int);
struct PATHZONE;
void func_001F37C8(SO *so, PATHZONE *region);
extern SW B_003DD490;
extern const PMFCONSTANT D_002A8270;
}

extern "C" void RemoveSoLoHierarchy(SO *pso)
{
    RemoveLoHierarchy(pso);
    RemoveSoGeomsFromOxa(pso);
    pso->duFade = 0.0f;
    pso->uFade = 1.0f;
    PHYS *pphys = pso->pphys;
    LINK *plink = pphys != 0 ? pphys->plink : 0;
    if (plink != 0) {
        CancelSwCallbacks(&B_003DD490, 3, pso, PMF_ARG(D_002A8270, D_002A8270.value), 0);
        func_001F37C8(pso, 0);
    }
    DLI dli;
    PushDli(&dli, &pso->dlChild);
    LO *plo;
    for (plo = (LO *)PvStep(&dli); plo != 0 && (plo->grfo & (0x8000UL << 41)) == 0; plo = (LO *)PvStep(&dli))
        plo->RemoveHierarchy();
    PopDli(&dli);
}
