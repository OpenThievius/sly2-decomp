// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "ps2inline.h"
#include "vu0inline.h"
struct CONSTR;
struct CRV;
struct CRVMC { CRV *pcrv; CONSTR *pconstr; QW pos; };
extern "C" void EvaluateCrvFromU(CRV *, float, QW *, QW *);
extern "C" QW ApplyConstr(CONSTR *, QW);

/* MinimizeRange's measure for FindCrvcClosestPointFromU: the squared distance from the curve at u to the point, along the constraint if any */
extern "C" float GMeasureCrvU(CRVMC *pcrvmc, float u)
{
    QW posCurve;
    EvaluateCrvFromU(pcrvmc->pcrv, u, &posCurve, 0);
    CONSTR *pconstr = pcrvmc->pconstr;
    if (pconstr != 0) {
        QW delta = ApplyConstr(pconstr, VectorSub(posCurve, pcrvmc->pos));
        return LaneXMoved(DotProduct(delta, delta));
    }
    return LaneXMoved(SquaredLength(VectorSub(pcrvmc->pos, posCurve)));
}
