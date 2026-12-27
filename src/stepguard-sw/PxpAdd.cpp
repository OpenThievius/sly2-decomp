// SPDX-License-Identifier: GPL-3.0-or-later
#include "vu0inline.h"
#include "ps2inline.h"
#include "types.h"
#include "sw.h"
#include "so.h"
#include "oxa.h"
#include "geom.h"
#include "xp.h"
union VU_SCALE { QW q; float g[4]; };
extern "C" {
char *PvAllocSlotheapImpl(SLOTHEAP *pslotheap);
struct XF;
QW ConvertXfPos(XF *pxfFrom, XF *pxfTo, QW pos);
extern float D_FLT_002BFD30;
extern float D_FLT_002BFD34;
void PxpAdd(SW *psw, GEOM *pgeomA, GEOM *pgeomB, QW pos, QW normal, float gScale, int kind, int nUser, int arg8, XP **ppxpHead)
{
    VU_SCALE scale;
    XPD *pxpd;
    XP *pxpNew = (XP *)PvAllocSlotheapImpl(&psw->slotheapMq);
    XP *pxp = pxpNew;
    pxpNew->axpd[0].pos = pos;
    scale.q = VectorFromFloat(-gScale);
    pxpNew->axpd[1].pos = ScaleAddX(pos, normal, scale.q);
    pxpNew->normal = normal;
    for (int ixpd = 0; ixpd < 2; ixpd++) {
        pxpd = &pxp->axpd[ixpd];
        if (ixpd == 0)
            pxpd->pgeom = pgeomA;
        else
            pxpd->pgeom = pgeomB;
        GEOM *pgeom = pxpd->pgeom;
        if (pgeom) {
            pxpd->pxf = pgeom->pxf;
            SO *pso = pgeom->pso;
            pxpd->pso = pso;
            pxpd->psoRoot = pso->poxa->owner;
        }
        pxpd->posConv = ConvertXfPos(0, pxpd->pxf, pxpd->pos);
    }
    pxp->gScale = gScale;
    pxp->kind = kind;
    pxp->friction = D_FLT_002BFD30;
    pxp->bounce = D_FLT_002BFD34;
    pxp->nUser = nUser;
    pxp->field_0xA4 = arg8;
    for (int ixpd = 0; ixpd < 2; ixpd++) {
        pxpd = &pxp->axpd[ixpd];
        SO *pso = pxpd->pso;
        if (pso)
            pso->Slot55(pxp, ixpd);
    }
    RecalcSwXpMovement(psw, 1, &pxp);
    XP *pxpLast = pxp;
    while (pxpLast->pxpNext)
        pxpLast = pxpLast->pxpNext;
    pxpLast->pxpNext = *ppxpHead;
    *ppxpHead = pxp;
}
}
