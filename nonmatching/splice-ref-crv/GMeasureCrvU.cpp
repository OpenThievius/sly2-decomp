#include "vu0inline.h"
#include "sly2.h"
#include "ps2inline.h"
struct CRV; struct CONSTR;
struct CRVMC { CRV *pcrv; CONSTR *pconstr; int pad[2]; QW pos; };
extern "C" void EvaluateCrvFromU(CRV *, float, QW *, QW *);
extern "C" QW ApplyConstr(CONSTR *, QW);
extern "C" float GMeasureCrvU(CRVMC *pcrvmc, float u)
{
    QW posCurve;
    EvaluateCrvFromU(pcrvmc->pcrv, u, &posCurve, 0);
    CONSTR *pconstr = pcrvmc->pconstr;
    if (pconstr != 0) {
        QW delta = ApplyConstr(pconstr, GeneralFromVector(VectorSub(posCurve, pcrvmc->pos)));
        return LaneX(SquaredLength(VectorFromQuad(delta)));
    }
    return LaneX(SquaredLength(VectorSub(pcrvmc->pos, posCurve)));
}
