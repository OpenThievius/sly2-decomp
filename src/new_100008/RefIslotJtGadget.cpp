// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "cref.h"
#include "jt.h"
#include "refsplice.h"

extern "C" int IslotJtGadget(JT *, int);

extern "C" CRef RefIslotJtGadget(JT *object, int count, CRef *args)
{
    int aotyp[1] = {0x1049};
    int gadgetId;
    CRef ref = RefSetArgsFromSplice(1, args, aotyp, &gadgetId);
    ref.SetS32(IslotJtGadget(object, gadgetId));
    return ref;
}
