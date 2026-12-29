// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "cref.h"
#include "refsplice.h"

struct BASIC;
extern "C" const ARGTYPES<3> RO_002A3EC0;
struct JT;
extern "C" void SetJtLookLimits(JT *pjt, LM *plmPan, LM *plmTilt, LM *plmRoll);

extern "C" CRef RefSetJtLookLimits(BASIC *object, int count, CRef *args)
{
    ARGTYPES<3> aotyp = RO_002A3EC0;
    VECTOR plmPan, plmTilt, plmRoll;
    RefSetArgsFromSplice(3, args, &aotyp, &plmPan, &plmTilt, &plmRoll);
    CRef ref;
    ref.SetTag(TAGK_Void);
    SetJtLookLimits((JT *)object, (LM *)&plmPan, (LM *)&plmTilt, (LM *)&plmRoll);
    return ref;
}
