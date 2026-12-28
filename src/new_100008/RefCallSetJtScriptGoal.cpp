// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "cref.h"
#include "refsplice.h"

struct BASIC;
extern "C" const ARGTYPES<2> RO_002A3B78;
struct STEP;
extern "C" void SetStepPartnerFollow(STEP *self, int ploLeader, QW offset);

extern "C" CRef RefCallSetJtScriptGoal(BASIC *object, int count, CRef *args)
{
    ARGTYPES<2> aotyp = RO_002A3B78;
    int ploLeader;
    VECTOR offset;
    RefSetArgsFromSplice(2, args, &aotyp, &ploLeader, &offset);
    CRef ref;
    ref.SetTag(TAGK_Void);
    SetStepPartnerFollow((STEP *)object, ploLeader, *(QW *)&offset);
    return ref;
}
