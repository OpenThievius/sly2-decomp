// SPDX-License-Identifier: GPL-3.0-or-later
#include "ps2inline.h"
#include "vu0inline.h"
#include "sly2.h"
#include "clq.h"
#include "vehicle.h"
#include "vectorquad.h"

struct CONSTR;

extern "C" {
extern CLQ g_2c20d0; /* how far ahead on the path to aim, by the distance from it */
extern LM g_2c20e0;        /* and its limits */
struct LO;
s128 PosLoWorld(LO *plo);
void FindCrvClosestPointFromS(CRV *pcrv, QW pos, float s, CONSTR *pconstr, QW *pposClosest, QW *pnormTangentClosest, float *pu, float *ps);
float atan2f(float y, float x);
}

/* the quadratic g0 + g1 * g + g2 * g * g */
static inline float GEvaluateClq(CLQ *pclq, float g)
{
    return pclq->g0 + g * (pclq->g1 + g * pclq->g2);
}

static inline float GLimitLm(LM *plm, float g)
{
    float lo = plm->gMin;
    float hi = plm->gMax;
    if (g < lo)
        return lo;
    if (hi < g)
        return hi;
    return g;
}

/* the unit vector of `vector`, or the fallback when it is shorter than 0.0001 */
static inline QW NormalizeOrFallback(QW vector, QW fallback)
{
    QW length = SqrtX(SquaredLength(vector));
    if (LaneX(length) < 0.0001f)
        return fallback;
    return ScaleByReciprocalX(vector, length);
}

/* steers the vehicle at a point of its path ahead of the closest one, at three quarters of its top speed */
extern "C" void SteerVehicleAlongPath(VEHICLE *pvehicle)
{
    VECTORQUAD posClosest;
    VECTORQUAD tangent;
    QW pos = PosLoWorld(pvehicle);
    FindCrvClosestPointFromS(pvehicle->pcrv, pos, pvehicle->sPath, 0, &posClosest.q, &tangent.q, 0, &pvehicle->sPath);
    float distance = LaneX(SqrtX(SquaredLengthXy(VectorSub(pos, posClosest.q))));
    float dsAhead = GLimitLm(&g_2c20e0, GEvaluateClq(&g_2c20d0, distance));
    QW direction = NormalizeOrFallback(VectorSub(ScaleAddX(posClosest.q, tangent.q, VectorHolderFromFloat(dsAhead).m_q), pos), tangent.q);
    pvehicle->headingGoal = atan2f(LaneYInGeneralRegister(direction), LaneX(direction));
    pvehicle->speedGoal = pvehicle->speedMax * 0.75f;
}
