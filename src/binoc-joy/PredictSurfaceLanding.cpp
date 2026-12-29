// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "goals.h"
#include "spire.h"
#include "vu0inline.h"

extern "C" {
void Spire_FindClosestPoint(SPIRE *pspire, QW pos, int itriStart, SPIREPOINT *ppoint, QW *pposClosest, QW *pnormal);
extern float g_svLandingNormal;
}

/* where a jump from pos with the velocity vel comes down on the spire after dt: the closest point of its surface to the end of the ballistic arc,
   gStandoff out along the normal, and the velocity there, with g_svLandingNormal added along the normal */
extern "C" int PredictSurfaceLanding(SPIRE *pspire, float gStandoff, QW pos, QW vel, QW gravity, float dt, SPIREPOINT *ppoint, VECTORQW *pposLanding, VECTORQW *pvelLanding)
{
    SPIREPOINT point;
    VECTOR posClosest;
    VECTOR normal;
    float dtHalf = dt * 0.5f;
    QW posEnd = ScaleAddTwoX(pos, vel, VectorHolderFromFloat(dt).m_q, gravity, VectorHolderFromFloat(dt * dtHalf).m_q);
    Spire_FindClosestPoint(pspire, posEnd, 0, &point, (QW *)&posClosest, (QW *)&normal);
    *ppoint = point;
    pposLanding->q = ScaleAddX(*(QW *)&posClosest, *(QW *)&normal, VectorHolderFromFloat(gStandoff).m_q);
    pvelLanding->q = ScaleAddTwoX(vel, gravity, VectorHolderFromFloat(dt).m_q, *(QW *)&normal, VectorHolderFromValue(g_svLandingNormal).m_q);
    return 1;
}
