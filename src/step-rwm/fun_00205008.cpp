// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "matrix3q.h"
#include "ps2inline.h"
#include "vu0inline.h"
#include "step.h"
#include "sw.h"
#include "so.h"
#include "geom.h"
#include "oxa.h"
#include "xp.h"

extern "C" {
SO *func_001A5BF0(SO *);
MATRIX3Q BuildOrthonormalMatrixY__FP6VECTORT0P7MATRIX3(QW, QW);
void PxpAdd(SW *, GEOM *, GEOM *, QW, QW, float, int, int, int, XP **);
extern SW B_003DD490;
extern QW g_2a2dc0;
}

static inline QW ProjectOnRows(const MATRIX3Q &rows, QW v)
{
    return RowDots(rows.row[0], rows.row[1], rows.row[2], v);
}

/* Adds up to three contacts between the step's hull and pso, one along each axis of the frame built on `normal`. Bits 1, 2 and 4 of
   grf force an axis (kind 0xB); bits 8, 0x10 and 0x20 ask for it only when the hull moved less than 0.0001 along it (0xA, 0xA, 0xE). */
extern "C" void func_00205008(STEP *pstep, int grf, SO *pso, QW posPrev, QW normal, QW pos)
{
    SO *psoRoot = func_001A5BF0(pso);
    XP **ppxp;
    XP **ppxpPair;
    GEOM *pgeom;
    while (psoRoot != 0 && psoRoot->poxa == 0)
        psoRoot = psoRoot->psoParent;
    if (psoRoot != 0) {
        SO *owner = psoRoot->poxa->owner;
        OX *pox = pstep->poxa->first;
        while (pox != 0 && pox->pso != owner)
            pox = pox->next;
        ppxp = &pox->pxp;
        ppxpPair = &pox->pair->pxp;
        pgeom = (GEOM *)owner->poxa->dlGeom.head;
    } else {
        pgeom = 0;
        ppxpPair = &pstep->poxa->own;
        ppxp = ppxpPair;
    }
    MATRIX3Q mat = BuildOrthonormalMatrixY__FP6VECTORT0P7MATRIX3(normal, g_2a2dc0);
    QW dots = ProjectOnRows(mat, VectorSubByReference(pos, posPrev));
    if ((grf & 1) || ((grf & 8) && LaneX(dots) < 0.0001f))
        PxpAdd(&B_003DD490, pstep->pgeomHull, pgeom, pos, mat.row[0], LaneX(dots), (grf & 1) ? 0xB : 0xA, 0, 0, ppxp);
    if ((grf & 2) || ((grf & 0x10) && LaneYInGeneralRegister(dots) < 0.0001f))
        PxpAdd(&B_003DD490, pstep->pgeomHull, pgeom, pos, mat.row[1], LaneYInGeneralRegister(dots), (grf & 2) ? 0xB : 0xA, 0, 0, ppxp);
    if ((grf & 4) || ((grf & 0x20) && LaneZInGeneralRegister(dots) < 0.0001f))
        PxpAdd(&B_003DD490, pstep->pgeomHull, pgeom, pos, mat.row[2], LaneZInGeneralRegister(dots), (grf & 4) ? 0xB : 0xE, 0, 0, ppxp);
    *ppxpPair = *ppxp;
}
