// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "blip.h"
#include "clock.h"
#include "dl.h"
#include "dmachans.h"
#include "ps2inline.h"
#include "vu0inline.h"

struct SPRBUFENTRY { int cb; unsigned pvSpr; };
struct SPRBUF { unsigned pdmatag; unsigned pvSpr; SPRBUFENTRY aentry[8]; int centry; int sprbs; };
extern "C" {
extern SPRBUF B_003DD2C0[2];
extern int g_2c3c5c;
MATRIX4 CalculateEmitdvMatrix(EMITDV *pemitdv);
void FlushCache(int);
void LoadSprBuf__Fie(int cb, ...);
void SaveSprBuf__FPve(void *pvDest, ...);
void func_00201998(void);
int func_002417F0(DMACHANNEL *, int, int); /* returns whether the channel is busy, which nobody here reads; two arguments used (src/sdk/fun_002417f0.cpp) */
/* retail's VU_FLOAT, one quadword passed by value: a VectorHolder has the same layout. The three pointers are the blip's arrays in the scratchpad */
int CblipeProjectBlipTransformAccel__FP7MATRIX4G8VU_FLOATP5BLIPPP5BLIPVP5BLIPXi6BLIPOKP6VECTORT7(
    MATRIX4 *pmatDv, VectorHolder dt, unsigned ppos, unsigned pvel, unsigned prow, int cblipe, int blipok, VECTOR *pposMin, VECTOR *pposMax);
}
void RemoveBlip(BLIP *pblip);

/* the scratchpad address of an array of the buffer that is being worked on */
static inline unsigned PvSprActive(int ientry)
{
    return B_003DD2C0[g_2c3c5c].aentry[ientry].pvSpr;
}

/* the last frame's length of a clock */
// steer-ok: retail computes the address of g_2dded0.dt at the use, as CalculateEmitdvMatrix does (14 words differ with g_2dded0.dt written directly)
static inline const f32 &StepSeconds(const CLOCK *pclock)
{
    return pclock->dt;
}

/* starts the transfer of a blip's three arrays into the other scratchpad buffer */
static inline void LoadBlipBuffer(BLIP *pblip, BLIPBUF *pbuf)
{
    int cb = pblip->cblipe * sizeof(VECTOR);
    LoadSprBuf__Fie(cb, pbuf->pos, cb, pbuf->vel, cb, pbuf->row, 0, 0);
}

extern "C" void ProjectBlipgTransformAccel__FP5BLIPGf(BLIPG *pblipg, float dt)
{
    VECTOR posMin = {3.402823466e+38f, 3.402823466e+38f, 3.402823466e+38f};
    VECTOR posMax = {-3.402823466e+38f, -3.402823466e+38f, -3.402823466e+38f};
    MATRIX4 matDv;
    matDv = CalculateEmitdvMatrix(&pblipg->emitdv);
    {
        DLI dli;
        PushDli(&dli, &pblipg->dlBlips);
        BLIP *pblip = (BLIP *)PvStep(&dli);
        BLIPBUF *pbuf = &pblip->buffers[pblip->iblipfLatest];
        FlushCache(0);
        LoadBlipBuffer(pblip, pbuf);
        while (pblip != 0) {
            func_00201998();
            BLIP *pblipNext = (BLIP *)PvStep(&dli);
            if (pblipNext != 0)
                LoadBlipBuffer(pblipNext, &pblipNext->buffers[pblipNext->iblipfLatest]);
            int cblipeDead = CblipeProjectBlipTransformAccel__FP7MATRIX4G8VU_FLOATP5BLIPPP5BLIPVP5BLIPXi6BLIPOKP6VECTORT7(
                &matDv, VectorHolderLoadWord((const u32 *)&StepSeconds(&g_2dded0)), PvSprActive(0),
                PvSprActive(1), PvSprActive(2), pblip->cblipe, pblipg->blipok, &posMin, &posMax);
            int iblipfNext = (pblip->iblipfLatest + 1) & 1;
            BLIPBUF *pbufNext = &pblip->buffers[iblipfNext];
            SaveSprBuf__FPve(pbufNext->pos, pbufNext->vel, pbufNext->row, 0);
            pblip->cblipe -= cblipeDead;
            pblipg->cblipe -= cblipeDead;
            if (pblip->cblipe <= 0)
                RemoveBlip(pblip);
            else
                pblip->iblipfLatest = iblipfNext;
            pblip = pblipNext;
        }
        func_002417F0(g_2de59c, 0, 0);
        if (pblipg->cblipe <= 0) {
            pblipg->Remove();
        } else {
            QW posMaxFinal = *(QW *)&posMax;
            VectorHolder half = VectorHolderFromFloat(0.5f);
            QW posCenter = BlendX(half.m_q, *(QW *)&posMin, half.m_q, posMaxFinal);
            pblipg->center = posCenter;
            pblipg->radius = LaneX(SqrtX(SquaredLength(VectorSub(posCenter, posMaxFinal)))) + pblipg->radiusBase;
        }
        PopDli(&dli);
    }
}
