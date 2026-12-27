// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
struct JSG;
extern "C" int FSggHasAlarm(JSG *, int alarm);

extern "C" CRef RefCallFSeqSignal(JSG *jsg, int count, CRef *args)
{
    int aotyp[1] = {6};
    int alarm;
    CRef ref = RefSetArgsFromSplice(1, args, aotyp, &alarm);
    ref.SetBool(FSggHasAlarm(jsg, alarm) != 0);
    return ref;
}

