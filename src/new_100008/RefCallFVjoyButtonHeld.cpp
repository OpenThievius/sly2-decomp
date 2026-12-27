// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
struct JOY;
extern "C" s32 FVjoyButtonHeld(struct JOY *pjoy, u32 grfbtn);

extern "C" CRef RefCallFVjoyButtonHeld(JOY *pjoy, int count, CRef *args)
{
    int aotyp[1] = {5};
    int grfbtn;
    CRef ref = RefSetArgsFromSplice(1, args, aotyp, &grfbtn);
    ref.SetBool(FVjoyButtonHeld(pjoy, grfbtn) != 0);
    return ref;
}
