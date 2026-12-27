// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "xf.h"
#include "matrix3q.h"
#include "vu0inline.h"
extern "C" MATRIX4 InvertMatrix4Affine(MATRIX4 *);
extern "C" QW ConvertXfPos(XF *pxfFrom, XF *pxfTo, QW pos)
{
    if (pxfFrom) {
        const MATRIX4 *pmatWorld = &pxfFrom->matWorld;
        pos = TransformPoint(pos, pmatWorld->row[0], pmatWorld->row[1], pmatWorld->row[2], pmatWorld->row[3]);
    }

    if (pxfTo) {
        MATRIX4 matInverse = InvertMatrix4Affine(&pxfTo->matWorld);
        pos = TransformPoint(pos, matInverse.row[0], matInverse.row[1], matInverse.row[2], matInverse.row[3]);
    }
    return pos;
}
