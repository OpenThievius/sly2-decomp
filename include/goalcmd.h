/* SPDX-License-Identifier: GPL-3.0-or-later */
/* NEWGOALCMD, a GOALCMD (goals.h) that starts from zero: what GoalBrain_Update and PactorSpawnAt build on their stack before they hand it to
   GoalBrain_SetCommand. The name is ours. C++ only. */
#ifndef SLY2_GOALCMD_H
#define SLY2_GOALCMD_H
#include "sly2.h"
#include "goals.h"

struct NEWGOALCMD : GOALCMD {
    NEWGOALCMD() { memset(this, 0, sizeof(*this)); }
};

#ifdef __cplusplus
/* Functions that several sources call. */
struct GOALCMD;

extern "C" {
int GoalBrain_FCmdEqual(GOALCMD *a, GOALCMD *b);
}
#endif

#endif
