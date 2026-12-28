// SPDX-License-Identifier: GPL-3.0-or-later
#include "factory.h"

struct CM;
struct CM *CM_Construct(struct CM *pcm);

void *func_00112DA8(void)
{
    return CM_Construct(__builtin_new(0x630));
}
