// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "murray.h"
#include "vu0inline.h"
extern "C" {
void SetMurrayState(MURRAY *, int);
struct LO;
s128 PosLoWorld(LO *plo);
void SetStepRadTargetDir(STEP *pstep, QW delta);
}
extern "C" void StartMurrayThrow(MURRAY *pmurray, LO *plo)
{
    SetMurrayState(pmurray, MURRAYS_ThrowAim);
    if (plo) {
        QW posTarget = PosLoWorld(plo);
        pmurray->posThrowTarget = posTarget;
        QW posSelf = PosLoWorld(pmurray);
        SetStepRadTargetDir(pmurray, VectorSub(posTarget, posSelf));
    }
}
