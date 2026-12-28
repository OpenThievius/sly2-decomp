// SPDX-License-Identifier: GPL-3.0-or-later
#include "hbsk.h"
#include "clq.h"
#include "sly2.h"
#include "rows3.h"

extern "C" {
void AccelSoTowardMatSpring__FP2SOP7MATRIX3P3CLQP6VECTORT2f(SO *pso, ROWS3 *target, CLQ *pclqAngular, QW vTarget, CLQ *pclqLinear);
struct SO;
void AddSoGravityAcceleration(SO *pso);
struct LO;
MATRIX4 *PmatLoWorld(LO *plo);
void TiltMatUpright__FP7MATRIX3N20(void *, void *, ROWS3 *);
extern CLQ D_002BE8D0;
extern CLQ D_002BE8E0;
extern QW g_2a2dd0;
void PresetHbskAccel__FP4HBSKf(HBSK *phbsk) {
    ROWS3 matrix;
    AddSoGravityAcceleration(phbsk);
    if ((phbsk->fLocked != 0) && (phbsk->hbsks == 0)) {
        TiltMatUpright__FP7MATRIX3N20(PmatLoWorld(phbsk), 0, &matrix);
        AccelSoTowardMatSpring__FP2SOP7MATRIX3P3CLQP6VECTORT2f(phbsk, &matrix, &D_002BE8D0, g_2a2dd0, &D_002BE8E0);
    }
}
}
