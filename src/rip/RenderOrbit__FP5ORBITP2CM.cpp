// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "vu0inline.h"
#include "rip.h"
#include "matrix3q.h"
#include "goals.h"
extern "C" QW g_2a2dc0;
extern "C" int FRenderRipPosMat__FP3RIPP2CMP6VECTORP7MATRIX3(RIP *, QW, MATRIX3Q *);

/* a spinning effect (SHRAPNEL) as it is drawn: raised by its radius, so that it rests on what it bounced off */
struct ORBIT : RIP {
    /* 0xF0 */ float radiusBounce; /* PostShrapnelEmit sets it, FBounceRip bounces it off at this distance */
};

void RenderOrbit__FP5ORBITP2CM(ORBIT *effect)
{
    VECTORQW posRender;
    VectorHolder scale = VectorHolderFromMemory(effect->radiusBounce); // retail: lw rX,off(rY); qmtc2.ni rX
    posRender.q = ScaleAddX(effect->pos, g_2a2dc0, scale.m_q);
    FRenderRipPosMat__FP3RIPP2CMP6VECTORP7MATRIX3(effect, posRender.q, (MATRIX3Q *)&effect->field_0x40);
}
