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
MATRIX4 BuildVelocityStepMatrix(EMITDV *step);
void FlushCache(int);
void LoadSprBuf__Fie(int cb, ...);
void SaveSprBuf__FPve(void *pvDest, ...);
void SwapSprBuf(void);
int func_002417F0(DMACHANNEL *, int, int); /* returns whether the channel is busy */
/* the three addresses are the chunk's arrays in the scratchpad */
int FilterParticleVerticesVu0(MATRIX4 *velocityStep, QW stepSeconds, VECTOR *positions, VECTOR *velocities, BLIPROW *rows, int count,
                              int spriteKind, QW *boundsMin, QW *boundsMax);
}
void RemoveBlip(BLIP *blip);

/* the scratchpad address of an array of the buffer that is being worked on */
static inline unsigned PvSprActive(int index)
{
    return B_003DD2C0[g_2c3c5c].aentry[index].pvSpr;
}

/* the last frame's length of a clock */
// steer-ok: retail computes the address of g_2dded0.dt at the use, as BuildVelocityStepMatrix does (14 words differ with g_2dded0.dt written directly)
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
extern "C" void StepMovingParticles(BLIPG *blipg, float dt)
{
    VECTOR boundsMin = {FLOAT_MAX, FLOAT_MAX, FLOAT_MAX};
    VECTOR boundsMax = {-FLOAT_MAX, -FLOAT_MAX, -FLOAT_MAX};
    MATRIX4 velocityStep;
    velocityStep = BuildVelocityStepMatrix(&blipg->emitdv);
    {
        DLI iterator;
        PushDli(&iterator, &blipg->dlBlips);
        BLIP *blip = (BLIP *)PvStep(&iterator);
        BLIPBUF *bank = &blip->buffers[blip->iblipfLatest];
        FlushCache(0);
        LoadBlipBuffer(blip, bank);
        while (blip != 0) {
            SwapSprBuf();
            BLIP *nextBlip = (BLIP *)PvStep(&iterator);
            if (nextBlip != 0)
                LoadBlipBuffer(nextBlip, &nextBlip->buffers[nextBlip->iblipfLatest]);
            int expired = FilterParticleVerticesVu0(
                &velocityStep, VectorHolderLoadWord((const u32 *)&StepSeconds(&g_2dded0)).m_q, (VECTOR *)PvSprActive(SCRATCHPAD_POSITIONS),
                (VECTOR *)PvSprActive(SCRATCHPAD_VELOCITIES), (BLIPROW *)PvSprActive(SCRATCHPAD_ROWS), blip->cblipe, blipg->blipok,
                (QW *)&boundsMin, (QW *)&boundsMax);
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
            QW maximum = *(QW *)&boundsMax;
            VectorHolder half = VectorHolderFromFloat(0.5f);
            QW center = BlendX(half.m_q, *(QW *)&boundsMin, half.m_q, maximum);
            blipg->center = center;
            blipg->radius = LaneX(SqrtX(SquaredLength(VectorSub(center, maximum)))) + blipg->radiusBase;
        }
        PopDli(&iterator);
    }
}
