// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "cref.h"
#include "murray.h"
#include "refsplice.h"

extern "C" void StartMurrayCarryThrow(void *pmurray);

extern "C" CRef RefCallSetMurrayStateF(MURRAY *object, int count, CRef *args)
{
    RefSetArgsFromSplice(0, args, 0);
    CRef ref;
    ref.SetTag(TAGK_Void);
    StartMurrayCarryThrow(object);
    return ref;
}
