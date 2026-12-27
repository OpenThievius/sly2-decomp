#include "sly2.h"
#ifdef __mips__
struct SLOTHEAP;
struct PMF { short delta; short index; int pfn; };
struct CB { unsigned plo; PMF pmf; int nArg; CB *pnext; };
#include "sw.h"
extern "C" void FreeSlotheapPv(SLOTHEAP *, void *);

extern "C" void CancelSwCallbacks(SW *psw, unsigned grf, unsigned plo, PMF pmf, int nArg)
{
    CB **pplink = &psw->pcbFirst;
    CB *pcb = psw->pcbFirst;
    while (pcb != 0) {
        if (((grf & 1) == 0 || plo == pcb->plo)
            && ((grf & 2) == 0
                || (pmf.index == pcb->pmf.index
                    && ((pmf.index != -1 && !((short)pmf.pfn != (short)pcb->pmf.pfn)) || pmf.pfn == pcb->pmf.pfn)))
            && ((grf & 4) == 0 || nArg == pcb->nArg)) {
            *pplink = pcb->pnext;
            FreeSlotheapPv(&psw->slotheapCb, pcb);
        } else {
            pplink = &pcb->pnext;
        }
        pcb = *pplink;
    }
    if (psw->pcbFirst == 0)
        psw->pcbLast = 0;
}
#else
#include "sw.h"
#include "swcb.h"
/* On a host the entry holds the whole PMF (swcb.h): the callback to cancel arrives as the constant's address. */
extern "C" void FreeSlotheapPv(SLOTHEAP *, void *);

extern "C" void CancelSwCallbacks(SW *psw, unsigned grf, void *plo, PMFARG pmfArg, int nArg)
{
    const PMF *pmf = (const PMF *)pmfArg;
    CB **pplink = &psw->pcbFirst;
    CB *pcb = psw->pcbFirst;
    while (pcb != 0) {
        if (((grf & 1) == 0 || plo == pcb->plo)
            && ((grf & 2) == 0
                || (pmf->index == pcb->pmf.index
                    && ((pmf->index != -1 && !(pmf->pfn_or_delta2.delta2 != pcb->pmf.pfn_or_delta2.delta2)) || pmf->pfn_or_delta2.pfn == pcb->pmf.pfn_or_delta2.pfn)))
            && ((grf & 4) == 0 || nArg == pcb->nArg)) {
            *pplink = pcb->pnext;
            FreeSlotheapPv(&psw->slotheapCb, pcb);
        } else {
            pplink = &pcb->pnext;
        }
        pcb = *pplink;
    }
    if (psw->pcbFirst == 0)
        psw->pcbLast = 0;
}
#endif
