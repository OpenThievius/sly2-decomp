// SPDX-License-Identifier: GPL-3.0-or-later
#include "factory.h"

struct A;
struct A;
struct A*InitJumper(struct A* pjumper);

void *NewJumper(void)
{
    return InitJumper(__builtin_new(0x70));
}
