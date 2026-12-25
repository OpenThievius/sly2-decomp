// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "blip.h"
#include "clock.h"
#include "dl.h"
#include "dmachans.h"
#include "ps2inline.h"
#include "vu0inline.h"

#define FLOAT_MAX 3.402823466e+38f
/* the arrays of a particle bank in a scratchpad buffer */
#define SCRATCHPAD_POSITIONS 0
#define SCRATCHPAD_VELOCITIES 1
#define SCRATCHPAD_ROWS 2

/* one of the two scratchpad buffers: the arrays loaded into it */
struct SPRBUFENTRY { int cb; unsigned pvSpr; };
struct SPRBUF { unsigned pdmatag; unsigned pvSpr; SPRBUFENTRY aentry[8]; int centry; int sprbs; };
extern "C" {
extern SPRBUF B_003DD2C0[2];
extern int g_2c3c5c; /* the buffer that is being worked on */
MATRIX4 CalculateEmitdvMatrix(EMITDV *step);
void FlushCache(int);
void LoadSprBuf__Fie(int cb, ...);
void SaveSprBuf__FPve(void *pvDest, ...);
void func_00201998(void);
int func_002417F0(DMACHANNEL *, int, int); /* returns whether the channel is busy, which nobody here reads; two arguments used (src/sdk/fun_002417f0.cpp) */
/* retail's VU_FLOAT, one quadword passed by value: a VectorHolder has the same layout. The three pointers are the blip's arrays in the scratchpad */
int CblipeProjectBlipTransformAccel__FP7MATRIX4G8VU_FLOATP5BLIPPP5BLIPVP5BLIPXi6BLIPOKP6VECTORT7(
    MATRIX4 *velocityStep, VectorHolder stepSeconds, unsigned positions, unsigned velocities, unsigned rows, int count, int spriteKind, VECTOR *boundsMin, VECTOR *boundsMax);
}
void RemoveBlip(BLIP *blip);

/* the scratchpad address of an array of the buffer that is being worked on */
static inline unsigned PvSprActive(int index)
{
    return B_003DD2C0[g_2c3c5c].aentry[index].pvSpr;
}

/* the last frame's length of a clock */
// steer-ok: retail computes the address of g_2dded0.dt at the use, as CalculateEmitdvMatrix does (14 words differ with g_2dded0.dt written directly)
static inline const f32 &StepSeconds(const CLOCK *clock)
{
    return clock->dt;
}

/* starts the transfer of a blip's three arrays into the other scratchpad buffer */
static inline void LoadBlipBuffer(BLIP *blip, BLIPBUF *bank)
{
    int size = blip->cblipe * sizeof(VECTOR);
    LoadSprBuf__Fie(size, bank->pos, size, bank->vel, size, bank->row, 0, 0);
}

/* Moves every particle of an accelerated system one step with the vector unit, a chunk at a time through the scratchpad: while one chunk is
   worked on, the next one is loaded. Then takes the sphere around them all; a system with none left is removed. */
extern "C" void ProjectBlipgTransformAccel__FP5BLIPGf(BLIPG *blipg, float dt)
{
    VECTOR boundsMin = {FLOAT_MAX, FLOAT_MAX, FLOAT_MAX};
    VECTOR boundsMax = {-FLOAT_MAX, -FLOAT_MAX, -FLOAT_MAX};
    MATRIX4 velocityStep;
    velocityStep = CalculateEmitdvMatrix(&blipg->emitdv);
    {
        DLI iterator;
        PushDli(&iterator, &blipg->dlBlips);
        BLIP *blip = (BLIP *)PvStep(&iterator);
        BLIPBUF *bank = &blip->buffers[blip->iblipfLatest];
        FlushCache(0);
        LoadBlipBuffer(blip, bank);
        while (blip != 0) {
            func_00201998();
            BLIP *nextBlip = (BLIP *)PvStep(&iterator);
            if (nextBlip != 0)
                LoadBlipBuffer(nextBlip, &nextBlip->buffers[nextBlip->iblipfLatest]);
            int expired = CblipeProjectBlipTransformAccel__FP7MATRIX4G8VU_FLOATP5BLIPPP5BLIPVP5BLIPXi6BLIPOKP6VECTORT7(
                &velocityStep, VectorHolderLoadWord((const u32 *)&StepSeconds(&g_2dded0)), PvSprActive(SCRATCHPAD_POSITIONS),
                PvSprActive(SCRATCHPAD_VELOCITIES), PvSprActive(SCRATCHPAD_ROWS), blip->cblipe, blipg->blipok, &boundsMin, &boundsMax);
            int nextBankIndex = (blip->iblipfLatest + 1) & 1;
            BLIPBUF *nextBank = &blip->buffers[nextBankIndex];
            SaveSprBuf__FPve(nextBank->pos, nextBank->vel, nextBank->row, 0);
            blip->cblipe -= expired;
            blipg->cblipe -= expired;
            if (blip->cblipe <= 0)
                RemoveBlip(blip);
            else
                blip->iblipfLatest = nextBankIndex;
            blip = nextBlip;
        }
        func_002417F0(g_2de59c, 0, 0);
        if (blipg->cblipe <= 0) {
            blipg->Remove();
        } else {
            QW posMaxFinal = *(QW *)&boundsMax;
            VectorHolder half = VectorHolderFromFloat(0.5f);
            QW posCenter = BlendX(half.m_q, *(QW *)&boundsMin, half.m_q, posMaxFinal);
            blipg->center = posCenter;
            blipg->radius = LaneX(SqrtX(SquaredLength(VectorSub(posCenter, posMaxFinal)))) + blipg->radiusBase;
        }
        PopDli(&iterator);
    }
}
