/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "crv.h"

struct CONSTR;

void FindCrvcClosestPointFromU(struct CRV *pcrv, QW pos, struct CONSTR *pconstr, float u, QW *pposClosest, QW *pnormTangentClosest,
                              float *pu, float *ps);
void FindCrvlClosestPointFromU(struct CRV *pcrv, QW pos, float u, struct CONSTR *pconstr, QW *pposClosest, QW *pnormTangentClosest,
                              float *pu, float *ps);

void FindCrvClosestPointFromU(struct CRV *pcrv, QW pos, float u, struct CONSTR *pconstr, QW *pposClosest, QW *pnormTangentClosest,
                             float *pu, float *ps) {
    if (pcrv->crvk == 0) {
        FindCrvlClosestPointFromU(pcrv, pos, u, pconstr, pposClosest, pnormTangentClosest, pu, ps);
        return;
    }
    FindCrvcClosestPointFromU(pcrv, pos, pconstr, u, pposClosest, pnormTangentClosest, pu, ps);
}
