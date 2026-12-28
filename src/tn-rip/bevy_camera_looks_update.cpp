// SPDX-License-Identifier: GPL-3.0-or-later
#ifndef __mips__
#include <math.h> /* host: fabsf is a builtin of retail's compiler */
#endif
#include "sly2.h"
#include "clock.h"
#include "clq.h"
#include "cplcy.h"
#include "joy.h"
#include "jt.h"
#include "lookat.h"
#include "xf.h"
#include "ps2inline.h"
#include "vu0inline.h"
#include "vectorquad.h"
#include "cm.h"

extern "C" {
extern CLQ D_FLT_002BDA10;
extern LM D_FLT_002BDA20;
extern CLQ D_FLT_002BDA30;
extern LM D_FLT_002BDA40;
extern LM D_FLT_002BDA48;
extern LM D_FLT_002BDA50;
extern LM D_FLT_002BDA58;
extern float D_002BDA60;
extern float D_FLT_002BDA64;
void UpdateCplcy(struct CPLCY *pcplcy, struct CPDEFI *pcpdefi, struct JOY *pjoy);
void SetAct1Target(LOOKATGOAL *, QW);
}
extern "C" float GRandInRange(float, float);

static inline float GEvaluateClq(CLQ *pclq, float g)
{
    return pclq->g0 + g * (pclq->g1 + g * pclq->g2);
}

static inline float GLimitLm(LM *plm, float g)
{
    float gMin = plm->gMin;
    float gMax = plm->gMax;
    if (g < gMin)
        return gMin;
    if (gMax < g)
        return gMax;
    return g;
}

static inline float GRandInLm(LM *plm)
{
    return GRandInRange(plm->gMin, plm->gMax);
}

/* The close look: the right stick aims the look-at; with the stick at rest its target springs toward a random point while the focus is
   in attach mode 9, and stays at the origin otherwise. */
extern "C" void bevy_camera_looks_update(CPCLOSE *pcpclose, CPDEFI *pcpdefi, JOY *pjoy)
{
    UpdateCplcy(pcpclose, pcpdefi, pjoy);
    VECTORQUAD stored;
    QW pos;
    QW velocity;
    QW accel;
    if (pjoy->uStickRight > 0.0f) {
        float signPan = pjoy->xStickRight > 0.0f ? -1.0f : 1.0f;
        float signTilt = pjoy->yStickRight > 0.0f ? 1.0f : -1.0f;
        float pan = signPan * GLimitLm(&D_FLT_002BDA20, GEvaluateClq(&D_FLT_002BDA10, fabsf(pjoy->xStickRight)));
        float tilt = signTilt * GLimitLm(&D_FLT_002BDA40, GEvaluateClq(&D_FLT_002BDA30, fabsf(pjoy->yStickRight)));
        velocity = VectorZero();
        stored.q = VectorFromFloats3(0.0f, tilt, pan);
        pos = stored.q;
    } else if (((JT *)pcpclose->active)->field_0x4CC != 9) {
        velocity = accel = pos = VectorZero(); // steered: the dead accel copy keeps cse2 from swapping pos and velocity; honest best 2
    } else {
        if (pcpclose->tJiggle < g_2dded0.t) {
            float y = GRandInLm(&D_FLT_002BDA48);
            float z = GRandInLm(&D_FLT_002BDA50);
            VECTOR *pposJiggle = (VECTOR *)&pcpclose->posJiggle;
            pposJiggle->x = 0.0f;
            pposJiggle->y = y;
            pposJiggle->z = z;
            float t = g_2dded0.t;
            pcpclose->tJiggle = t + GRandInLm(&D_FLT_002BDA58);
        }
        LOOKATGOAL *plookat = (LOOKATGOAL *)pcpclose->lookat;
        stored.q = VectorFromMemory(D_002BDA60);
        QW stiffness = stored.q;
        QW dpos = VectorSub(pcpclose->posJiggle, plookat->posTarget);
        stored.q = VectorFromFloat(-D_FLT_002BDA64);
        accel = BlendX(stiffness, dpos, stored.q, pcpclose->velLook);
        stored.q = VectorFromFloat(g_2dded0.dt);
        velocity = ScaleAddX(pcpclose->velLook, accel, stored.q);
        QW posTarget = plookat->posTarget;
        stored.q = VectorFromFloat(g_2dded0.dt * 0.5f);
        pos = ScaleAddTwoX(posTarget, pcpclose->velLook, stored.q, velocity, stored.q);
    }
    SetAct1Target((LOOKATGOAL *)pcpclose->lookat, pos);
    pcpclose->velLook = velocity;
    SetCmPosMat(&g_cm, &((XF *)pcpclose->xf)->matWorld);
}
