// SPDX-License-Identifier: GPL-3.0-or-later
#include "factory.h"

struct BLOTVIEW *Blot_Construct(struct BLOTVIEW *);
extern char D_002DABF0[];

void *NewPromptBlot(void)
{
    NEWBASIC *pobject = (NEWBASIC *)__builtin_new(0x120);
    Blot_Construct((struct BLOTVIEW *)pobject);
    pobject->pvtbl = D_002DABF0;
    return pobject;
}
