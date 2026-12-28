// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "vu0inline.h"
#include "matrix3q.h"
#include "goals.h"
#include "ripkinds.h"
extern "C" QW g_2a2dc0;
int DrawEffectAt(RIP *effect, QW pos, MATRIX3Q *rotation);

/* Draws the spinning effect lifted by its bounce radius. */
extern "C" void DrawSpinningEffect(SHRAPNEL *effect)
{
    VECTORQW posRender;
    VectorHolder scale = VectorHolderFromMemory(effect->radiusBounce);
    posRender.q = ScaleAddX(effect->pos, g_2a2dc0, scale.m_q);
    DrawEffectAt(effect, posRender.q, &effect->rotation);
}
