/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "goalpatrol.h"

struct LO *GoalPatrol_PloCurrentNode(struct GOALPATROL *pgoal) {
    return pgoal->ppath->anode[pgoal->inodeCur].plo;
}
