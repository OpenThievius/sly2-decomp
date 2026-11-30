// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "cref.h"
#include "jt.h"
#include "refsplice.h"
extern "C" void DeliverJtLoot(JT *);

extern "C" CRef RefDeliverJtLoot(JT *object, int count, CRef *args)
{
    RefSetArgsFromSplice(0, args, 0);
    CRef refResult;
    refResult.SetTag(TAGK_Void);
    DeliverJtLoot(object);
    return refResult;
}
