// SPDX-License-Identifier: GPL-3.0-or-later
#include "blip.h"
#include "clq.h"
#include "ps2inline.h"
extern "C" QW g_2a2dd0;
extern "C" int FFloatsNear__Ffff(float, float, float);
extern "C" void PrescaleClq__FP3CLQffT0(CLQ *, CLQ *, float, float);
extern "C" void PropagateBlipgShader__FP5BLIPG(BLIPG *, int);
extern "C" void SetEmitdvEmitb__FP6EMITDVP5EMITB(EMITDV *, EMITB *);

extern "C" void SetBlipgEmitb__FP5BLIPGP5EMITB(BLIPG *pblipg, EMITB *pemitb)
{
    pblipg->blipok = pemitb->params.kind;
    pblipg->field_0x440 = pemitb->params.kind == 1 ? pemitb->params.payloadFloat : 1.0f;
    if (pemitb->params.table != 0) {
        s32 *table = pemitb->params.table;
        pblipg->hasColor = table[0];
        for (int i = 0; i < pblipg->hasColor; i++) {
            for (int j = 0; j < 4; j++)
                pblipg->colors[(pblipg->hasColor - i - 1) * 4 + j] = (((u8 *)&table[i + 1])[j] + 1) >> 1;
        }
        pblipg->fEven = pemitb->params.colorRanges;
    }
    PropagateBlipgShader__FP5BLIPG(pblipg, pemitb->params.oidC);
    memset(&pblipg->field_0x140, 0, 0x10);
    float duration = pemitb->emitv.fields.duration;
    if (pblipg->cqwTexture >= 2) {
        float divisor = pemitb->params.gMin;
        if (divisor == 0.0f)
            divisor = duration;
        pblipg->field_0x144 = (float)pblipg->cqwTexture / divisor;
    }
    PrescaleClq__FP3CLQffT0((CLQ *)pemitb->emitv.fields.rate, (CLQ *)pblipg->clqRate, 1.0f / duration, 0.0f);
    PrescaleClq__FP3CLQffT0((CLQ *)&pemitb->params.vecScale, (CLQ *)pblipg->clqSize, 1.0f / duration, 0.0f);
    float radius = pblipg->clqSize[0];
    if (pblipg->clqSize[1] != 0.0f || pblipg->clqSize[2] != 0.0f) {
        float mid = 0.0f;
        float end = radius + duration * (pblipg->clqSize[1] + duration * pblipg->clqSize[2]);
        if (pblipg->clqSize[2] != 0.0f) {
            float t = -pblipg->clqSize[1] / (2.0f * pblipg->clqSize[2]);
            if (0.0f < t && t < duration)
                mid = radius + t * (pblipg->clqSize[1] + t * pblipg->clqSize[2]);
        }
        radius = __builtin_fabsf(radius);
        mid = __builtin_fabsf(mid);
        end = __builtin_fabsf(end);
        if (mid < radius && end < radius)
            ;
        else if (end < mid)
            radius = mid;
        else
            radius = end;
    } else {
        radius = __builtin_fabsf(radius);
    }
    pblipg->radiusBase = radius;
    pblipg->field_0x150 = 0;
    pblipg->field_0x154 = 1.0f / duration;
    pblipg->field_0x158 = 0;
    pblipg->mode = pemitb->params.blipmk;
    if (pblipg->mode == 0) {
        QW vec = pemitb->emitv.q[1];
        float eps = 0.0001f;
        if (FFloatsNear__Ffff(LaneX(g_2a2dd0), LaneX(vec), eps) &&
            FFloatsNear__Ffff(LaneYInGeneralRegister(g_2a2dd0), LaneYInGeneralRegister(vec), eps) &&
            FFloatsNear__Ffff(LaneZInGeneralRegister(g_2a2dd0), LaneZInGeneralRegister(vec), eps) &&
            pemitb->emitv.fields.field_0x08 == 0.0f && pemitb->emitv.fields.field_0x30 == 0.0f)
            pblipg->mode = 1;
    }
    memset(&pblipg->emitdv, 0, sizeof(EMITDV));
    if (pblipg->mode == 0)
        SetEmitdvEmitb__FP6EMITDVP5EMITB(&pblipg->emitdv, pemitb);
}
