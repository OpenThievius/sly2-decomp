// SPDX-License-Identifier: GPL-3.0-or-later
#include "cm.h"
#include "guardspawner.h"
#include "vectorquad.h"
#include "ps2inline.h"
#include "vu0inline.h"

extern CM B_002DDF40;
extern "C" const float RO_002BE5B8, RO_002BE5BC, RO_002BE5C0, RO_002BE5C4, RO_002BE5C8;
extern "C" int FInScreenBox(QW, float);
extern "C" int PsoHitTestLineObjects__FiP6VECTORT1iPP2SOP3LSG(int, QW, QW, int, int, int);

// steer-ok: the camera pointer is a parameter, so its row offset stays in the load (cse folds it into the address when written inline)
static inline VECTOR *PposCm(CM *pcm)
{
    return (VECTOR *)&pcm->mat.row[3];
}
extern "C" int func_00173768(GUARDSPAWNER *spawner, QW pos, int cpso, int apso, float radius)
{
    VECTORQUAD target;
    QW posCm;
    *(VECTOR *)&posCm = *PposCm(&B_002DDF40);
    QW offset = VectorSubByReference(pos, posCm);
    if (radius * RO_002BE5B8 < LaneX(SqrtX(DotProductByReference(offset, offset))))
        return 0;
    QW screen = ConvertCmWorldToScreen(&B_002DDF40, pos);
    float depth = LaneZInGeneralRegister(screen);
    if (depth < RO_002BE5BC)
        return 0;
    if (!FInScreenBox(screen, RO_002BE5C0))
        return 0;
    if (spawner->fCheckInner != 0 && FInScreenBox(screen, RO_002BE5C4) == 0)
        return 1;
    if (spawner->fCheckRadius != 0) {
        int fOutside = spawner->sRadiusXy < LaneX(SqrtX(SquaredLengthXy(offset)));
        if (fOutside)
            return 2;
    }
    if (spawner->fCheckLine != 0) {
        target.q = pos;
        target.v.z += RO_002BE5C8;
        if (PsoHitTestLineObjects__FiP6VECTORT1iPP2SOP3LSG(0, posCm, target.q, cpso, apso, 0))
            return 3;
    }
    return 0;
}
