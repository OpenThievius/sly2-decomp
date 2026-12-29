// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "so.h"
#include "xf.h"
#include "matrix3q.h"
#include "ps2inline.h"
#include "vu0inline.h"
extern "C" int g_actkCnstr[];
extern "C" QW g_aaxisCnstr[];
extern "C" QW g_2a2dd0;
/* the constraint a CNSTR value stands for: a direction and its kind */
struct Constraint {
    QW direction;
    int kind;
};
extern "C" void ConstrFromCnstr(SO *so, const XF *xf, int cnstr, Constraint *constraint)
{
    constraint->kind = g_actkCnstr[cnstr];
    QW axisLocal = g_aaxisCnstr[cnstr];
    QW zero = g_2a2dd0;
    const MATRIX3Q *rotation = (const MATRIX3Q *)&xf->mat;
    QW direction = TransformVector(axisLocal, rotation->row[0], rotation->row[1], rotation->row[2]);
    QW length = SqrtX(SquaredLength(direction));
    if (LaneXInGeneralRegister(length) < 0.0001f)
        length = zero;
    else
        length = ScaleByReciprocalX(direction, length);
    constraint->direction = length;
}
