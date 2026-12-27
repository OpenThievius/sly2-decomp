#include "types.h"
#ifdef __mips__
#include "bytes8.h"
#include "sw.h"
struct CB { int plo; BYTES8 pmf; int nArg; CB *pnext; };
extern "C" {
struct SL;
void AppendSlEntry(SL *psl, void *pv);
char *PvAllocSlotheapImpl(SLOTHEAP *pslotheap);
void QueueSwCallback(SW *psw, int plo, s64 pmf, int nArg) {
    CB *pcb = (CB *)PvAllocSlotheapImpl(&psw->slotheapCb);
    pcb->plo = plo;
    pcb->pmf = *(BYTES8 *)&pmf;
    pcb->nArg = nArg;
    AppendSlEntry((SL *)&psw->pcbFirst, pcb);
}
}
#else
#include "sw.h"
#include "swcb.h"
/* On a host the entry holds the whole PMF (swcb.h), so the callback arrives as the constant's address. */
extern "C" {
struct SL;
void AppendSlEntry(SL *psl, void *pv);
char *PvAllocSlotheapImpl(SLOTHEAP *pslotheap);
void QueueSwCallback(SW *psw, void *plo, PMFARG pmf, int nArg)
{
    CB *pcb = (CB *)PvAllocSlotheapImpl(&psw->slotheapCb);
    pcb->plo = plo;
    pcb->pmf = *(const PMF *)pmf;
    pcb->nArg = nArg;
    AppendSlEntry((SL *)&psw->pcbFirst, pcb);
}
/* The head of the queue, for QueueSwCallbackOnce (a C source, which cannot see SW's layout). */
CB *PcbFirstSw(SW *psw)
{
    return psw->pcbFirst;
}
}
#endif
