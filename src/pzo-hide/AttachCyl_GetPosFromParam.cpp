// SPDX-License-Identifier: GPL-3.0-or-later
#include "types.h"
#include "sly2.h"
#include "vu0inline.h"
#include "pzo_hide.h"
#include "jt.h"

extern "C" {
QW PosLoWorld(void *);
QW SetVectorCylind__FP6VECTORfff(float, float, float);
}

extern "C" void AttachCyl_GetPosFromParam(ATTACHCYL *attach, JT *pjt, QW *outPos, float *outAngle, float param)
{
    float angle = param / attach->heightOffset;
    float height = attach->heightOffset + pjt->field_0x103C;
    if (outPos != 0) {
        QW base = PosLoWorld(attach);
        QW cylinder = SetVectorCylind__FP6VECTORfff(angle, height, 0.0f);
        *outPos = VectorSub(VectorAdd(base, cylinder), pjt->posLocal);
    }
    if (outAngle != 0) {
        if (pjt->field_0x1040 == 1)
            angle += 3.1415927f;
        *outAngle = angle;
    }
}
