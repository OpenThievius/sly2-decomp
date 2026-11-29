// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "vu0inline.h"
#include "so.h"
#include "phys.h"
struct PROP2255C8 { u8 unknown_0x0[4]; SO *pso; };
struct LO2255C8 { u8 unknown_0x0[0x1B0]; void *ploPos; };
extern "C" {
void AddSoAcceleration(SO *, QW);
QW PosLoWorld(void *);
void AccelSoTowardPosSpring(SO *, QW, void *, QW, void *);
extern QW g_2a2dd0;
extern char D_002C43D0[];
extern char D_002C43E0[];
}
void func_002255C8(LO2255C8 *self, PROP2255C8 *prop)
{
    SO *pso = prop->pso;
    float minusOne = -1.0f;
    QW gravity = pso->pphys->dvGravity;
    VectorHolder scale = VectorHolderFromFloat(minusOne);
    AddSoAcceleration(pso, VectorScaleX(gravity, scale.m_q));
    QW pos;
    if (self->ploPos != 0) pos = PosLoWorld(self->ploPos);
    else pos = PosLoWorld(self);
    AccelSoTowardPosSpring(pso, pos, D_002C43D0, g_2a2dd0, D_002C43E0);
}
