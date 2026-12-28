// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "ps2inline.h"
#include "vu0inline.h"
#include "dancer.h"
#include "rhythm.h"
#include "vectorquad.h"
#define XF_KIND_IDLE 1

extern "C" void SetXfKind(SO *pso, XF *pxf, int kind);
extern "C" {
extern RHYTHM *g_prhythm;
void UpdateStep(STEP *pstep);
s32 FAsegaGone(ASEGA *asega);
void PlayDancerAnim(DANCER *dancer, void *animation, unsigned flags);
void PlayDancerMove(DANCER *, int, int, int);
void JudgeRhythmPress(RHYTHM *, DANCER *);
QW VelLoFromAsega(float t, DANCER *plo, ASEGA *asega);
}
/* Goes back to the idle animation when the current one is gone; dances freely while no game runs, and has the presses judged while one does.
   The animation's motion becomes the velocity it aims for. */
extern "C" void UpdateDancer(DANCER *dancer, float dt)
{
    UpdateStep(dancer);
    ASEGA *current = dancer->pasega;
    if (current == 0 || FAsegaGone(current)) {
        SetXfKind(dancer, dancer->pxfLinear, XF_KIND_IDLE);
        SetXfKind(dancer, dancer->pxfAngular, XF_KIND_IDLE);
        dancer->fMove = 0;
        PlayDancerAnim(dancer, dancer->pasegIdle, 8);
    }
    int mode = RHYTHM_IDLE;
    if (g_prhythm)
        mode = g_prhythm->mode;
    switch (mode) {
    case RHYTHM_IDLE:
        if (dancer->fMove == 0)
            PlayDancerMove(dancer, -1, -1, 0);
        break;
    case RHYTHM_JUDGING:
        JudgeRhythmPress(g_prhythm, dancer);
        break;
    }
    ASEGA *animation = dancer->pasega;
    if (animation) {
        QW velocity = VelLoFromAsega(animation->tLocal, dancer, animation);
        VECTORQUAD scale;
        scale.q = VectorFromFloat(-1.0f);
        dancer->velGoal = VectorScaleX(velocity, scale.q);
    }
}
