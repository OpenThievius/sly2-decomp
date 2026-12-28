// SPDX-License-Identifier: GPL-3.0-or-later
#include "factory.h"

struct SW;
struct SW;
struct SW *Sw_Construct(struct SW *this_);

void *NewSw(void)
{
    return Sw_Construct(__builtin_new(0x4790));
}
