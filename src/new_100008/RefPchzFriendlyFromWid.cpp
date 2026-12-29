// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "cref.h"
#include "guard.h"
#include "refsplice.h"

extern "C" int NGetSensorLoState(SENSOR *sensor, LO *object);

extern "C" CRef RefPchzFriendlyFromWid(SENSOR *object, int count, CRef *args)
{
    int aotyp[1] = {0x2002};
    LO *wid;
    CRef ref = RefSetArgsFromSplice(1, args, aotyp, &wid);
    ref.SetS32(NGetSensorLoState(object, wid));
    return ref;
}
