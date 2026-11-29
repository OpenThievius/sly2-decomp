// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "vu0inline.h"
struct OWNER_153E60 { u8 unknown_0x0[0xE0]; void *owner; };
extern "C" {
QW PosLoWorld(void *);
int FIsBasicDerivedFrom(void *, int);
extern QW g_2a2dc0;
QW func_00153E60(OWNER_153E60 *self)
{
    if (self->owner == 0) {
        return PosLoWorld(self);
    }
    if (FIsBasicDerivedFrom(self->owner, 0x38)) {
        QW position = PosLoWorld(self->owner);
        VectorHolder scale = VectorHolderFromFloat(80.0f);
        return ScaleAddX(position, g_2a2dc0, scale.m_q);
    }
    return PosLoWorld(self->owner);
}
}
