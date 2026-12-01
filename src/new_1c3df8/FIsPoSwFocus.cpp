// SPDX-License-Identifier: GPL-3.0-or-later
#include "sw.h"
extern "C" PO *PpoSwFocus(SW *psw);
extern "C" SW B_003DD490;
extern "C" s32 FIsPoSwFocus(PO *ppo)
{
    return ppo == PpoSwFocus(&B_003DD490);
}
