// SPDX-License-Identifier: GPL-3.0-or-later
#include "pzo_hide.h"

extern "C" int FAddRsmg__FP4RSMGiPii3OIDN24(void *, RSMG *, int, int *, int, int, int, int);
extern SW g_sw;

extern "C" void Grab_FAddRsmg(GRAB *grab, int fOnTrigger, int oidRoot, int oidSM, int oidGoal)
{
    FAddRsmg__FP4RSMGiPii3OIDN24(&g_sw, grab->arsmg, 4, &grab->crsmg, fOnTrigger, oidRoot, oidSM, oidGoal);
}
