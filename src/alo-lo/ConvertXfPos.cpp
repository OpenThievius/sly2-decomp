// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "xf.h"
#include "matrix3q.h"
#include "vu0inline.h"
extern "C" void InvertMatrix4Affine(MATRIX4 *, MATRIX4 *);
extern "C" QW ConvertXfPos(XF *from, XF *to, QW position)
{
    if (from) {
        const MATRIX4 *world = &from->matWorld;
        position = TransformPoint(position, world->row[0], world->row[1], world->row[2], world->row[3]);
    }

    if (to) {
        MATRIX4 inverse;
        InvertMatrix4Affine(&inverse, &to->matWorld);
        position = TransformPoint(position, inverse.row[0], inverse.row[1], inverse.row[2], inverse.row[3]);
    }
    return position;
}
