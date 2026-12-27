// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "cref.h"
#include "so.h"
#include "refsplice.h"

CRef func_00100C80(SO *object, int count, CRef *args)
{
    int aotyp[1] = {2};
    VECTOR vec;
    CRef result = RefSetArgsFromSplice(1, args, aotyp, &vec);
    result.SetBool(object->Slot73(*(QW *)&vec) != 0);
    return result;
}
