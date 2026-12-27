// SPDX-License-Identifier: GPL-3.0-or-later
#include "dl.h"
#include "sly2.h"
#include "so.h"
extern "C" void RemoveAloFromRenderTree(SO *);
extern "C" void AddAloToRenderTree(SO *);
extern "C" void ReinsertSwRoot(void *, int);
extern char B_003DD490;
extern "C" void func_001F3118(SO *pso, float radius)
{
    CListWalk walk(&pso->dlChild);
    pso->radius = radius;
    if (pso->field_0x140 != -1) {
        RemoveAloFromRenderTree(pso);
        AddAloToRenderTree(pso);
    }
    if (pso->psoParent == 0 && ((unsigned)(pso->grfo >> 60) & 1)) {
        ReinsertSwRoot(&B_003DD490, pso->proot);
    }
    for (LO *plo = (LO *)pso->dlChild.head; plo; plo = plo->ploNext) {
        if (radius < plo->radius) {
            plo->Slot42(radius);
        }
    }
}
