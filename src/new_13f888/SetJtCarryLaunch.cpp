// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "bytes8.h"
#include "jt.h"
extern "C" void SetJtCarryLaunch(JT *self, BYTES8 *ppair11CC, QW vecLaunch, QW omega, float g11C4, float g11C8, float g11D4, float g11D8)
{
    self->field_0x11C4 = g11C4;
    self->field_0x11C8 = g11C8;
    *(BYTES8 *)&self->field_0x11CC = *ppair11CC;
    self->field_0x11D4 = g11D4;
    self->field_0x11D8 = g11D8;
    self->vecCarryLaunch = vecLaunch;
    self->omegaCarry = omega;
}
