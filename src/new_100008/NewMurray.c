// SPDX-License-Identifier: GPL-3.0-or-later
#include "factory.h"

struct NEWMURRAY;
struct NEWMURRAY *ConstructMurray(struct NEWMURRAY *murray);

void *NewMurray(void)
{
    return ConstructMurray(__builtin_new(0x1B00));
}
