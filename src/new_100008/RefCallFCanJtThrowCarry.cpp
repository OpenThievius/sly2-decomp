// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "cref.h"
#include "jt.h"
#include "refsplice.h"

extern "C" CRef RefCallFCanJtThrowCarry(JT *object, int count, CRef *args)
{
    CRef ref = RefSetArgsFromSplice(0, args, 0);
    ref.SetBool(FCanJtThrowCarry(object) != 0);
    return ref;
}

