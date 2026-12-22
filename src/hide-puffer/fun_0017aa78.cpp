// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "stepguard.h"
#include "goals.h"
#include "vu0inline.h"
#include "ps2inline.h"
/* the 0x30-byte lead the player's goals pass (JT::PredictLead); PredictLoLead fills it */
struct LEAD {
    s32 kind;
    f32 radiusA;
    f32 radiusB;
    u8 unknown_0xC[0x4];
    QW posPredicted;
    QW velocityHorizontal;
};
extern "C" QW PosLoWorld(LO *);
extern "C" QW g_2a2dc0;
extern "C" QW g_2a2da0;
extern "C" float g_2be6c4;
/* v without its part along the up axis */
static inline QW Flatten(QW v)
{
    return VectorSub(v, VectorScaleX(g_2a2dc0, DotProduct(v, g_2a2dc0)));
}

/* v over its length, or `fallback` when it is shorter than 0.0001 */
static inline QW NormalizeOr(QW v, QW fallback)
{
    QW length = SqrtX(SquaredLength(v));
    if (LaneX(length) < 0.0001f)
        return fallback;
    return ScaleByReciprocalX(v, length);
}

/* where a held object is aimed and the direction of the aim: the lead's position, radiusA back towards the guard in the horizontal plane and radiusB
   up, and the lead's velocity with g_2be6c4 added along the up axis */
extern "C" void func_0017AA78(GOALGRAB *pgoal, LEAD *plead, QW *pposAim, QW *pvecAim)
{
    QW posGuard = PosLoWorld(pgoal->pstep);
    QW direction = NormalizeOr(Flatten(VectorSub(posGuard, PosLoWorld(pgoal->psoHeld))), g_2a2da0);
    QW posAim = ScaleAddTwoX(plead->posPredicted, direction, VectorHolderFromMemory(plead->radiusA).m_q, // retail: lw rX,off(rY); qmtc2.ni rX
                             g_2a2dc0, VectorHolderFromMemory(plead->radiusB).m_q); // retail: lw rX,off(rY); qmtc2.ni rX
    QW vecAim = ScaleAddX(plead->velocityHorizontal, g_2a2dc0, VectorHolderFromMemory(g_2be6c4).m_q); // retail: lw rX,off(rY); qmtc2.ni rX
    *pposAim = posAim;
    *pvecAim = vecAim;
}
