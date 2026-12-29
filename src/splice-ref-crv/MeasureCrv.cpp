// SPDX-License-Identifier: GPL-3.0-or-later
#include "crv.h"
#include "sly2.h"
#include "ps2inline.h"
#include "vu0inline.h"
extern "C" void InvalidateCrvCache(struct CRV *crv);
extern "C" void FillCrvcCache(CRV *, int);
extern "C" void RemeasureRopeSim(struct ROPESIM *);
// steer-ok: the rows are read through the helper's pointer, as retail does; written inline it scores 38
static inline QW PosCrvWorld(CRV *pcrv, int icv)
{
    const QW *rows = pcrv->arowCurve;
    return TransformPoint(pcrv->apos[icv], rows[0], rows[1], rows[2], rows[3]);
}
extern "C" void MeasureCrv(CRV *pcrv)
{
    InvalidateCrvCache(pcrv);
    MATRIX4 *pmat = pcrv->PmatWorld();
    pcrv->arowCurve[0] = pmat->row[0];
    pcrv->arowCurve[1] = pmat->row[1];
    pcrv->arowCurve[2] = pmat->row[2];
    pcrv->arowCurve[3] = pmat->row[3];
    if (pcrv->crvk == 0) {
        QW posPrevious = PosCrvWorld(pcrv, 0);
        float s;
        pcrv->as[0] = s = 0.0f;
        for (int icv = 1; icv < pcrv->ccv; icv++) {
            QW posCurrent = PosCrvWorld(pcrv, icv);
            s += LaneX(SqrtX(SquaredLength(VectorSub(posPrevious, posCurrent))));
            pcrv->as[icv] = s;
            posPrevious = posCurrent;
        }
    } else {
        pcrv->as[0] = 0.0f;
        for (int icv = 0; icv < pcrv->ccv - 1; icv++) {
            FillCrvcCache(pcrv, icv);
            pcrv->as[icv + 1] = pcrv->as[icv] + pcrv->mpisamps[CRV_SAMPLE_SPANS];
        }
    }
    if (pcrv->pattach != 0)
        RemeasureRopeSim(pcrv->pattach);
}
