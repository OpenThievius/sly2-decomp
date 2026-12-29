#include "sly2.h"
#include "lo.h"
#include "ropesim.h"
#include "xf.h"
#include "crv.h"
extern "C" XF g_xfIdentity;
extern "C" f32 UMinCrv(struct CRV *crv);
extern "C" f32 UMaxCrv(struct CRV *crv);
extern "C" void EvaluateCrvFromU(CRV *pcrv, float u, QW *ppos, QW *pnormTangent);
extern "C" void SetRopeSimEnd(ROPESIM *prope, int iend, LO *plo)
{
    prope->aploEnd[iend] = plo;
    if (plo) {
        QW mat[4];
        prope->apxfEnd[iend] = (XF *)plo->Slot32(mat);
        *(prope->aposEnd + iend) = mat[3];
    } else {
        prope->apxfEnd[iend] = &g_xfIdentity;
        float u;
        if (iend == 0)
            u = UMinCrv(prope->pcrv);
        else
            u = UMaxCrv(prope->pcrv);
        EvaluateCrvFromU(prope->pcrv, u, &prope->aposEnd[iend], 0);
    }
}
