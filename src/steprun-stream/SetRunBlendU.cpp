// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "vu0inline.h"
struct SVT { u8 pad[0x40]; f32 word; };
struct RUNBL { char *palo; void *pasegbl; u8 pad[0x8]; f32 weight; u8 pad2[0x3C]; f32 u; s32 pblend1; };
extern "C" void ReblendAsegbl(void *);
extern "C" SVT *func_0020BB48(RUNBL *);
extern "C" QW CalculateBlrunV(RUNBL *);
void SetRunBlendU(RUNBL *prunbl, float u)
{
    if (prunbl->pblend1 == 0) {
        prunbl->u = 0.0f;
        prunbl->weight = 1.0f;
    } else {
        prunbl->u = u;
        prunbl->weight = 1.0f - u;
    }
    ReblendAsegbl(prunbl->pasegbl);
    char *palo = prunbl->palo;
    VectorHolder svt = VectorHolderFromMemory(func_0020BB48(prunbl)->word); // retail: lw rX,off(rY); qmtc2.ni rX
    QW v = CalculateBlrunV(prunbl);
    VectorHolder minus = VectorHolderFromFloat(-1.0f);
    *(QW *)(palo + 0x190) = VectorScaleX(VectorScaleX(v, minus.m_q), svt.m_q);
}
