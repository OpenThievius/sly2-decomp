// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "murray.h"
extern "C" int func_00144388(JT *pjt, JT *target);
extern "C" int FSoDescendsFrom(SO *pso, SO *psoTarget);
extern "C" int IMax(int, int);
struct CARRYTHROW;
extern "C" int func_00220498(CARRYTHROW *pcarry, JT *pjtTarget, int value);
extern "C" int NMurrayIgnoreIntersection(MURRAY *pmurray, SO *pso)
{
    int level = func_00144388((JT *)pmurray, (JT *)pso);
    if (pmurray->psoDropped != 0 && FSoDescendsFrom(pso, pmurray->psoDropped) != 0) {
        level = IMax(level, 3);
    } else if (pmurray->state == MURRAYS_CarryThrow) {
        level = func_00220498((CARRYTHROW *)pmurray->PvCarry(), (JT *)pso, level);
    }
    return level;
}
