// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "asega.h"
#include "ps2inline.h"
#include "vu0inline.h"
struct MRSG { float gStart; float gLength; };
struct ACPBLOBJ {
    virtual void Slot1();
    virtual void Slot2();
    virtual void Evaluate(VECTOR *pvectorFirst, VECTOR *pvectorSecond, float gFirst, float gSecond);
};
struct ACPBLDEF : ASEG { u8 unknown_0xB8[8]; int cstride; int ccount; char *abase; };
struct ACPBLTRACK { int offset; int cmrsg; MRSG *amrsg; };
struct ACPBL { char pad0[4]; ACPBLDEF *pdef; ACPBLTRACK *ptrack; ACPBLOBJ **apobj; VECTOR vectorDefault; };
struct ACPBLCHILD { float gScale; ASEG *pdef; };
#if defined(__mips__)
SLY2_OFFSET_CHECK(ACPBLDEF, cstride, 0xC0);
SLY2_OFFSET_CHECK(ACPBL, vectorDefault, 0x10);
#endif
extern VECTOR g_2a2dd0;
extern "C" int ImrsgLookUp__FffiP4MRSGPf(float, float, int, MRSG *, float *);
extern "C" void EvaluateAcpbl(ACPBL *pacpbl, VECTOR *pvectorFirst, VECTOR *pvectorSecond, float gTime, float gRate)
{
    VECTOR vectorFirst, vectorSecond, vectorA, vectorB;
    float gDelta;
    float gNorm;
    int imrsg;
    MRSG *pmrsg;
    if (pacpbl->ptrack == 0) {
        gNorm = gTime / pacpbl->pdef->tLength;
    } else {
        imrsg = ImrsgLookUp__FffiP4MRSGPf(gTime, pacpbl->pdef->tLength, pacpbl->ptrack->cmrsg, pacpbl->ptrack->amrsg, &gDelta);
        pmrsg = &pacpbl->ptrack->amrsg[imrsg];
        gNorm = gDelta / pmrsg->gLength;
    }
    vectorFirst = g_2a2dd0;
    vectorSecond = g_2a2dd0;
    float zero = 0.0f;
    for (int i = 0; i < pacpbl->pdef->ccount; i++) {
        ACPBLCHILD *pchild = (ACPBLCHILD *)(pacpbl->pdef->abase + i * pacpbl->pdef->cstride);
        if (pchild->gScale != zero) {
            ACPBLOBJ *pobj = pacpbl->apobj[i];
            if (pobj == 0) {
                vectorSecond.x = zero;
                vectorFirst = pacpbl->vectorDefault;
                vectorSecond.z = zero;
                vectorSecond.y = zero;
            } else {
                float gA, gB;
                if (pacpbl->ptrack == 0) {
                    float gPeriod = pchild->pdef->tLength;
                    gB = (gRate * gPeriod) / pacpbl->pdef->tLength;
                    gA = gNorm * gPeriod;
                } else {
                    MRSG *pentry = (MRSG *)((char *)pchild + pacpbl->ptrack->offset + imrsg * 8);
                    float gLimit = pchild->pdef->tLength;
                    gA = pentry->gStart + gNorm * pentry->gLength;
                    gB = (gRate * pentry->gLength) / pmrsg->gLength;
                    if (gLimit < gA)
                        gA -= gLimit;
                }
                pobj->Evaluate(&vectorA, &vectorB, gA, gB);
                VectorHolder firstScale = VectorHolderFromWord(*(u32 *)&pchild->gScale);
                *(QW *)&vectorFirst = ScaleAddX(*(QW *)&vectorFirst, *(QW *)&vectorA, firstScale.m_q);
                VectorHolder secondScale = VectorHolderFromWord(*(u32 *)&pchild->gScale);
                *(QW *)&vectorSecond = ScaleAddX(*(QW *)&vectorSecond, *(QW *)&vectorB, secondScale.m_q);
            }
        }
    }
    if (pvectorFirst != 0)
        *pvectorFirst = vectorFirst;
    if (pvectorSecond != 0)
        *pvectorSecond = vectorSecond;
}
