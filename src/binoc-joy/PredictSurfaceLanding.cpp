// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "goals.h"
#include "spire.h"
#include "vu0inline.h"

/* a place on a spire: the triangle and the weights of the point in it */
struct SPIREPOINT { f32 u, v; s32 itri; };

extern "C" {
void Spire_FindClosestPoint(SPIRE *pspire, QW pos, int itriStart, SPIREPOINT *ppoint, QW *pposClosest, QW *pnormal);
extern float D_002BE918;
}

/* where a jump from pos with the velocity vel comes down on the spire after dt: the closest point of its surface to the end of the ballistic arc,
   gStandoff out along the normal, and the velocity there, with D_002BE918 added along the normal */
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
    pvelLanding->q = ScaleAddTwoX(vel, gravity, VectorHolderFromFloat(dt).m_q, *(QW *)&normal, VectorHolderFromValue(D_002BE918).m_q);
    return 1;
}
