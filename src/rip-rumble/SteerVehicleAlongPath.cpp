// SPDX-License-Identifier: GPL-3.0-or-later
#include "ps2inline.h"
#include "vu0inline.h"
#include "sly2.h"
#include "clq.h"
#include "vehicle.h"
#include "vectorquad.h"
#include "lm.h"
#include "vectorops.h"

struct CONSTR;

extern "C" {
extern CLQ g_2c20d0; /* how far ahead on the path to aim, by the distance from it */
extern LM g_2c20e0;        /* and its limits */
struct LO;
s128 PosLoWorld(LO *plo);
void FindCrvClosestPointFromS(CRV *pcrv, QW pos, float s, CONSTR *pconstr, QW *pposClosest, QW *pnormTangentClosest, float *pu, float *ps);
float atan2f(float y, float x);
}

/* steers the vehicle at a point of its path ahead of the closest one, at three quarters of its top speed */
extern "C" void SteerVehicleAlongPath(VEHICLE *pvehicle)
{
    VECTORQUAD posClosest;
    VECTORQUAD tangent;
    QW pos = PosLoWorld(pvehicle);
    FindCrvClosestPointFromS(pvehicle->pcrv, pos, pvehicle->sPath, 0, &posClosest.q, &tangent.q, 0, &pvehicle->sPath);
    float distance = LaneX(SqrtX(SquaredLengthXy(VectorSub(pos, posClosest.q))));
    float dsAhead = GLimitToLm(&g_2c20e0, GEvaluateClq(&g_2c20d0, distance));
    QW direction = UnitVectorOr(VectorSub(ScaleAddX(posClosest.q, tangent.q, VectorHolderFromFloat(dsAhead).m_q), pos), tangent.q);
    pvehicle->headingGoal = atan2f(LaneYInGeneralRegister(direction), LaneX(direction));
    pvehicle->speedGoal = pvehicle->speedMax * 0.75f;
}
