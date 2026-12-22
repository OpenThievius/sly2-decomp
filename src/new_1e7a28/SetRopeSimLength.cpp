// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "vu0inline.h"
#include "crv.h"
#include "ropesim.h"
extern "C" void InvalidateCrvCache(CRV *);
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
        int next = ccv;
        for (;;) {
            if (length < prope->as[next - 2] + g_2c3678 * prope->dsNode) {
                prope->as[next - 1] = length;
                break;
            }
            if (next < prope->capacity) {
                next++;
                prope->apos[next - 1] = prope->apos[next - 2];
                prope->avel[next - 1] = prope->avel[next - 2];
                prope->as[next - 1] = length;
                prope->pcrv->apos[next - 1] = prope->pcrv->apos[next - 2];
                prope->pcrv->as[next - 1] = prope->pcrv->as[next - 2];
                prope->as[next - 2] = prope->as[next - 3] + prope->dsNode;
                float t = (prope->as[next - 2] - prope->as[next - 3]) / (prope->as[next - 1] - prope->as[next - 3]);
                float inverse = 1.0f - t;
                StoreBlend(&prope->apos[next - 2], inverse, prope->apos[next - 3], t, prope->apos[next - 1]);
                StoreBlend(&prope->avel[next - 2], inverse, prope->avel[next - 3], t, prope->avel[next - 1]);
                StoreBlend(&prope->pcrv->apos[next - 2], inverse, prope->pcrv->apos[next - 3], t, prope->pcrv->apos[next - 1]);
                prope->pcrv->as[next - 2] = inverse * prope->pcrv->as[next - 3] + t * prope->pcrv->as[next - 1];
            } else {
                prope->mode = 0;
                break;
            }
        }
        prope->pcrv->ccv = next;
    }
    InvalidateCrvCache(prope->pcrv);
}
