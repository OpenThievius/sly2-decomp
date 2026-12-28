#include "sly2.h"
#include "crv.h"
struct LO;
extern "C" s128 PosLoWorld(LO *plo);
struct CONSTR;
extern "C" void FindCrvClosestPointAll(CRV *pcrv, QW pos, CONSTR *pconstr, QW *pposClosest, QW *pnormTangentClosest, float *pu, float *ps);
extern "C" f32 SMaxCrv(struct CRV *crv);

/* The distance along the curve closest to the object; on an open curve kept at least 100 from the start and 35 from the end. */
extern "C" void FindPipeClosestS(CRV *crv, void *lo, float *pS)
{
    FindCrvClosestPointAll(crv, PosLoWorld((LO *)lo), 0, 0, 0, 0, pS);
    if (crv->closed == 0) {
        float sMax = SMaxCrv(crv) - 35.0f;
        float s = *pS;
        float sClamped;
        if (s < 100.0f)
            sClamped = 100.0f;
        else if (sMax < s)
            sClamped = sMax;
        else
            sClamped = s;
        *pS = sClamped;
    }
}
