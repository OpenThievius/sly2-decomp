// SPDX-License-Identifier: GPL-3.0-or-later
#include "po.h"
#include "tn.h"
#include "sw.h"
extern SW B_003DD490;
extern "C" void SetCameraZoneForcedState(TN *, int);
extern "C" void func_001A58D0(TN *, int, int);
extern "C" PO *PpoSwFocus(SW *);
extern "C" void func_001C4130(PO *ppo, TN *ptn)
{
    if (ptn == ppo->ptn) return;
    if (ppo->ptn != 0)
        SetCameraZoneForcedState(ppo->ptn, 0);
    ppo->ptn = ptn;
    if (ptn != 0) {
        ptn->pri = -1;
        func_001A58D0(ppo->ptn, 0, 0);
        if (PpoSwFocus(&B_003DD490) == ppo)
            SetCameraZoneForcedState(ppo->ptn, 1);
    }
}
