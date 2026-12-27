// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "clock.h"
#include "sw.h"
#include "so.h"
#include "dl.h"
#include "wkr.h"
#ifndef __mips__
#include "sw.h"
extern SW B_003DD490;
#endif


void AppendDlEntry(DL *pdl, void *pv);
extern "C" {
SO *func_001A5BF0(LO *);
int GrficFromAlo(SO *, int);
char *PvAllocSlotheapImpl(SLOTHEAP *pslotheap);
void ClearDle__FP3DLE(DLE *);
#ifdef __mips__
extern SLOTHEAP B_003E15A8;
#else
#define B_003E15A8 (B_003DD490.slotheapWkr)
#endif
#ifdef __mips__
extern DL B_003E15C0;
#else
#define B_003E15C0 (B_003DD490.dlWkr)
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
    CListWalk walk(&B_003E15C0);
    void *aargMessage[3];
    void *aargSplice[2];
    SO *palo = func_001A5BF0(pwkr->ploTarget);
    while (palo != 0) {
        WKR *pwkrOther = (WKR *)B_003E15C0.head;
        while (pwkrOther != 0) {
            if (pwkrOther->psoSource == pwkr->psoSource && pwkrOther->ppartSource == pwkr->ppartSource && pwkrOther->grftak == pwkr->grftak && pwkrOther->psoAbsorbed == palo)
                return 0;
            pwkrOther = (WKR *)pwkrOther->dle.next;
        }
        pwkr->flags = GrficFromAlo(palo, pwkr->grftak);
        if (palo->FAbsorbWkr(pwkr) != 0) {
            pwkr->psoAbsorbed = palo;
            WKR *pwkrCopy = new (&B_003E15A8) WKR(*pwkr);
            pwkrCopy->tAbsorb = g_2dded0.t;
            ClearDle__FP3DLE(&pwkrCopy->dle);
            AppendDlEntry(&B_003E15C0, pwkrCopy);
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
