// SPDX-License-Identifier: GPL-3.0-or-later
#include "dl.h"
#include "sly2.h"
#include "pmfarg.h"
#include "so.h"
#include "pathzone.h"
#include "phys.h"
#include "sw.h"
struct UL { u64 v; } __attribute__((packed));
extern "C" {
void AddLoHierarchy(SO *);
void UpdateAloXfWorld(SO *);
void AddSoGeomsToOxa(SO *);
void QueueSwCallback(SW *, SO *, PMFARG, int);
QW PosLoWorld(void *);
void func_001F37C8(SO *, int);
int PpathzoneFindPos(QW, int);
extern SW B_003DD490;
extern const UL D_002A8270;
}

static inline int FIsInline(unsigned flags)
{
    return (flags & 1) == 0;
}

extern "C" void AddSoLoHierarchy(SO *pso)
{
    CListWalk walk(&pso->dlChild);
    AddLoHierarchy(pso);
    UpdateAloXfWorld(pso);
    AddSoGeomsToOxa(pso);
    u32 grf = pso->grfSw;
    if (FIsInline(grf)) {
        pso->pgrfentry->grf |= 0x14;
    } else {
        pso->grfSw = grf | 0x14;
    }
    PHYS *pphys = pso->pphys;
    LINK *hasXr = 0;
    if (pphys != 0) {
        hasXr = pphys->plink;
    }
    if (hasXr != 0) {
        PZGRAPH *pgraph = B_003DD490.ppzgraph;
        if (pgraph != 0 && pgraph->fHookedUp != 0) {
            func_001F37C8(pso, PpathzoneFindPos(PosLoWorld(pso), 1));
        } else {
            QueueSwCallback(&B_003DD490, pso, PMF_ARG(D_002A8270, D_002A8270.v), 0);
        }
    }
    for (LO *plo = (LO *)pso->dlChild.head; plo != pso->ploChildEnd; plo = plo->ploNext) {
        plo->AddHierarchy();
    }
}
