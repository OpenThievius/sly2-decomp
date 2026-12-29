// SPDX-License-Identifier: GPL-3.0-or-later
#include "sw.h"
#include "po.h"
#include "emitter.h"
struct LO;
extern "C" void AttachLo(LO *plo, LO *ploParent, int grf);
extern "C" void UpdateSwFocusFollowers(SW *psw)
{
    for (int iemitter = 0; iemitter < psw->cemitter; iemitter++) {
        EMITTER *pemitter = psw->aemitter[iemitter];
        pemitter->pemitb->pinfo->plo = psw->ppoFocusBase;
        AttachLo(pemitter, psw->ppoFocusBase, 0);
    }
}
