// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "cref.h"
#include "refsplice.h"

struct BASIC;
extern "C" void SetJtRideOffset(struct SLY *self, s128 offset);

extern "C" CRef RefSetJtRideOffset(BASIC *object, int count, CRef *args)
{
    int aotyp[1] = {2};
    VECTOR offset;
    RefSetArgsFromSplice(1, args, aotyp, &offset);
    CRef ref;
    ref.SetTag(TAGK_Void);
    SetJtRideOffset((SLY *)object, *(QW *)&offset);
    return ref;
}
