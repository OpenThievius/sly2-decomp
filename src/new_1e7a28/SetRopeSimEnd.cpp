#include "sly2.h"
#include "lo.h"
#include "ropesim.h"
extern "C" char D_002C44F0;
extern "C" float UMinCrv(void *);
extern "C" float UMaxCrv(void *);
extern "C" void EvaluateCrvFromU(void *, float, void *, void *);
extern "C" void SetRopeSimEnd(ROPESIM *rope, int end, LO *plo)
{
    rope->aploEnd[end] = plo;
    if (plo) {
        QW mat[4];
        rope->apxfEnd[end] = (XF *)plo->Slot32(mat);
        *(rope->aposEnd + end) = mat[3];
    } else {
        rope->apxfEnd[end] = (XF *)&D_002C44F0;
        float u;
        if (end == 0) u = UMinCrv(rope->pcrv);
        else u = UMaxCrv(rope->pcrv);
        EvaluateCrvFromU(rope->pcrv, u, &rope->aposEnd[end], 0);
    }
}
