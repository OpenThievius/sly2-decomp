// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "cref.h"
#include "stepguard.h"
#include "refsplice.h"

CRef RefCallSlot2D0(STEPGUARD61 *object, int count, CRef *args)
{
    int aotyp[1] = {0};
    int fEnable;
    RefSetArgsFromSplice(1, args, aotyp, &fEnable);
    CRef result;
    result.SetTag(TAGK_Void);
    object->Slot90(fEnable);
    return result;
}
