// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "cref.h"
#include "refsplice.h"

struct TN;
extern "C" void ClearCameraZoneStep(struct TN *tn);

extern "C" CRef func_001027E0(BASIC *object, int count, CRef *args)
{
    RefSetArgsFromSplice(0, args, 0);
    CRef ref;
    ref.SetTag(TAGK_Void);
    ClearCameraZoneStep((TN *)object);
    return ref;
}
