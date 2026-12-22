// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "vu0inline.h"
#include "alloc.h"
#include "xf.h"
#include "jt.h"
#include "crv.h"
#include "asega.h"
#include "carrypart.h"
union VU_VECTOR { QW q; VECTOR v; };
extern "C" LO *PloNew(int, LO *, int, int);
extern "C" void *PvAllocSwImpl__Fi(ALLOCREQ *);
void MeasureCrv(CRV *);
extern "C" void PredictAsegEffect(float, float, ASEG *, JT *, XF *, XF *, MATRIX4 *, int);
extern "C" void EnsureAsegBlendDynamic(JT *, int, int, void *, int, int, int, void *);
MATRIX4 operator*(const MATRIX4 &, const MATRIX4 &);
extern int g_2c1ed0;

// Sets the request's alignment through the pointer the allocator is then given (as LoadTaskFromBrx).
static inline ALLOCREQ *Aligned(ALLOCREQ *preq)
{
    preq->cbAlign = 16;
    return preq;
}

static inline void SetIdentity(MATRIX4 *pmat)
{
    memset(pmat, 0, sizeof(*pmat));
    pmat->mat[3][3] = 1.0f;
    pmat->mat[2][2] = 1.0f;
    pmat->mat[1][1] = 1.0f;
    pmat->mat[0][0] = 1.0f;
}

// Samples the two curves of each blended animation, from the source object's transform.
static inline void BuildReachCurves(CARRYPART *pcarry)
{
    if (pcarry->source) {
        MATRIX4 matSource;
        XF *pxfSource = (XF *)pcarry->source->Slot32(&matSource);
        pcarry->matBase = matSource;
        pcarry->pxfSource = pxfSource;
        while (pcarry->pxfSource->dof != 6) {
            pcarry->matBase = pcarry->pxfSource->mat * pcarry->matBase;
            pcarry->pxfSource = pcarry->pxfSource->pxfParent;
        }
        int citem = 0;
        for (int iitem = 0; iitem < 2; iitem++) {
            ASEG *paseg = pcarry->ablend[iitem].paseg;
            if (paseg) {
                citem++;
                for (int icurve = 0; icurve < 2; icurve++) {
                    CRV *pcrv = (CRV *)PloNew(10, pcarry->pjt, 0xB2, -1);
                    pcrv->crvk = 0;
                    pcrv->ccv = g_2c1ed0;
                    {
                        ALLOCREQ req;
                        req.cb = g_2c1ed0 << 2;
                        pcrv->au = (float *)PvAllocSwImpl__Fi(Aligned(&req));
                        req.cb = g_2c1ed0 << 2;
                        pcrv->as = (float *)PvAllocSwImpl__Fi(Aligned(&req));
                        req.cb = g_2c1ed0 << 4;
                        pcrv->apos = (QW *)PvAllocSwImpl__Fi(Aligned(&req));
                    }
                    {
                        MATRIX4 matAnchor;
                        XF *pxfMeasure;
                        if (icurve == 0) {
                            matAnchor = matSource;
                            pxfMeasure = pxfSource;
                        } else {
                            pxfMeasure = pcarry->pxfSource;
                            SetIdentity(&matAnchor);
                        }
                        for (int isample = 0; isample < g_2c1ed0; isample++) {
                            MATRIX4 matBone;
                            float u = (float)isample / (float)(g_2c1ed0 - 1);
                            PredictAsegEffect(u * paseg->tLength, 0.0f, paseg, pcarry->pjt, pxfMeasure, pcarry->pjt->pxfRoot, &matBone, 0);
                            pcrv->au[isample] = u;
                            ((VU_VECTOR *)pcrv->apos)[isample].q = TransformPoint(matAnchor.row[3], matBone.row[0], matBone.row[1], matBone.row[2], matBone.row[3]);
                        }
                    }
                    pcrv->Remove();
                    MeasureCrv(pcrv);
                    if (icurve == 0)
                        pcarry->ablend[iitem].pcrvStart = pcrv;
                    else
                        pcarry->ablend[iitem].pcrvEnd = pcrv;
                }
            }
        }
        if (citem == 2) {
            pcarry->ablend[0].g = 1.0f;
            EnsureAsegBlendDynamic(pcarry->pjt, 0x14, 2, &pcarry->ablend[0], 0, 0, 0, &pcarry->pasegbl);
        }
    }
}

void func_001CC5E8(CARRYPART *pcarry, JT *pjt, void *ppasega)
{
    pcarry->pjt = pjt;
    pcarry->ppasega = ppasega;
    BuildReachCurves(pcarry);
}
