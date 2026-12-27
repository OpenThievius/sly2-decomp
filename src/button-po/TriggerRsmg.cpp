// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "rsmg.h"
extern "C" {
void TriggerRsmgEntry(void *psw, RSMG *prsmg, s32 ploContext, s32 flags, void *subscriber, void **ppsma);
void TriggerRsmg(void *psw, s32 crsmg, RSMG *arsmg, s32 ploContext, s32 flags) {
    for (int irsmg = 0; irsmg < crsmg; irsmg++) {
        TriggerRsmgEntry(psw, &arsmg[irsmg], ploContext, flags, 0, 0);
    }
}
}
