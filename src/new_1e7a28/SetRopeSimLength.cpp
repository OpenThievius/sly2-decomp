// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "vu0inline.h"
#include "crv.h"
#include "ropesim.h"
extern "C" void InvalidateCrvCache(struct CRV *crv);
extern float g_2c3678;

/* *pout = first * scaleFirst + second * scaleSecond */
static inline void StoreBlend(QW *pout, float scaleFirst, const QW &first, float scaleSecond, const QW &second)
{
    QW holderFirst = VectorHolderFromFloat(scaleFirst).m_q;
    QW valueFirst = first;
    *pout = BlendX(holderFirst, valueFirst, VectorHolderFromFloat(scaleSecond).m_q, second);
}

/* cuts the rope at length, or grows it one control point at a time until the last interval is short enough or the arrays are full */
extern "C" void SetRopeSimLength(ROPESIM *prope, float length)
{
    int ccv = prope->pcrv->ccv;
    if (length < prope->as[ccv - 1]) {
        int icv = ccv;
        for (;;) {
            icv--;
            if (icv < 0 || prope->as[icv] < length)
                break;
        }
        icv++;
        prope->pcrv->ccv = icv + 1;
        prope->as[icv] = length;
    } else {
        int ccvNew = ccv;
        for (;;) {
            if (length < prope->as[ccvNew - 2] + g_2c3678 * prope->dsNode) {
                prope->as[ccvNew - 1] = length;
                break;
            }
            if (ccvNew < prope->capacity) {
                ccvNew++;
                prope->apos[ccvNew - 1] = prope->apos[ccvNew - 2];
                prope->avel[ccvNew - 1] = prope->avel[ccvNew - 2];
                prope->as[ccvNew - 1] = length;
                prope->pcrv->apos[ccvNew - 1] = prope->pcrv->apos[ccvNew - 2];
                prope->pcrv->as[ccvNew - 1] = prope->pcrv->as[ccvNew - 2];
                prope->as[ccvNew - 2] = prope->as[ccvNew - 3] + prope->dsNode;
                float uBetween = (prope->as[ccvNew - 2] - prope->as[ccvNew - 3]) / (prope->as[ccvNew - 1] - prope->as[ccvNew - 3]);
                float inverse = 1.0f - uBetween;
                StoreBlend(&prope->apos[ccvNew - 2], inverse, prope->apos[ccvNew - 3], uBetween, prope->apos[ccvNew - 1]);
                StoreBlend(&prope->avel[ccvNew - 2], inverse, prope->avel[ccvNew - 3], uBetween, prope->avel[ccvNew - 1]);
                StoreBlend(&prope->pcrv->apos[ccvNew - 2], inverse, prope->pcrv->apos[ccvNew - 3], uBetween, prope->pcrv->apos[ccvNew - 1]);
                prope->pcrv->as[ccvNew - 2] = inverse * prope->pcrv->as[ccvNew - 3] + uBetween * prope->pcrv->as[ccvNew - 1];
            } else {
                prope->mode = 0;
                break;
            }
        }
        prope->pcrv->ccv = ccvNew;
    }
    InvalidateCrvCache(prope->pcrv);
}
