// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "ps2inline.h"
#include "blip.h"
/* EMITPARAMS::table of the blip kind: a count, then the colours */
struct EMITCOLORS {
    s32 ccolor;
    u8 colors[1];
};
extern "C" {
extern QW g_2a2dd0;
int FFloatsNear__Ffff(float first, float second, float epsilon);
void PrescaleClq__FP3CLQffT0(CLQ *pclqSrc, float ru, float du, CLQ *pclqDst);
void PropagateBlipgShader__FP5BLIPG(BLIPG *pblipg, int oidShader);
void SetEmitdvEmitb__FP6EMITDVP5EMITB(EMITDV *pemitdv, EMITB *pemitb);
}

static inline int FVectorsNear(QW first, QW second, float epsilon)
{
    int fNear = 0;
    if (FFloatsNear__Ffff(LaneX(first), LaneX(second), epsilon)
        && FFloatsNear__Ffff(LaneYInGeneralRegister(first), LaneYInGeneralRegister(second), epsilon))
        fNear = FFloatsNear__Ffff(LaneZInGeneralRegister(first), LaneZInGeneralRegister(second), epsilon) != 0;
    return fNear;
}

static inline float GEvaluateClq(CLQ *pclq, float u)
{
    return pclq->g0 + u * (pclq->g1 + u * pclq->g2);
}

static inline void SetClq(CLQ *pclq, float g0, float g1, float g2)
{
    pclq->g0 = g0;
    pclq->g1 = g1;
    pclq->g2 = g2;
}

/* the largest magnitude of the three */
static inline float GMaxAbs(float *ag)
{
    float g0 = __builtin_fabsf(ag[0]);
    float g1 = __builtin_fabsf(ag[1]);
    float g2 = __builtin_fabsf(ag[2]);
    if (g1 < g0 && g2 < g0)
        return g0;
    if (g2 < g1)
        return g1;
    return g2;
}

extern "C" void SetBlipgEmitb__FP5BLIPGP5EMITB(BLIPG *pblipg, EMITB *pemitb)
{
    float gScale = 1.0f;
    int kind = pemitb->params.kind;
    pblipg->blipok = kind;
    if (kind == 1)
        gScale = pemitb->params.payloadFloat;
    pblipg->field_0x440 = gScale;
    EMITCOLORS *pcolors = (EMITCOLORS *)pemitb->params.table;
    if (pcolors) {
        pblipg->hasColor = pcolors->ccolor;
        for (int icolor = 0; icolor < pblipg->hasColor; icolor++) {
            int icolorDst = pblipg->hasColor - icolor - 1;
            for (int ib = 0; ib < 4; ib++)
                pblipg->colors[icolorDst * 4 + ib] = (pcolors->colors[icolor * 4 + ib] + 1) >> 1;
        }
        pblipg->fEven = pemitb->params.colorRanges;
    }
    PropagateBlipgShader__FP5BLIPG(pblipg, pemitb->params.oidC);
    memset(&pblipg->clqFrame, 0, 0x10);
    if (pblipg->cqwTexture > 1) {
        if (pemitb->params.gMin != 0.0f)
            pblipg->clqFrame.g1 = pblipg->cqwTexture / pemitb->params.gMin;
        else
            pblipg->clqFrame.g1 = pblipg->cqwTexture / pemitb->emitv.fields.duration;
    }
    PrescaleClq__FP3CLQffT0(&pemitb->emitv.fields.clqRate, 1.0f / pemitb->emitv.fields.duration, 0.0f, &pblipg->clqRate);
    PrescaleClq__FP3CLQffT0(&pemitb->params.clqSize, 1.0f / pemitb->emitv.fields.duration, 0.0f, &pblipg->clqSize);
    if (pblipg->clqSize.g1 == 0.0f && pblipg->clqSize.g2 == 0.0f) {
        pblipg->radiusBase = __builtin_fabsf(pblipg->clqSize.g0);
    } else {
        float ag[3];
        float dt = pemitb->emitv.fields.duration;
        ag[0] = pblipg->clqSize.g0;
        ag[1] = 0.0f;
        ag[2] = GEvaluateClq(&pblipg->clqSize, dt);
        if (pblipg->clqSize.g2 != 0.0f) {
            float u = -pblipg->clqSize.g1 / (2.0f * pblipg->clqSize.g2);
            if (0.0f < u && u < dt)
                ag[1] = GEvaluateClq(&pblipg->clqSize, u);
        }
        pblipg->radiusBase = GMaxAbs(ag);
    }
    SetClq(&pblipg->clqLife, 0.0f, 1.0f / pemitb->emitv.fields.duration, 0.0f);
    int fStatic = 0;
    pblipg->mode = pemitb->params.blipmk;
    if (pblipg->mode == 0) {
        if (FVectorsNear(g_2a2dd0, pemitb->emitv.fields.direction, 0.0001f) && pemitb->emitv.fields.field_0x08 == 0.0f
            && pemitb->emitv.fields.field_0x30 == 0.0f)
            fStatic = 1;
    }
    if (fStatic)
        pblipg->mode = 1;
    memset(&pblipg->emitdv, 0, sizeof(EMITDV));
    if (pblipg->mode == 0)
        SetEmitdvEmitb__FP6EMITDVP5EMITB(&pblipg->emitdv, pemitb);
}
