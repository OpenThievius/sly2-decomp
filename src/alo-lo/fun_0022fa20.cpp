// SPDX-License-Identifier: GPL-3.0-or-later
#include "alo.h"
#include "sw.h"
#include "xf.h"

extern "C" {
struct SO;
void AddAloToRenderTree(SO *pso);
void ReinsertSwRoot(SW *, sptr);
struct SO;
void RemoveAloFromRenderTree(SO *pso);
extern SW B_003DD490;

void func_0022FA20(SO *pso)
{
    if ((int)(pso->grfo >> 0x3C) & 1) {
        s32 generation = pso->field_0x140;
        if ((generation != -1) && (pso->pxfRoot->generation != generation)) {
            RemoveAloFromRenderTree(pso);
            AddAloToRenderTree(pso);
        }
        if (pso->psoParent == 0) {
            ReinsertSwRoot(&B_003DD490, pso->proot);
        }
    }
}
}
