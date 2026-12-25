// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "vu0inline.h"
#define CLASS_ID_STEPGUARD 0x38
#define GUARD_EYE_HEIGHT 80.0f

/* a sensor (guard.h's SENSOR): the object that watches with it */
struct SENSORVIEW { u8 unknown_0x0[0xE0]; void *owner; };
extern "C" {
QW PosLoWorld(void *);
int FIsBasicDerivedFrom(void *, int);
extern QW g_2a2dc0;

/* Where the sensor watches from: its owner's place, raised to the eyes for a guard; its own when nothing owns it. */
QW func_00153E60(SENSORVIEW *sensor)
{
    if (sensor->owner == 0) {
        return PosLoWorld(sensor);
    }
    if (FIsBasicDerivedFrom(sensor->owner, CLASS_ID_STEPGUARD)) {
        QW position = PosLoWorld(sensor->owner);
        VectorHolder scale = VectorHolderFromFloat(GUARD_EYE_HEIGHT);
        return ScaleAddX(position, g_2a2dc0, scale.m_q);
    }
    return PosLoWorld(sensor->owner);
}
}
