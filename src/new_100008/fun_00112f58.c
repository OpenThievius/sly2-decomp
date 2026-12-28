// SPDX-License-Identifier: GPL-3.0-or-later
#include "factory.h"

struct A;
struct A*InitJumper(struct A* pjumper);

void *func_00112F58(void)
{
    return InitJumper(__builtin_new(0x70));
}
