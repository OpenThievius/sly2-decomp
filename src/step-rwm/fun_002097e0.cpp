// SPDX-License-Identifier: GPL-3.0-or-later
#include "lo.h"
extern "C" void func_002097E0(LO **ppo)
{
    LO *plo = *ppo;
    if (plo != 0) {
        plo->AddHierarchy();
    }
}
