// SPDX-License-Identifier: GPL-3.0-or-later
#include "stepguard.h"
#include "goals.h"
struct SW;
extern "C" s32 FSwBinocActive(SW *psw);
extern "C" SW g_sw;
extern "C" int func_00209098(STEPGUARD *pguard)
{
    if (pguard->field_0xFC8 != 0) return 1;
    return FSwBinocActive(&g_sw);
}
