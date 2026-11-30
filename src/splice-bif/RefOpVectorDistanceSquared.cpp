// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "cref.h"
#include "ps2inline.h"
#include "vu0inline.h"
struct CFrame;
/* the object behind an argument's tag: its word 0xC points at the position vector */
struct POSHOLDER { int unknown_0x0[3]; VECTOR *ppos; };
extern "C" QW g_2a2dd0;

extern "C" CRef RefOpVectorDistanceSquared(int carg, CRef *aref, CFrame *pframe)
{
    CRef refResult;
    refResult.m_tagk = TAGK_Nil;
    if (aref[1].m_tagk == 0) {
        QW first = *(QW *)aref[0].m_tag.m_pvector;
        refResult.SetF32(FloatFromWord(VectorWordX(SquaredLength(VectorSub(first, g_2a2dd0)))));
    } else {
        POSHOLDER *pholder = (POSHOLDER *)aref[1].m_tag.m_ppair;
        QW first = *(QW *)aref[0].m_tag.m_pvector;
        refResult.SetF32(FloatFromWord(VectorWordX(SquaredLength(VectorSub(first, *(QW *)pholder->ppos)))));
    }
    return refResult;
}
