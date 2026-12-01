// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "expl.h"
#include "vu0inline.h"

struct M3 { QW row[3]; };
struct XFRFULL { QW pos; M3 mat; QW v40; QW v50; };
struct EXPLGITEM : EXPL {};
struct EXPLG : XFM {
    s32 count;
    EXPL **items;
};

extern "C" {
MATRIX4 InvertMatrix4Affine(MATRIX4 *);
MATRIX4 __ml__FRC7MATRIX4T0(const MATRIX4 &, const MATRIX4 &);
}

static inline M3 RotateM3(const M3 *prows, const M3 *pmat)
{
    M3 result;
    QW column0 = pmat->row[0];
    QW column1 = pmat->row[1];
    QW column2 = pmat->row[2];
    result.row[0] = TransformVector(prows->row[0], column0, column1, column2);
    result.row[1] = TransformVector(prows->row[1], column0, column1, column2);
    result.row[2] = TransformVector(prows->row[2], column0, column1, column2);
    return result;
}

extern "C" void ExplodeExplgExplso(EXPLG *pexplg, EXPLSO *pexplso)
{
    EXPLSO local = *pexplso;
    XFRFULL xfr;
    MATRIX4 rel;
    unsigned flags = local.grfexpl;
    local.grfexpl = flags | 0x40;
    local.pxfr = (XFR *)&xfr;
    if ((local.grfexpl & 1) == 0) {
        local.grfexpl = flags | 0x41;
        local.palo = (ALO *)pexplg;
    }
    for (int index = 0; index < pexplg->count; index++) {
        EXPL *pexpl = pexplg->items[index];
        rel = __ml__FRC7MATRIX4T0(InvertMatrix4Affine(&pexplg->matLocal), pexpl->matLocal);
        MATRIX4 *prel = &rel;
        QW row0 = prel->row[0];
        QW row3 = prel->row[3];
        if (pexplso->grfexpl & 0x40) {
            XFRFULL *pxfp = (XFRFULL *)pexplso->pxfr;
            M3 *pmat = &pxfp->mat;
            xfr.mat = RotateM3((M3 *)prel, pmat);
            xfr.pos = VectorAdd(TransformVector(row3, pmat->row[0], pmat->row[1], pmat->row[2]), pxfp->pos);
            xfr.v40 = pxfp->v40;
            xfr.v50 = pxfp->v50;
        } else {
            xfr.mat.row[0] = row0;
            xfr.mat.row[1] = prel->row[1];
            xfr.mat.row[2] = prel->row[2];
            xfr.pos = row3;
            ((int *)&xfr.v40)[2] = 0; ((int *)&xfr.v40)[1] = 0; ((int *)&xfr.v40)[0] = 0;
            ((int *)&xfr.v50)[2] = 0; ((int *)&xfr.v50)[1] = 0; ((int *)&xfr.v50)[0] = 0;
        }
        pexpl->ExplodeExplso(&local);
    }
}
