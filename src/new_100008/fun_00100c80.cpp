// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "cref.h"
#include "so.h"
#include "refsplice.h"

extern "C" CRef func_00100C80(SO *object, int count, CRef *args)
{
    int aotyp[1] = {2};
    VECTOR vec;
    CRef ref = RefSetArgsFromSplice(1, args, aotyp, &vec);
    ref.SetBool(object->Slot73(*(QW *)&vec) != 0);
    return ref;
}
