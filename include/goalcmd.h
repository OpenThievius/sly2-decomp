/* SPDX-License-Identifier: GPL-3.0-or-later */
/* NEWGOALCMD, a GOALCMD (goals.h) that starts from zero: what GoalBrain_Update and func_00174490 build on their stack before they hand it to
   GoalBrain_SetCommand. The name is ours. C++ only. */
#ifndef SLY2_GOALCMD_H
#define SLY2_GOALCMD_H
#include "sly2.h"
#include "goals.h"

struct NEWGOALCMD : GOALCMD {
    NEWGOALCMD() { memset(this, 0, sizeof(*this)); }
};
#endif
