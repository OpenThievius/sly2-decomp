#include "sly2.h"
#include "lo.h"
#include "ropesim.h"
#include "xf.h"
#include "crv.h"
extern "C" XF D_002C44F0;
extern "C" float UMinCrv(CRV *);
extern "C" float UMaxCrv(CRV *);
extern "C" void EvaluateCrvFromU(CRV *, float, void *, void *);
extern "C" void SetRopeSimEnd(ROPESIM *prope, int iend, LO *plo)
{
    prope->aploEnd[iend] = plo;
    if (plo) {
        QW mat[4];
        prope->apxfEnd[iend] = (XF *)plo->Slot32(mat);
        *(prope->aposEnd + iend) = mat[3];
    } else {
        prope->apxfEnd[iend] = &D_002C44F0;
        float u;
        if (iend == 0)
            u = UMinCrv(prope->pcrv);
        else
            u = UMaxCrv(prope->pcrv);
        EvaluateCrvFromU(prope->pcrv, u, &prope->aposEnd[iend], 0);
    }
}
