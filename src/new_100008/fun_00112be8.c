// SPDX-License-Identifier: GPL-3.0-or-later
#include "factory.h"

struct BLOTVIEW *Blot_Construct(struct BLOTVIEW *);

void *func_00112BE8(void)
{
    return Blot_Construct((struct BLOTVIEW *)__builtin_new(0x110));
}
