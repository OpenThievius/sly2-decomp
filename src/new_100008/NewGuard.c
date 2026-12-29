// SPDX-License-Identifier: GPL-3.0-or-later
#include "factory.h"

struct GUARDINIT;
struct GUARDINIT *ConstructGuard(struct GUARDINIT *pguard);

void *NewGuard(void)
{
    return ConstructGuard(__builtin_new(0x1010));
}
