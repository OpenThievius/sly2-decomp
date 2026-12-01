// SPDX-License-Identifier: GPL-3.0-or-later
#include "sw.h"
extern "C" PO *PpoSwFocusBase(SW *psw);
extern "C" SW B_003DD490;
extern "C" s32 FIsPoSwFocusBase(PO *ppo)
{
    return ppo == PpoSwFocusBase(&B_003DD490);
}
