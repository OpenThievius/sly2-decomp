// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "vu0inline.h"
#include "runblend.h"
struct SVT { u8 pad[0x40]; f32 word; };
/* RUNBLEND under its own name, so SetRunBlendU keeps its symbol */
struct RUNBL : RUNBLEND {};

extern "C" void ReblendAsegbl(void *);
extern "C" SVT *func_0020BB48(RUNBL *);
extern "C" QW CalculateBlrunV(RUNBL *);
void SetRunBlendU(RUNBL *prunbl, float u)
{
    if (prunbl->abl[1].paseg == 0) {
        prunbl->abl[1].w = 0.0f;
        prunbl->abl[0].w = 1.0f;
    } else {
        prunbl->abl[1].w = u;
        prunbl->abl[0].w = 1.0f - u;
    }
    ReblendAsegbl(prunbl->pasegbl);
    char *palo = (char *)prunbl->palo;
    VectorHolder svt = VectorHolderFromMemory(func_0020BB48(prunbl)->word); // retail: lw rX,off(rY); qmtc2.ni rX
    QW v = CalculateBlrunV(prunbl);
    VectorHolder minus = VectorHolderFromFloat(-1.0f);
    *(QW *)(palo + 0x190) = VectorScaleX(VectorScaleX(v, minus.m_q), svt.m_q);
}
