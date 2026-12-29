// SPDX-License-Identifier: GPL-3.0-or-later
#include "dl.h"
#include "sly2.h"
#include "pmfarg.h"
#include "so.h"
#include "pathzone.h"
#include "phys.h"
#include "sw.h"
extern "C" {
struct LO;
void AddLoHierarchy(LO *plo);
void UpdateAloXfWorld(SO *pso);
void AddSoGeomsToOxa(SO *);
void QueueSwCallback(SW *, SO *, PMFARG, int);
struct LO;
s128 PosLoWorld(LO *plo);
void SetSoPathzone(SO *so, PATHZONE *region);
PATHZONE *PpathzoneFindPos(QW pos, s32 fAllowDefault);
extern SW g_sw;
extern const PMFCONSTANT D_002A8270;
}

extern "C" void AddSoLoHierarchy(SO *pso)
{
    CListWalk walk(&pso->dlChild);
    AddLoHierarchy(pso);
    UpdateAloXfWorld(pso);
    AddSoGeomsToOxa(pso);
    if (!(pso->grfSw & 1)) {
        pso->pgrfentry->grf |= 0x14;
    } else {
        pso->grfSw |= 0x14;
    }
    PHYS *pphys = pso->pphys;
    LINK *plink = pphys != 0 ? pphys->plink : 0;
    if (plink != 0) {
        PZGRAPH *pgraph = g_sw.ppzgraph;
        if (pgraph != 0 && pgraph->fHookedUp != 0) {
            SetSoPathzone(pso, PpathzoneFindPos(PosLoWorld(pso), 1));
        } else {
            QueueSwCallback(&g_sw, pso, PMF_ARG(D_002A8270, D_002A8270.value), 0);
        }
    }
    for (LO *plo = (LO *)pso->dlChild.head; plo != pso->ploChildEnd; plo = plo->ploNext) {
        plo->AddHierarchy();
    }
}
