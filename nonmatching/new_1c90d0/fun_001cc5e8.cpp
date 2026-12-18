// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "vu0inline.h"
#include "alloc.h"
#include "xf.h"
#include "jt.h"
struct ASEG { char pad[0x74]; float dur; };
struct ITEM { float g; ASEG *paseg; int pad; void *pcrvStart; void *pcrvEnd; };
struct VTF { char pad[0x100]; short delta; short idx; XF *(*fn)(void *, MATRIX4 *); };
struct VTC { char pad[0x48]; short delta; short idx; void (*fn)(void *); };
struct PLO { char pad[0xC]; VTF *vptr; };
union VU_VECTOR { QW q; VECTOR v; };
struct CRV { char pad0[0xC]; VTC *vptr; char pad1[0xE0 - 0x10]; int crvk; int pade4; int cpoint; float *pu; float *pv; VU_VECTOR *ppos; };
struct CARRY {
    JT *pjt; void *ppasega; ITEM item[2]; void *pasegbl; PLO *palo; XF *pxfSource; char pad3c[4]; MATRIX4 matBase;
};
extern "C" CRV *PloNew(int, JT *, int, int);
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

void func_001CC5E8(CARRY *pcarry, JT *pjt, void *ppasega)
{
    pcarry->pjt = pjt;
    pcarry->ppasega = ppasega;
    if (pcarry->palo) {
        MATRIX4 matSource;
        XF *pxfSource = pcarry->palo->vptr->fn((char *)pcarry->palo + pcarry->palo->vptr->delta, &matSource);
        pcarry->matBase = matSource;
        pcarry->pxfSource = pxfSource;
        while (pcarry->pxfSource->dof != 6) {
            pcarry->matBase = pcarry->pxfSource->mat * pcarry->matBase;
            pcarry->pxfSource = pcarry->pxfSource->pxfParent;
        }
        int citem = 0;
        for (int iitem = 0; iitem < 2; iitem++) {
            ASEG *paseg = pcarry->item[iitem].paseg;
            if (paseg) {
                citem++;
                for (int icurve = 0; icurve < 2; icurve++) {
                    CRV *pcrv = PloNew(10, pcarry->pjt, 0xB2, -1);
                    pcrv->crvk = 0;
                    pcrv->cpoint = g_2c1ed0;
                    {
                        ALLOCREQ req;
                        req.cb = g_2c1ed0 << 2;
                        pcrv->pu = (float *)PvAllocSwImpl__Fi(Aligned(&req));
                        req.cb = g_2c1ed0 << 2;
                        pcrv->pv = (float *)PvAllocSwImpl__Fi(Aligned(&req));
                        req.cb = g_2c1ed0 << 4;
                        pcrv->ppos = (VU_VECTOR *)PvAllocSwImpl__Fi(Aligned(&req));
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
                            PredictAsegEffect(u * paseg->dur, 0.0f, paseg, pcarry->pjt, pxfMeasure, pcarry->pjt->pxfRoot, &matBone, 0);
                            pcrv->pu[isample] = u;
                            pcrv->ppos[isample].q = TransformPoint(matAnchor.row[3], matBone.row[0], matBone.row[1], matBone.row[2], matBone.row[3]);
                        }
                    }
                    pcrv->vptr->fn((char *)pcrv + pcrv->vptr->delta);
                    MeasureCrv(pcrv);
                    if (icurve == 0)
                        pcarry->item[iitem].pcrvStart = pcrv;
                    else
                        pcarry->item[iitem].pcrvEnd = pcrv;
                }
            }
        }
        if (citem == 2) {
            pcarry->item[0].g = 1.0f;
            EnsureAsegBlendDynamic(pcarry->pjt, 0x14, 2, &pcarry->item[0], 0, 0, 0, &pcarry->pasegbl);
        }
    }
}
