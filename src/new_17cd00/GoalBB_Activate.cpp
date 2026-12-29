// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "stepguard.h"
#include "goals.h"
extern "C" QW g_2a2dc0;
extern "C" void Goal_Activate(GOAL *pgoal);
extern "C" GOAL *PushStepGoal(STEP *, int);
extern "C" MATRIX4 *PmatLoWorld(LO *plo);
extern "C" MATRIX3Q BuildOrthonormalMatrixY__FP6VECTORT0P7MATRIX3(QW, QW);
extern "C" void GoalBB_Activate(GOAL *pgoal)
{
    Goal_Activate(pgoal);
    GOALANIM *panim = (GOALANIM *)PushStepGoal(GOAL_GUARD(pgoal), GOALCID_Anim);
    panim->sgs = 2;
    panim->Activate();
    STEPGUARD *pguard = GOAL_GUARD(pgoal);
    QW *path = (QW *)PmatLoWorld((LO *)GOAL_GUARD(pgoal)->ptargetPath);
    MATRIX3Q mat = BuildOrthonormalMatrixY__FP6VECTORT0P7MATRIX3(path[0], g_2a2dc0);
    pguard->matHeading.row[0] = mat.row[0];
    pguard->matHeading.row[1] = mat.row[1];
    pguard->matHeading.row[2] = mat.row[2];
}
