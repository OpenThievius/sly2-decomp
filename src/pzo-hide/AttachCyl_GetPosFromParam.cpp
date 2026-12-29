// SPDX-License-Identifier: GPL-3.0-or-later
#include "types.h"
#include "sly2.h"
#include "vu0inline.h"
#include "pzo_hide.h"
#include "jt.h"

extern "C" {
struct LO;
s128 PosLoWorld(LO *plo);
QW ComputePolarOffset(float angle, float sRadius, float z);
}

extern "C" void AttachCyl_GetPosFromParam(ATTACHCYL *attach, JT *pjt, QW *outPos, float *outAngle, float param)
{
    float angle = param / attach->heightOffset;
    float sRadius = attach->heightOffset + pjt->field_0x103C;
    if (outPos != 0) {
        QW base = PosLoWorld((LO *)attach);
        QW cylinder = ComputePolarOffset(angle, sRadius, 0.0f);
        *outPos = VectorSub(VectorAdd(base, cylinder), pjt->posLocal);
    }
    if (outAngle != 0) {
        if (pjt->field_0x1040 == 1)
            angle += 3.1415927f;
        *outAngle = angle;
    }
}
