#include "dl.h"
#include "sw.h"
#include "asega.h"
#include "sly2.h"
extern SW B_003DD490;

extern "C" ASEGA *PasegaFindAlo(void *paloRoot, int oid) {
    CListWalk walk(&B_003DD490.dlAsega);
    for (ASEGA *pasega = (ASEGA *)B_003DD490.dlAsega.head; pasega != 0; pasega = pasega->pasegaNextAll) {
        if (pasega->paloRoot == paloRoot && (oid == -1 || pasega->paseg->oid == oid))
            return pasega;
    }
    return 0;
}
