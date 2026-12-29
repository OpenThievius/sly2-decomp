#include "dl.h"
#include "sw.h"
#include "sma.h"
#include "sly2.h"
extern SW g_sw;

extern "C" SMA *PsmaFindAlo(void *paloRoot, int oid) {
    CListWalk walk(&g_sw.dlSma);
    for (SMA *psma = (SMA *)g_sw.dlSma.head; psma != 0; psma = psma->psmaNextAll) {
        if (psma->paloRoot == paloRoot && (oid == -1 || psma->psm->oid == oid))
            return psma;
    }
    return 0;
}
