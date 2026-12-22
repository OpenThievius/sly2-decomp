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

/* v rotated by the three rows of pmat */
static inline QW RotateVector(QW v, const M3 *pmat)
{
    QW column0 = pmat->row[0];
    QW column1 = pmat->row[1];
    QW column2 = pmat->row[2];
    return TransformVectorRowsFirst(v, column0, column1, column2);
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
        QW row0 = rel.row[0];
        QW row3 = rel.row[3];
        QW *prow = rel.row;
        if (pexplso->grfexpl & 0x40) {
            XFRFULL *pxfp = (XFRFULL *)pexplso->pxfr;
            M3 *pmat = &pxfp->mat;
            {
                M3 mat;
                M3 product;
                QW column0 = pmat->row[0];
                QW column1 = pmat->row[1];
                QW column2 = pmat->row[2];
                mat.row[0] = TransformVectorRowsFirst(row0, column0, column1, column2);
                product.row[0] = mat.row[0];
                mat.row[1] = TransformVectorRowsFirst(prow[1], column0, column1, column2);
                product.row[1] = mat.row[1];
                mat.row[2] = TransformVectorRowsFirst(prow[2], column0, column1, column2);
                product.row[2] = mat.row[2];
                xfr.mat = mat;
            }
            xfr.pos = VectorAdd(pxfp->pos, RotateVector(row3, pmat));
            xfr.v40 = pxfp->v40;
            xfr.v50 = pxfp->v50;
        } else {
            xfr.mat.row[0] = row0;
            xfr.mat.row[1] = prow[1];
            xfr.mat.row[2] = prow[2];
            xfr.pos = row3;
            ((int *)&xfr.v40)[2] = 0; ((int *)&xfr.v40)[1] = 0; ((int *)&xfr.v40)[0] = 0;
            ((int *)&xfr.v50)[2] = 0; ((int *)&xfr.v50)[1] = 0; ((int *)&xfr.v50)[0] = 0;
        }
        pexpl->ExplodeExplso(&local);
    }
}
