// SPDX-License-Identifier: GPL-3.0-or-later
#include "factory.h"

struct BLOTVIEW *Blot_Construct(struct BLOTVIEW *blot);

void *NewBlot(void)
{
    return Blot_Construct((struct BLOTVIEW *)__builtin_new(0x110));
}
