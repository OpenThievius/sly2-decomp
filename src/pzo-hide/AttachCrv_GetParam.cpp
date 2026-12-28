#include "sly2.h"
#include "crv.h"
#include "jt.h"
struct CONSTR;
extern "C" void FindCrvClosestPointAll(CRV *pcrv, QW pos, CONSTR *pconstr, QW *pposClosest, QW *pnormTangentClosest, float *pu, float *ps);
extern "C" f32 SMaxCrv(struct CRV *crv);

extern "C" void AttachCrv_GetParam(CRV *crv, JT *jt, float *arc)
{
    QW closest;
    FindCrvClosestPointAll(crv, *jt->ppos, 0, &closest, 0, 0, arc);
    if (crv->closed == 0) {
        float maxArc = SMaxCrv(crv);
        float lo = 30.0f;
        float value = *arc;
        float hi = maxArc - lo;
        if (value < lo)
            value = lo;
        else if (hi < value)
            value = hi;
        *arc = value;
    }
}
