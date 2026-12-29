// SPDX-License-Identifier: GPL-3.0-or-later
#include "factory.h"

struct NEWSLY;
struct NEWSLY *ConstructSly(struct NEWSLY *sly);

void *NewSly(void)
{
    return ConstructSly(__builtin_new(0x2060));
}
