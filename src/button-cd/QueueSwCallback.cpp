#include "types.h"
#ifdef __mips__
struct Bytes8_149A50 { char b[8]; };
struct Entry_149A50 { int id; Bytes8_149A50 data; int callback; };
extern "C" {
void AppendSlEntry(char *, Entry_149A50 *);
Entry_149A50 *PvAllocSlotheapImpl(char *);
void QueueSwCallback(char *self, int id, s64 data, int callback) {
    Entry_149A50 *entry = PvAllocSlotheapImpl(self + 0x3C90);
    entry->id = id;
    entry->data = *(Bytes8_149A50 *)&data;
    entry->callback = callback;
    AppendSlEntry(self + 0x3CA8, entry);
}
}
#else
#include "sw.h"
#include "swcb.h"
/* On a host the entry holds the whole PMF (swcb.h), so the callback arrives as the constant's address. */
extern "C" {
void AppendSlEntry(void *, void *);
void *PvAllocSlotheapImpl(SLOTHEAP *);
void QueueSwCallback(SW *psw, void *plo, PMFARG pmf, int nArg)
{
    CB *pcb = (CB *)PvAllocSlotheapImpl(&psw->slotheapCb);
    pcb->plo = plo;
    pcb->pmf = *(const PMF *)pmf;
    pcb->nArg = nArg;
    AppendSlEntry(&psw->pcbFirst, pcb);
}
/* The head of the queue, for QueueSwCallbackOnce (a C source, which cannot see SW's layout). */
CB *PcbFirstSw(SW *psw)
{
    return psw->pcbFirst;
}
}
#endif
