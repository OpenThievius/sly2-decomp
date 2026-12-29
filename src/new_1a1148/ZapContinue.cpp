// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "jtzap.h"
#include "pmf.h"

extern "C" void WarpZapToSafePoint(JTZAP *);
struct JMP;
extern "C" void SetJmpState(JMP *pjmp, int kind, int param, void *pvBody);

extern "C" void ZapContinue(JTZAP *zap)
{
#ifdef __mips__
    BYTES8 saved = zap->continuation;
    memset(&zap->continuation, 0, 8);
    PMF *pmf = (PMF *)&saved;
    if (pmf->index != 0) {
        ((void (*)(void *))pmf->pfn_or_delta2.pfn)((char *)zap + pmf->delta);
        return;
    }
#else
    const PMF *pmf = zap->pcontinuation;
    zap->pcontinuation = 0;
    if (pmf != 0 && pmf->index != 0) {
        if (pmf->index != -1)
            __builtin_trap();
        ((void (*)(void *))pmf->pfn_or_delta2.pfn)((char *)zap + pmf->delta);
        return;
    }
#endif
    if ((unsigned)(zap->state - 8) < 5) {
        zap->pjt->Slot93();
        return;
    }
    if (zap->ptarget != 0 && (zap->ptarget->grfso & 0x200000000UL) != 0) {
        WarpZapToSafePoint(zap);
        return;
    }
    SetJmpState((JMP *)zap->pjt->PvJmp(), 0xB, 0, 0);
}
