// SPDX-License-Identifier: GPL-3.0-or-later
#include "vu0inline.h"
extern "C" QW PosLoWorld(void *);
extern "C" void SetStepRadTargetDir(void *, QW);
extern "C" void func_002046F0(void *pstep, void *plo)
{
    QW target = PosLoWorld(plo);
    SetStepRadTargetDir(pstep, VectorSub(target, PosLoWorld(pstep)));
}
