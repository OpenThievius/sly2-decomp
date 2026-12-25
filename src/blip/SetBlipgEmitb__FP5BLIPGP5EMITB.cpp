// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "ps2inline.h"
#include "blip.h"
#define COLOR_CHANNELS 4

/* EMITPARAMS::kind of a particle system */
#define BLIP_KIND_STRETCHED 1

/* BLIPG::mode: how its particles move */
#define BLIP_MOTION_ACCELERATED 0 /* by the velocity step matrix */
#define BLIP_MOTION_STRAIGHT 1    /* at a constant velocity */

/* EMITPARAMS::table of a particle system: a count, then the colours */
struct EMITCOLORS {
    s32 ccolor;
    u8 colors[1];
};
extern "C" {
extern QW g_2a2dd0; /* zero */
int FFloatsNear__Ffff(float first, float second, float epsilon);
void PrescaleClq__FP3CLQffT0(CLQ *source, float scale, float offset, CLQ *destination);
void PropagateBlipgShader__FP5BLIPG(BLIPG *blipg, int shaderOid);
void SetEmitdvEmitb__FP6EMITDVP5EMITB(EMITDV *velocityStep, EMITB *record);
}

static inline int FVectorsNear(QW first, QW second, float epsilon)
{
    int isNear = 0;
    if (FFloatsNear__Ffff(LaneX(first), LaneX(second), epsilon)
        && FFloatsNear__Ffff(LaneYInGeneralRegister(first), LaneYInGeneralRegister(second), epsilon))
        isNear = FFloatsNear__Ffff(LaneZInGeneralRegister(first), LaneZInGeneralRegister(second), epsilon) != 0;
    return isNear;
}

static inline float GEvaluateClq(CLQ *curve, float u)
{
    return curve->g0 + u * (curve->g1 + u * curve->g2);
}

static inline void SetClq(CLQ *curve, float g0, float g1, float g2)
{
    curve->g0 = g0;
    curve->g1 = g1;
    curve->g2 = g2;
}

/* the largest magnitude of the three */
static inline float GMaxAbs(float *values)
{
    float first = __builtin_fabsf(values[0]);
    float second = __builtin_fabsf(values[1]);
    float third = __builtin_fabsf(values[2]);
    if (second < first && third < first)
        return first;
    if (third < second)
        return second;
    return third;
}

/* Gives a particle system the look and motion of its spawn record: sprite kind, colours (last first), texture frames over a life, size and
   rate curves, the largest size a particle reaches, and how it moves. */
extern "C" void SetBlipgEmitb__FP5BLIPGP5EMITB(BLIPG *blipg, EMITB *record)
{
    float stretch = 1.0f;
    int kind = record->params.kind;
    blipg->blipok = kind;
    if (kind == BLIP_KIND_STRETCHED)
        stretch = record->params.payloadFloat;
    blipg->field_0x440 = stretch;
    EMITCOLORS *colorTable = (EMITCOLORS *)record->params.table;
    if (colorTable) {
        blipg->hasColor = colorTable->ccolor;
        for (int index = 0; index < blipg->hasColor; index++) {
            int destination = blipg->hasColor - index - 1;
            for (int channel = 0; channel < COLOR_CHANNELS; channel++)
                blipg->colors[destination * COLOR_CHANNELS + channel] = (colorTable->colors[index * COLOR_CHANNELS + channel] + 1) >> 1;
        }
        blipg->fEven = record->params.colorRanges;
    }
    PropagateBlipgShader__FP5BLIPG(blipg, record->params.oidC);
    memset(&blipg->clqFrame, 0, 0x10);
    if (blipg->cqwTexture > 1) {
        if (record->params.gMin != 0.0f)
            blipg->clqFrame.g1 = blipg->cqwTexture / record->params.gMin;
        else
            blipg->clqFrame.g1 = blipg->cqwTexture / record->emitv.duration;
    }
    PrescaleClq__FP3CLQffT0(&record->emitv.clqRate, 1.0f / record->emitv.duration, 0.0f, &blipg->clqRate);
    PrescaleClq__FP3CLQffT0(&record->params.clqSize, 1.0f / record->emitv.duration, 0.0f, &blipg->clqSize);
    if (blipg->clqSize.g1 == 0.0f && blipg->clqSize.g2 == 0.0f) {
        blipg->radiusBase = __builtin_fabsf(blipg->clqSize.g0);
    } else {
        float extremes[3];
        float lifetime = record->emitv.duration;
        extremes[0] = blipg->clqSize.g0;
        extremes[1] = 0.0f;
        extremes[2] = GEvaluateClq(&blipg->clqSize, lifetime);
        if (blipg->clqSize.g2 != 0.0f) {
            float turningPoint = -blipg->clqSize.g1 / (2.0f * blipg->clqSize.g2);
            if (0.0f < turningPoint && turningPoint < lifetime)
                extremes[1] = GEvaluateClq(&blipg->clqSize, turningPoint);
        }
        blipg->radiusBase = GMaxAbs(extremes);
    }
    SetClq(&blipg->clqLife, 0.0f, 1.0f / record->emitv.duration, 0.0f);
    int isStraight = 0;
    blipg->mode = record->params.blipmk;
    if (blipg->mode == BLIP_MOTION_ACCELERATED) {
        if (FVectorsNear(g_2a2dd0, record->emitv.direction, 0.0001f) && record->emitv.field_0x08 == 0.0f
            && record->emitv.field_0x30 == 0.0f)
            isStraight = 1;
    }
    if (isStraight)
        blipg->mode = BLIP_MOTION_STRAIGHT;
    memset(&blipg->emitdv, 0, sizeof(EMITDV));
    if (blipg->mode == BLIP_MOTION_ACCELERATED)
        SetEmitdvEmitb__FP6EMITDVP5EMITB(&blipg->emitdv, record);
}
