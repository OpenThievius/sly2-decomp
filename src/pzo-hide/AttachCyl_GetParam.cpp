// SPDX-License-Identifier: GPL-3.0-or-later
#include "types.h"
#include "sly2.h"
#include "ps2inline.h"
#include "vu0inline.h"
#include "pzo_hide.h"
#include "jt.h"

extern "C" {
struct LO;
s128 PosLoWorld(LO *plo);
float atan2f(float, float);
}

/* the arc length along the cylinder at the object's position, from its angle around the axis */
extern "C" void AttachCyl_GetParam(ATTACHCYL *attach, JT *pjt, float *param)
{
    QW pos = *pjt->ppos;
    QW dpos = VectorSub(pos, PosLoWorld((LO *)attach));
    *param = atan2f(LaneYInGeneralRegister(dpos), LaneX(dpos)) * attach->heightOffset;
}
