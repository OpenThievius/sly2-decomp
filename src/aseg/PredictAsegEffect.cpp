// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "alloc.h"
#include "asega.h"
#include "xf.h"
#include "vu0inline.h"

extern "C" {
void *memset(void *, int, unsigned int);
void *CStackFrame_Construct(void *);
void CStackFrame_Destructor(void *, int);
void *PvAllocStackImpl__Fi(ALLOCREQ *);
void BindAsegChn(ASEG *, ALO *, ASEGCHN *, SO **, XF **);
MATRIX4 BuildXfLocalMatrix(XF *, QW);
MATRIX4 BuildXfAngularRateMatrix(XF *, MATRIX4 *, QW, QW);
MATRIX4 BuildXfLinearRateMatrix(XF *, QW);
}
MATRIX4 operator*(const MATRIX4 &, const MATRIX4 &);

static inline ALLOCREQ *Aligned(ALLOCREQ *preq)
{
    preq->cbAlign = 0x10;
    return preq;
}

static inline void *PvAllocStack(int cb)
{
    ALLOCREQ req;
    req.cb = cb;
    return PvAllocStackImpl__Fi(Aligned(&req));
}

static inline void ClearMatrix(MATRIX4 *pmat)
{
    memset(pmat, 0, sizeof(*pmat));
}

static inline void SetIdentity(MATRIX4 *pmat)
{
    memset(pmat, 0, sizeof(*pmat));
    pmat->mat[3][3] = 1.0f;
    pmat->mat[2][2] = 1.0f;
    pmat->mat[1][1] = 1.0f;
    pmat->mat[0][0] = 1.0f;
}

static inline void AddMatrix(MATRIX4 *sum, const MATRIX4 &first, const MATRIX4 &second)
{
    for (int row = 0; row < 4; row++)
        sum->row[row] = VectorAdd(first.row[row], second.row[row]);
}

extern "C" void PredictAsegEffect(ASEG *paseg, ALO *paloRoot, float t, float svt, XF *pxfLeaf, XF *pxfBasis, MATRIX4 *pmat, MATRIX4 *pmatRate)
{
    MATRIX4 matLocal;
    MATRIX4 matLocalRate;
    MATRIX4 matAccum;
    MATRIX4 matAccumRate;
    char frame[0x10];
    QW avec[2];
    XF **apxfChn;
    int ichn;
    ASEGCHN *pchn;
    CStackFrame_Construct(frame);
    ClearMatrix(&matAccumRate);
    SetIdentity(&matAccum);
    apxfChn = (XF **)PvAllocStack(paseg->cchn * sizeof(XF *));
    for (ichn = 0; ichn < paseg->cchn; ichn++) {
        pchn = &paseg->achn[ichn];
        if (pchn->grf & 0x40000000) {
            apxfChn[ichn] = 0;
        } else {
            SO *pso;
            BindAsegChn(paseg, paloRoot, pchn, &pso, &apxfChn[ichn]);
        }
    }
    for (XF *pxf = pxfLeaf; pxf != pxfBasis; pxf = pxf->pxfParent) {
        for (ichn = 0; ichn < paseg->cchn; ichn++) {
            pchn = &paseg->achn[ichn];
            if (pxf == apxfChn[ichn] && (pchn->grf & 0x80000000) == 0) {
                pchn->panim->GetValues(t, svt, (float *)&avec[0], (float *)&avec[1]);
                matLocal = BuildXfLocalMatrix(pxf, avec[0]);
                switch (pxf->dof) {
                case 6:
                case 7:
                    matLocalRate = BuildXfAngularRateMatrix(pxf, &matLocal, avec[0], avec[1]);
                    break;
                default:
                    matLocalRate = BuildXfLinearRateMatrix(pxf, avec[1]);
                    break;
                }
                goto accumulate;
            }
        }
        matLocal = pxf->mat;
        ClearMatrix(&matLocalRate);
    accumulate:
        {
            MATRIX4 sum;
            AddMatrix(&sum, matLocal * matAccumRate, matLocalRate * matAccum);
            matAccumRate = sum;
        }
        matAccum = matLocal * matAccum;
    }
    if (pmat != 0)
        *pmat = matAccum;
    if (pmatRate != 0)
        *pmatRate = matAccumRate;
    CStackFrame_Destructor(frame, 2);
}
