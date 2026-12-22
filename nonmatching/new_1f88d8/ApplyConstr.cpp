/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "sly2.h"
#include "ps2inline.h"
#include "vu0inline.h"

/* a constraint on a vector: ct 1 removes the part along `normal`, 2 keeps only that part, 3 removes all of it */
struct CONSTR {
    /* 0x00 */ QW normal;
    /* 0x10 */ int ct;
};

extern "C" QW ApplyConstr(CONSTR *pconstr, QW v)
{
    switch (pconstr->ct) {
    case 3:
        v = VectorZero();
        break;
    case 2:
        v = VectorScaleX(pconstr->normal, DotProduct(v, pconstr->normal));
        break;
    case 1:
        v = VectorSub(v, VectorScaleX(pconstr->normal, DotProduct(v, pconstr->normal)));
        break;
    }
    return v;
}
