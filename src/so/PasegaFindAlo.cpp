#include "dl.h"
#include "sw.h"
#include "asega.h"
#include "sly2.h"
extern SW g_sw;

extern "C" ASEGA *PasegaFindAlo(void *paloRoot, int oid) {
    CListWalk walk(&g_sw.dlAsega);
    for (ASEGA *pasega = (ASEGA *)g_sw.dlAsega.head; pasega != 0; pasega = pasega->pasegaNextAll) {
        if (pasega->paloRoot == paloRoot && (oid == -1 || pasega->paseg->oid == oid))
            return pasega;
    }
    return 0;
}
