// SPDX-License-Identifier: GPL-3.0-or-later
#include "dl.h"
#include "sly2.h"
#include "so.h"
#include "sw.h"
extern "C" void ReinsertSwRoot(SW *psw, DLE *proot);
extern char g_sw;
extern "C" void SetSoRadius(SO *pso, float radius)
{
    CListWalk walk(&pso->dlChild);
    pso->radius = radius;
    if (pso->field_0x140 != -1) {
        RemoveAloFromRenderTree(pso);
        AddAloToRenderTree(pso);
    }
    if (pso->psoParent == 0 && ((unsigned)(pso->grfo >> 60) & 1)) {
        ReinsertSwRoot((SW *)&g_sw, (DLE *)pso->proot);
    }
    for (LO *plo = (LO *)pso->dlChild.head; plo; plo = plo->ploNext) {
        if (radius < plo->radius) {
            plo->Slot42(radius);
        }
    }
}
