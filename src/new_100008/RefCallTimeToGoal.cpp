// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "cref.h"
#include "refsplice.h"

struct SMA;
extern "C" float DtSmaReachState(SMA *, int);

extern "C" CRef RefCallTimeToGoal(SMA *object, int count, CRef *args)
{
    int aotyp[1] = {6};
    int oid;
    CRef result = RefSetArgsFromSplice(1, args, aotyp, &oid);
    result.SetF32(DtSmaReachState(object, oid));
    return result;
}
