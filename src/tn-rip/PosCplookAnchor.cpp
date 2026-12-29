// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "cplcy.h"
#include "jt.h"
#include "vu0inline.h"
#include "ps2inline.h"
extern "C" {
struct LO;
s128 PosLoWorld(LO *plo);
int FIsBasicDerivedFrom(BASIC *pbasic, int cidBase);
extern QW g_2a2dc0;
QW PosCplookAnchor(CPLOOK *pcplook)
{
    QW pos = PosLoWorld((LO *)(void *)pcplook->active);
    if (FIsBasicDerivedFrom((BASIC *)pcplook->active, CID_JT))
        pos = ScaleAddX(pos, g_2a2dc0, VectorHolderFromFloat(150.0f).m_q);
    return pos;
}
}
