// SPDX-License-Identifier: GPL-3.0-or-later
#include "act.h"
#include "vu0inline.h"
struct ACTADJ { ACT act; ACT *pactBase; QW offset; };
/* an adjusted act: the base act's goal position, moved by offset */
extern "C" void GetActadjPositionGoal(ACTADJ *pactadj, QW *ppos, QW *pvel)
{
    GetActPositionGoalVirtual(pactadj->pactBase, ppos, pvel);
    if (ppos != 0) {
        *ppos = VectorAdd(*ppos, pactadj->offset);
    }
}
