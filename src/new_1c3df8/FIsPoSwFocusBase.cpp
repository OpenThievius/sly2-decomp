// SPDX-License-Identifier: GPL-3.0-or-later
#include "sw.h"
extern "C" PO *PpoSwFocusBase(SW *psw);
extern "C" SW g_sw;
extern "C" s32 FIsPoSwFocusBase(PO *ppo)
{
    return ppo == PpoSwFocusBase(&g_sw);
}
