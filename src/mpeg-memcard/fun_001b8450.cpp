// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "murray.h"
extern "C" int func_00144388(void *, void *);
extern "C" int FSoDescendsFrom(void *, SO *);
extern "C" int IMax(int, int);
extern "C" int func_00220498(void *, void *, int);
extern "C" int func_001B8450(MURRAY *pmurray, void *pso)
{
    int level = func_00144388(pmurray, pso);
    if (pmurray->psoDropped != 0 && FSoDescendsFrom(pso, pmurray->psoDropped) != 0) {
        level = IMax(level, 3);
    } else if (pmurray->state == MURRAYS_CarryThrow) {
        level = func_00220498(pmurray->PvCarry(), pso, level);
    }
    return level;
}
