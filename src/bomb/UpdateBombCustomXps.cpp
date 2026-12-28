// SPDX-License-Identifier: GPL-3.0-or-later
#include "vu0inline.h"
#include "bomb.h"
#include "dl.h"
#include "sw.h"
#include "oxa.h"
#include "geom.h"
#include "lsg.h"
#include "targetlist.h"

extern "C" {
int ClsgClipEdgeToSphere__FP6VECTORfT0T0iP3LSG(QW, f32, QW, QW, int, LSG *);
struct LO;
s128 PosLoWorld(LO *plo);
void UpdateSwPox(SW *, OXA *, OXA *, int);
extern SW g_sw;
#ifdef __mips__
extern DL g_sw_dlTarget;
#else
#define g_sw_dlTarget (g_sw.dlTarget)
#endif
}

extern "C" void UpdateBombCustomXps(BOMB *bomb)
{
    CListWalk walk(&g_sw_dlTarget);
    LSG lsg;
    for (int ixp = 0; ixp < bomb->cXp; ixp++) {
        UpdateSwPox(&g_sw, bomb->poxa, bomb->axp[ixp].pso->poxa, 2);
    }
    bomb->cXp = 0;
    for (TGTXFM *ptgt = (TGTXFM *)g_sw_dlTarget.head; ptgt != 0; ptgt = (TGTXFM *)ptgt->dleList.next) {
        if (ptgt->fActive == 0) continue;
        if ((ptgt->grf & 0x100) == 0) continue;
        SO *pso = 0;
        for (SO *pany = ptgt->psoParent; pany != 0; pany = pany->psoParent) {
            if (pany->poxa != 0) {
                pso = pany->poxa->owner;
                break;
            }
        }
        if (pso == 0) continue;
        if (((pso->grfo >> 60) & 1) == 0) continue;
        if (ClsgClipEdgeToSphere__FP6VECTORfT0T0iP3LSG(PosLoWorld(ptgt), pso->poxa->sRadius, bomb->ageom->matWorld.row[3], PosLoWorld(bomb), 1, &lsg) != 0) {
            UpdateSwPox(&g_sw, bomb->poxa, pso->poxa, 1);
            BOMBXP *pxp = &bomb->axp[bomb->cXp++];
            pxp->pso = pso;
            pxp->pos = lsg.apos[0];
            pxp->normal = lsg.anormal[0];
            StoreLaneXWord(&pxp->dist, DotProduct(pxp->pos, pxp->normal));
            if (bomb->cXp >= 4) break;
        }
    }
}
