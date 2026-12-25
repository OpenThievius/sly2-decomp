// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "ps2inline.h"
#include "vu0inline.h"
#include "dancer.h"
#include "rhythm.h"
/* RHYTHM::mode */
#define RHYTHM_IDLE 0
#define RHYTHM_DEMONSTRATING 1
#define RHYTHM_JUDGING 2
#define XF_KIND_IDLE 1

union VU_SCALE { QW q; VECTOR v; };
extern "C" {
extern RHYTHM *B_002DE570;
void UpdateStep(DANCER *, float);
int FAsegaGone(ASEGA *);
void SetXfKind(SO *, XF *, int);
void PlayDancerAnim(DANCER *, void *, int);
void PlayDancerMove(DANCER *, int, int, int);
void JudgeRhythmPress(RHYTHM *, DANCER *);
QW func_00204E38(DANCER *, ASEGA *, float);
}
/* Goes back to the idle animation when the current one is gone; dances freely while no game runs, and has the presses judged while one does.
   The animation's motion becomes the velocity it aims for. */
void UpdateDancer(DANCER *dancer, float dt)
{
    UpdateStep(dancer, dt);
    ASEGA *current = dancer->pasega;
    if (current == 0 || FAsegaGone(current)) {
        SetXfKind(dancer, dancer->pxfLinear, XF_KIND_IDLE);
        SetXfKind(dancer, dancer->pxfAngular, XF_KIND_IDLE);
        dancer->fMove = 0;
        PlayDancerAnim(dancer, dancer->pasegIdle, 8);
    }
    int mode = RHYTHM_IDLE;
    if (B_002DE570)
        mode = B_002DE570->mode;
    switch (mode) {
    case RHYTHM_IDLE:
        if (dancer->fMove == 0)
            PlayDancerMove(dancer, -1, -1, 0);
        break;
    case RHYTHM_JUDGING:
        JudgeRhythmPress(B_002DE570, dancer);
        break;
    }
    ASEGA *animation = dancer->pasega;
    if (animation) {
        QW velocity = func_00204E38(dancer, animation, animation->tLocal);
        VU_SCALE scale;
        scale.q = VectorFromFloat(-1.0f);
        dancer->velGoal = VectorScaleX(velocity, scale.q);
    }
}
