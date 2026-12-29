// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "clock.h"
#include "sw.h"
#include "so.h"
#include "dl.h"
#include "wkr.h"
#include "slotheaps.h"
#ifndef __mips__
#include "sw.h"
extern SW g_sw;
#endif


extern "C" void AppendDlEntry(DL *pdl, void *pv);
extern "C" {
LO *PsoFromLo(LO *plo);
int GrficFromAlo(SO *, int);
void ClearDle__FP3DLE(DLE *);
#ifdef __mips__
extern SLOTHEAP g_sw_slotheapWkr;
#else
#define g_sw_slotheapWkr (g_sw.slotheapWkr)
#endif
#ifdef __mips__
extern DL g_sw_dlWkr;
#else
#define g_sw_dlWkr (g_sw.dlWkr)
#endif

}
#ifdef __mips__
typedef unsigned int NEWSIZE;
#else
typedef __SIZE_TYPE__ NEWSIZE; /* host: operator new takes size_t */
#endif
inline void *operator new(NEWSIZE cb, SLOTHEAP *pslotheap)
{
    return PvAllocSlotheapImpl(pslotheap);
}
extern "C" {
SO *PaloAbsorbWkr(WKR *pwkr)
{
    CListWalk walk(&g_sw_dlWkr);
    void *aargMessage[3];
    void *aargSplice[2];
    SO *palo = (SO *)PsoFromLo(pwkr->ploTarget);
    while (palo != 0) {
        WKR *pwkrOther = (WKR *)g_sw_dlWkr.head;
        while (pwkrOther != 0) {
            if (pwkrOther->psoSource == pwkr->psoSource && pwkrOther->ppartSource == pwkr->ppartSource && pwkrOther->grftak == pwkr->grftak && pwkrOther->psoAbsorbed == palo)
                return 0;
            pwkrOther = (WKR *)pwkrOther->dle.next;
        }
        pwkr->flags = GrficFromAlo(palo, pwkr->grftak);
        if (palo->FAbsorbWkr(pwkr) != 0) {
            pwkr->psoAbsorbed = palo;
            WKR *pwkrCopy = new (&g_sw_slotheapWkr) WKR(*pwkr);
            pwkrCopy->tAbsorb = g_2dded0.t;
            ClearDle__FP3DLE(&pwkrCopy->dle);
            AppendDlEntry(&g_sw_dlWkr, pwkrCopy);
            if (pwkr->flags & 0xF8) {
                aargMessage[0] = palo;
                aargMessage[1] = pwkr->psoSource;
                aargMessage[2] = pwkr;
                palo->PostMessage(0xB, aargMessage);
                pwkr->psoSource->PostMessage(0xB, aargMessage);
                aargSplice[0] = &palo;
                aargSplice[1] = &pwkr->grftak;
                pwkr->psoSource->HandleSpliceEvent(0xA, 1, 2, (sptr)aargSplice, 0);
                aargSplice[0] = pwkr;
                palo->HandleSpliceEvent(0xB, 1, 2, (sptr)aargSplice, 0);
            }
            return palo;
        }
        palo = palo->psoParent;
    }
    return 0;
}
}
