#include "dl.h"
#include "sw.h"
#include "sma.h"
#include "sly2.h"
extern SW B_003DD490;


SMA *PsmaFindAlo(void *alo, int id) {
    CListWalk walk(&B_003DD490.dlSma);
    SMA *sma;
    for (sma = ((SMA *)B_003DD490.dlSma.head); sma != 0; sma = sma->psmaNextAll) {
        if (sma->paloRoot == alo && (id == -1 || sma->psm->oid == id))
            return sma;
    }
    return 0;
}
