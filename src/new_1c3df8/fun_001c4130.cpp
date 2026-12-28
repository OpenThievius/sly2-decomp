// SPDX-License-Identifier: GPL-3.0-or-later
#include "po.h"
#include "tn.h"
#include "sw.h"
extern SW g_sw;
extern "C" void SetCameraZoneForcedState(TN *, int);
struct LO;
extern "C" void AttachLo(LO *plo, LO *ploParent, int grf);
extern "C" PO *PpoSwFocus(SW *);
extern "C" void func_001C4130(PO *ppo, TN *ptn)
{
    if (ptn == ppo->ptn) return;
    if (ppo->ptn != 0)
        SetCameraZoneForcedState(ppo->ptn, 0);
    ppo->ptn = ptn;
    if (ptn != 0) {
        ptn->pri = -1;
        AttachLo(ppo->ptn, 0, 0);
        if (PpoSwFocus(&g_sw) == ppo)
            SetCameraZoneForcedState(ppo->ptn, 1);
    }
}
