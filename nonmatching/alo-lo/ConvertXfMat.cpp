// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "xf.h"
#include "matrix3q.h"
#include "rows3.h"
#include "vu0inline.h"

extern "C" ROWS3 ConvertXfMat(XF *from, XF *to, const ROWS3 *basis)
{
    ROWS3 result;
    const ROWS3 *out = &result;
    if (from) {
        const MATRIX3Q *world = (const MATRIX3Q *)&from->matWorld;
        if (to) {
            MATRIX3Q inverse;
            InvertMatrix3(&inverse, (const MATRIX3Q *)&to->matWorld);
            MATRIX3Q rotated;
            rotated.row[0] = TransformVector(world->row[0], inverse.row[0], inverse.row[1], inverse.row[2]);
            rotated.row[1] = TransformVector(world->row[1], inverse.row[0], inverse.row[1], inverse.row[2]);
            rotated.row[2] = TransformVector(world->row[2], inverse.row[0], inverse.row[1], inverse.row[2]);
            *(QW *)&result.row[2] = TransformVector(*(const QW *)&basis->row[2], rotated.row[0], rotated.row[1], rotated.row[2]);
            *(QW *)&result.row[0] = TransformVector(*(const QW *)&basis->row[0], rotated.row[0], rotated.row[1], rotated.row[2]);
            *(QW *)&result.row[1] = TransformVector(*(const QW *)&basis->row[1], rotated.row[0], rotated.row[1], rotated.row[2]);
        } else {
            *(QW *)&result.row[2] = TransformVector(*(const QW *)&basis->row[2], world->row[0], world->row[1], world->row[2]);
            *(QW *)&result.row[0] = TransformVector(*(const QW *)&basis->row[0], world->row[0], world->row[1], world->row[2]);
            *(QW *)&result.row[1] = TransformVector(*(const QW *)&basis->row[1], world->row[0], world->row[1], world->row[2]);
        }
    } else if (to) {
        MATRIX3Q inverse;
        InvertMatrix3(&inverse, (const MATRIX3Q *)&to->matWorld);
        *(QW *)&result.row[2] = TransformVector(*(const QW *)&basis->row[2], inverse.row[0], inverse.row[1], inverse.row[2]);
        *(QW *)&result.row[0] = TransformVector(*(const QW *)&basis->row[0], inverse.row[0], inverse.row[1], inverse.row[2]);
        *(QW *)&result.row[1] = TransformVector(*(const QW *)&basis->row[1], inverse.row[0], inverse.row[1], inverse.row[2]);
    } else {
        out = basis;
    }
    return *out;
}
