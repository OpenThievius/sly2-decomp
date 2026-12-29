// SPDX-License-Identifier: GPL-3.0-or-later
#include "guardview.h"

void ClonePo(struct POVIEW *ppo, struct POVIEW *ppoSource);
void GoalStack_InitClone(struct GOALSTACK *stack, struct STEP *pstep);

void CloneStep(struct STEPVIEW *pstep, struct STEPVIEW *pstepSource) {
    ClonePo(pstep, pstepSource);
    GoalStack_InitClone(&pstep->goalstack, pstep);
}
