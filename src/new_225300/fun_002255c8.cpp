// SPDX-License-Identifier: GPL-3.0-or-later
#include "clq.h"
#include "sly2.h"
#include "vu0inline.h"
#include "so.h"
#include "phys.h"
struct PROP2255C8 { u8 unknown_0x0[4]; SO *pso; };
struct LO2255C8 { u8 unknown_0x0[0x1B0]; void *ploPos; };
extern "C" {
void AddSoAcceleration(SO *, QW);
struct LO;
s128 PosLoWorld(LO *plo);
void AccelSoTowardPosSpring(SO *pso, QW posTarget, CLQ *pclqPos, QW vTarget, CLQ *pclqV);
extern QW g_2a2dd0;
extern CLQ D_002C43D0;
extern CLQ D_002C43E0;
}
/* cancels the gravity on an object and pulls it toward a position with a spring */
extern "C" void func_002255C8(LO2255C8 *self, PROP2255C8 *prop)
{
    SO *pso = prop->pso;
    QW dvGravity = pso->pphys->dvGravity;
    VectorHolder scale = VectorHolderFromFloat(-1.0f);
    AddSoAcceleration(pso, VectorScaleX(dvGravity, scale.m_q));
    QW pos;
    if (self->ploPos != 0) pos = PosLoWorld((LO *)self->ploPos);
    else pos = PosLoWorld((LO *)self);
    AccelSoTowardPosSpring(pso, pos, &D_002C43D0, g_2a2dd0, &D_002C43E0);
}
