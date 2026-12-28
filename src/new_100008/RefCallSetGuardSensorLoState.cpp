// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "cref.h"
#include "stepguard.h"
#include "refsplice.h"
struct LO;
extern "C" const ARGTYPES<2> RO_002A3B80;
extern "C" void SetSensorLoState(SENSOR *, LO *plo, int state);

extern "C" CRef RefCallSetGuardSensorLoState(STEPGUARD *guard, int count, CRef *args)
{
    ARGTYPES<2> aotyp = RO_002A3B80;
    LO *plo;
    int state;
    RefSetArgsFromSplice(2, args, &aotyp, &plo, &state);
    CRef ref;
    ref.SetTag(TAGK_Void);
    SetSensorLoState(guard->psensor, plo, state);
    return ref;
}
