// SPDX-License-Identifier: GPL-3.0-or-later
#include "factory.h"

struct BLOTVIEW *Blot_Construct(struct BLOTVIEW *);
extern char D_002DAD90[];

void *func_00112C90(void)
{
    NEWBASIC *pobject = (NEWBASIC *)__builtin_new(0x220);
    Blot_Construct((struct BLOTVIEW *)pobject);
    pobject->pvtbl = D_002DAD90;
    return pobject;
}
