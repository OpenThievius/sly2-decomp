// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "sly.h"
#include "joy.h"
#include "vectorquad.h"
extern "C" void ChooseJtAttackTarget__FP2JTiP6VECTORffPP6TARGETT2(JT *, float, int, void *, float, float, TARGET **, QW *);
extern "C" void SetStepRadTarget(JT *, float);
extern "C" void FixStepAngularVelocity__FP4STEP(JT *);
extern "C" float atan2f(float, float);
extern char D_002BF4D0[];

// The cane rush: the attack search takes the direction of the held stick (else the heading) as its heading.
extern "C" void ChooseJtRushTarget__FP2JT(SLY *pjt)
{
    struct { VECTORQUAD dir; TARGET *ptarget; } found;
    JOY *pjoy = pjt->pjoy;
    float rushAngle;
    if (pjoy != 0 && pjoy->uStick > 0.5f) {
        rushAngle = pjoy->radStick;
    } else {
        rushAngle = pjt->radHeading;
    }
    ChooseJtAttackTarget__FP2JTiP6VECTORffPP6TARGETT2(pjt, rushAngle, 8, D_002BF4D0, 0.25f, 1.0f, &found.ptarget, &found.dir.q);
    pjt->ptarget = found.ptarget;
    if (found.ptarget != 0) {
        rushAngle = atan2f(found.dir.v.y, found.dir.v.x);
    }
    SetStepRadTarget(pjt, rushAngle);
    FixStepAngularVelocity__FP4STEP(pjt);
}
