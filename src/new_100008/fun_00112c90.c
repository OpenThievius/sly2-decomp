// SPDX-License-Identifier: GPL-3.0-or-later
#include "factory.h"

struct BLOTVIEW *Blot_Construct(struct BLOTVIEW *);
extern char g_vtableJobBlot[];

void *func_00112C90(void)
{
    NEWBASIC *pobject = (NEWBASIC *)__builtin_new(0x220);
    Blot_Construct((struct BLOTVIEW *)pobject);
    pobject->pvtbl = g_vtableJobBlot;
    return pobject;
}
