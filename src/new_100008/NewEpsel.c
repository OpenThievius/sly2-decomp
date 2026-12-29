// SPDX-License-Identifier: GPL-3.0-or-later
#include "factory.h"
struct BLOTVIEW;

struct BLOTVIEW *Blot_Construct(struct BLOTVIEW *blot);
extern char g_vtableEpsel[];

void *NewEpsel(void)
{
    NEWBASIC *pobject = (NEWBASIC *)__builtin_new(0x140);
    Blot_Construct((struct BLOTVIEW *)pobject);
    pobject->pvtbl = g_vtableEpsel;
    return pobject;
}
