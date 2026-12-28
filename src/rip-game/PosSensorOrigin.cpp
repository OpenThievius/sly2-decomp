// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "vu0inline.h"
#include "guard.h"
#define CLASS_ID_STEPGUARD 0x38
#define GUARD_EYE_HEIGHT 80.0f

extern "C" {
struct LO;
s128 PosLoWorld(LO *plo);
int FIsBasicDerivedFrom(BASIC *pbasic, int cidBase);
extern QW g_2a2dc0;

/* Where the sensor watches from: its owner's place, raised to the eyes for a guard; its own when nothing owns it. */
QW PosSensorOrigin(SENSOR *sensor)
{
    if (sensor->powner == 0) {
        return PosLoWorld(sensor);
    }
    if (FIsBasicDerivedFrom((BASIC *)sensor->powner, CLASS_ID_STEPGUARD)) {
        QW position = PosLoWorld((LO *)sensor->powner);
        VectorHolder scale = VectorHolderFromFloat(GUARD_EYE_HEIGHT);
        return ScaleAddX(position, g_2a2dc0, scale.m_q);
    }
    return PosLoWorld((LO *)sensor->powner);
}
}
