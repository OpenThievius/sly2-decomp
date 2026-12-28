// SPDX-License-Identifier: GPL-3.0-or-later
#include "vu0inline.h"
#include "new_204250_api.h"
struct LO;
extern "C" s128 PosLoWorld(LO *plo);
extern "C" void TurnStepToLo(void *pstep, void *plo)
{
    QW target = PosLoWorld((LO *)plo);
    SetStepRadTargetDir(pstep, VectorSub(target, PosLoWorld((LO *)pstep)));
}
