#include "dl.h"
#include "sw.h"
#include "sma.h"
#include "sly2.h"
extern SW B_003DD490;

extern "C" SMA *PsmaFindAlo(void *paloRoot, int oid) {
    CListWalk walk(&B_003DD490.dlSma);
    for (SMA *psma = (SMA *)B_003DD490.dlSma.head; psma != 0; psma = psma->psmaNextAll) {
        if (psma->paloRoot == paloRoot && (oid == -1 || psma->psm->oid == oid))
            return psma;
    }
    return 0;
}
