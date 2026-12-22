// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "xf.h"
#include "asega.h"
#include "act.h"
#include "vu0inline.h"

/* a blend aseg: an ASEG that mixes the weighted asegs of its entries (cbBl bytes each, from abl) */
struct ASEGBL : ASEG {
    u8 unknown_0xB8[0x8];
    /* 0xC0 */ s32 cbBl;         /* reader: CalculateBlendAmrsg, ReblendAsegbl, func_00138BA0 (the entry stride) */
    /* 0xC4 */ s32 cbl;          /* the entry count */
    /* 0xC8 */ char *abl;        /* the entries */
    /* 0xCC */ s32 cmrsgc;       /* ReblendAsegbl */
    /* 0xD0 */ struct MRSGC *pamrsgc; /* ReblendAsegbl */
    /* 0xD4 */ s32 dominant;     /* SetAsegblIpasegDominant */
    /* 0xD8 */ ASEG *pasegEvents; /* ReblendAsegbl */
};

/* one entry of a blend aseg: its weight and the aseg it plays */
struct BLENDENTRY { float w; ASEG *paseg; };

/* a blend's record of one section: where it starts and its length, in the aseg's own time */
struct MRSG { float gStart; float gLength; };

/* where an entry keeps its keyframes, how many there are, and the blended ones */
struct MRSGTABLE_138660 { int offset; int count; MRSG *entries; };
struct ACS {
    virtual void Slot1();
    virtual void Evaluate(XF *pxf);
};
struct ACSB { int unknown_0x0; ASEGBL *pasegbl; MRSGTABLE_138660 *mrsg; ACS **apacs; QW rest; };

extern "C" void EvaluateBezierPos__FfffP6VECTORN63(float, float, float, QW, QW, QW, QW, QW *, QW *, QW *);
int ImrsgLookUp(float, float, int, MRSG *, float *);

static inline void ZeroVector(VECTOR *pvec)
{
    pvec->z = 0.0f;
    pvec->y = 0.0f;
    pvec->x = 0.0f;
}


union VU_SCALE { QW q; VECTOR v; };

/* *psum += *pvec * weight.x */
static inline void AddScaled(QW *psum, const VECTOR *pvec, QW weight)
{
    VU_SCALE scale;
    scale.q = weight;
    *psum = ScaleAddX(*psum, *(const QW *)pvec, scale.q);
}

extern "C" void EvaluateAcsb__FP4ACSBP3ALOfiP7MATRIX3(ACSB *pacsb, XF *pxf)
{
    float ratio;
    int imrsg;
    if (pacsb->pasegbl->dominant >= 0) {
        ACS *pacs = pacsb->apacs[pacsb->pasegbl->dominant];
        if (pacs != 0) {
            pacs->Evaluate(pxf);
        } else {
            QW rest = pacsb->rest;
            pxf->sub = 2;
            pxf->field_0xE0 = rest;
            pxf->posGoal = rest;
            ZeroVector((VECTOR *)&pxf->velGoal);
            ZeroVector((VECTOR *)&pxf->accelQ);
            pxf->tMin = 0.0f;
            pxf->tMax = 1.0f;
            pxf->ptMin = &pxf->tMin;
            pxf->ptMax = &pxf->tMax;
        }
        return;
    }
    float t = *pxf->ptMin;
    float tEntry;
    if (pacsb->mrsg == 0) {
        ratio = t / pacsb->pasegbl->tLength;
    } else {
        imrsg = ImrsgLookUp(t, pacsb->pasegbl->tLength, pacsb->mrsg->count, pacsb->mrsg->entries, &tEntry);
        ratio = tEntry / pacsb->mrsg->entries[imrsg].gLength;
    }
    QW posSum = VectorZero();
    QW velSum = VectorZero();
    for (int ibl = 0; ibl < pacsb->pasegbl->cbl; ibl++) {
        BLENDENTRY *pbl = (BLENDENTRY *)(pacsb->pasegbl->abl + ibl * pacsb->pasegbl->cbBl);
        if (pbl->w != 0.0f) {
            ACS *pacs = pacsb->apacs[ibl];
            VECTOR pos;
            VECTOR vel;
            XF xf;
            float tPlay;
            if (pacs == 0) {
                *(QW *)&pos = pacsb->rest;
                ZeroVector(&vel);
            } else {
                float svt;
                if (pacsb->mrsg == 0) {
                    float tLength = pbl->paseg->tLength;
                    tPlay = ratio * tLength;
                    svt = tLength / pacsb->pasegbl->tLength;
                } else {
                    MRSG *pmrsg = (MRSG *)((char *)pbl + pacsb->mrsg->offset) + imrsg;
                    float tLength = pbl->paseg->tLength;
                    tPlay = pmrsg->gStart + ratio * pmrsg->gLength;
                    if (tLength < tPlay)
                        tPlay -= tLength;
                    svt = pmrsg->gLength / pacsb->mrsg->entries[imrsg].gLength;
                }
                memset(&xf, 0, sizeof(xf));
                xf.ptMin = &tPlay;
                pacs->Evaluate(&xf);
                EvaluateBezierPos__FfffP6VECTORN63(xf.tMax - xf.tMin, tPlay - xf.tMin, svt, xf.posGoal, xf.velGoal, xf.field_0xE0, xf.accelQ,
                                                   (QW *)&pos, (QW *)&vel, 0);
            }
            QW weight = VectorHolderFromMemory(pbl->w).m_q; // retail: lw rX,off(rY); qmtc2.ni rX
            AddScaled(&posSum, &pos, weight);
            AddScaled(&velSum, &vel, weight);
        }
    }
    pxf->sub = 4;
    pxf->velGoal = velSum;
    pxf->posGoal = posSum;
}
