// SPDX-License-Identifier: GPL-3.0-or-later
#include "sw.h"
extern "C" PO *PpoSwFocus(SW *psw)
{
    PO *ppo = psw->ppoFocusOverride;
    if (ppo == 0) {
        ppo = psw->ppoFocusBase;
    }
    return ppo;
}
