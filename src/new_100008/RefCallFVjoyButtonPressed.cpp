// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
struct JOY;
extern "C" int FVjoyButtonPressed(JOY *, int grfbtn);

extern "C" CRef RefCallFVjoyButtonPressed(JOY *pjoy, int count, CRef *args)
{
    int aotyp[1] = {5};
    int grfbtn;
    CRef ref = RefSetArgsFromSplice(1, args, aotyp, &grfbtn);
    ref.SetBool(FVjoyButtonPressed(pjoy, grfbtn) != 0);
    return ref;
}

