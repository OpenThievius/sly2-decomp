// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "blip.h"
#include "clock.h"
#include "ps2inline.h"
#include "vu0inline.h"

#define FLOAT_MAX 3.402823466e+38f
#define BLIP_KIND_SPINNING 2

/* BLIPG::mode: how its particles move */
#define BLIP_MOTION_ACCELERATED 0 /* by the velocity step matrix */
#define BLIP_MOTION_STRAIGHT 1    /* at a constant velocity */
#define BLIP_MOTION_CURVE 2       /* along a curve to an end of their own */

extern s32 D_002BC9C0; /* set: accelerated systems move here and not with the vector unit */

void RemoveBlip(BLIP *blip);
extern "C" {
float RadNormalize__Ff(float angle);
void StepMovingParticles(BLIPG *blipg, float dt);
MATRIX4 BuildVelocityStepMatrix(EMITDV *);
void EvaluateBezierPos__FfffP6VECTORN63(float, float, float, QW, QW, QW, QW, QW *, QW *, QW *);
}

static inline float Min(float a, float b)
{
    return a <? b;
}

/* a vector as a point transformed by a matrix (rotation rows, then the translation row) */
static inline QW TransformPointByMatrix(QW vector, const MATRIX4 &matrix)
{
    return TransformPoint(vector, matrix.row[0], matrix.row[1], matrix.row[2], matrix.row[3]);
}

/* Moves every particle of the group by one frame from its blip's current buffer into the other one, drops the expired ones and
   recomputes the group's bounding sphere. */
void ProjectBlipgTransform(BLIPG *blipg, float dt, int)
{
    MATRIX4 velocityStep;
    if (blipg->mode == BLIP_MOTION_ACCELERATED) {
        if (D_002BC9C0 == 0) {
            StepMovingParticles(blipg, dt);
            return;
        }
        velocityStep = BuildVelocityStepMatrix(&blipg->emitdv);
    }
    VECTOR boundsMin = {FLOAT_MAX, FLOAT_MAX, FLOAT_MAX};
    VECTOR boundsMax = {-FLOAT_MAX, -FLOAT_MAX, -FLOAT_MAX};
    DLI iterator;
    PushDli(&iterator, &blipg->dlBlips);
    BLIP *blip;
    for (blip = (BLIP *)PvStep(&iterator); blip != 0; blip = (BLIP *)PvStep(&iterator)) {
        int keptIndex = 0;
        int expired = 0;
        BLIPBUF *bank = &blip->buffers[blip->iblipfLatest];
        int nextBankIndex = (blip->iblipfLatest + 1) & 1;
        BLIPBUF *nextBank = &blip->buffers[nextBankIndex];
        for (int index = 0; index < blip->cblipe; index++) {
            VECTOR *oldPos = &bank->pos[index];
            VECTOR *velocity = &bank->vel[index];
            BLIPROW *row = &bank->row[index];
            VECTOR *nextPos = &nextBank->pos[keptIndex];
            VECTOR *nextVelocity = &nextBank->vel[keptIndex];
            BLIPROW *nextRow = &nextBank->row[keptIndex];
            if (g_2dded0.t >= velocity->w) {
                expired++;
                continue;
            }
            switch (blipg->mode) {
            case BLIP_MOTION_ACCELERATED: {
                QW vel = TransformPointByMatrix(*(QW *)velocity, velocityStep);
                *(QW *)nextVelocity = vel;
                QW pos = *(QW *)oldPos;
                *(QW *)nextPos = ScaleAddX(pos, vel, VectorHolderFromMemory(g_2dded0.dt).m_q);
                break;
            }
            case BLIP_MOTION_STRAIGHT: {
                QW vel = *(QW *)velocity;
                *(QW *)nextVelocity = vel;
                QW pos = *(QW *)oldPos;
                *(QW *)nextPos = ScaleAddX(pos, vel, VectorHolderFromMemory(g_2dded0.dt).m_q);
                break;
            }
            case BLIP_MOTION_CURVE: {
                float timeLeft = velocity->w - g_2dded0.t;
                EvaluateBezierPos__FfffP6VECTORN63(timeLeft, Min(timeLeft, g_2dded0.dt), 1.0f, *(QW *)oldPos, *(QW *)velocity,
                                                   *(QW *)&((BLIPSPR *)blip->psp)[index].vel, *(QW *)&((BLIPSPR *)blip->psp)[index].pos, (QW *)nextPos, (QW *)nextVelocity, 0);
                if (keptIndex != index)
                    ((BLIPSPR *)blip->psp)[keptIndex] = ((BLIPSPR *)blip->psp)[index];
                break;
            }
            }
            nextPos->w = oldPos->w;
            nextVelocity->w = velocity->w;
            *nextRow = *row;
            if (blipg->blipok == BLIP_KIND_SPINNING)
                nextRow->spin = RadNormalize__Ff(row->spin + row->angle * g_2dded0.dt);
            *(QW *)&boundsMin = VectorMiniXyz(*(QW *)&boundsMin, *(QW *)nextPos);
            *(QW *)&boundsMax = VectorMaxXyz(*(QW *)&boundsMax, *(QW *)nextPos);
            keptIndex++;
        }
        blip->cblipe -= expired;
        blipg->cblipe -= expired;
        if (blip->cblipe <= 0)
            RemoveBlip(blip);
        else
            blip->iblipfLatest = nextBankIndex;
    }
    if (blipg->cblipe <= 0) {
        blipg->Remove();
    } else {
        QW maximum = *(QW *)&boundsMax;
        VectorHolder half = VectorHolderFromFloat(0.5f);
        QW center = BlendX(half.m_q, *(QW *)&boundsMin, half.m_q, maximum);
        blipg->center = center;
        blipg->radius = LaneX(SqrtX(SquaredLength(VectorSub(center, maximum)))) + blipg->radiusBase;
    }
    PopDli(&iterator);
}
