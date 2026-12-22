// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "vu0inline.h"
#include "rip.h"
#include "matrix3q.h"
#include "goals.h"
extern "C" QW g_2a2dc0;
extern "C" int FRenderRipPosMat__FP3RIPP2CMP6VECTORP7MATRIX3(RIP *, QW, MATRIX3Q *);

/* a rip drawn above its position */
struct ORBIT : RIP {
    /* 0xF0 */ float dzRender; /* RenderOrbit: how far along g_2a2dc0 (up) from pos it is drawn */
};

void RenderOrbit__FP5ORBITP2CM(ORBIT *orbit)
{
    VECTORQW posRender;
    VectorHolder scale = VectorHolderFromMemory(orbit->dzRender); // retail: lw rX,off(rY); qmtc2.ni rX
    posRender.q = ScaleAddX(orbit->pos, g_2a2dc0, scale.m_q);
    FRenderRipPosMat__FP3RIPP2CMP6VECTORP7MATRIX3(orbit, posRender.q, (MATRIX3Q *)&orbit->field_0x40);
}
