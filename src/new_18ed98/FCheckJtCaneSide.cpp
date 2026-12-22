// SPDX-License-Identifier: GPL-3.0-or-later
#include "types.h"
#include "ps2inline.h"
#include "vu0inline.h"
#include "sly.h"
#include "xf.h"
extern "C" {
QW PosLoWorld(void *);
QW ConvertAloPos(LO *from, LO *to, QW position);
int FCheckJtCaneSide(SLY *psly);
}
/* 1 when the point midway between the second hide part and the cane, in the player's own frame, has a positive y */
extern "C" int FCheckJtCaneSide(SLY *psly)
{
    QW posPart = ConvertAloPos(0, psly, PosLoWorld(psly->apartHide[1]));
    QW posCane = ConvertAloPos(0, psly, psly->pxfCane->matWorld.row[3]);
    VectorHolder half = VectorHolderFromFloat(0.5f);
    return LaneYInGeneralRegister(BlendX(half.m_q, posPart, half.m_q, posCane)) > 0.0f;
}
