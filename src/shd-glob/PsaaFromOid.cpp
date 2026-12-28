#include "dl.h"
#include "sw.h"
#include "saa.h"
extern SW g_sw;
extern "C" {
SAA *PsaaFromOid(int oid)
{
    CListWalk walk(&g_sw.slSaa);
    if (oid == -1)
        return 0;
    SAA *psaa = (SAA *)g_sw.slSaa.pvFirst;
    while (psaa && psaa->owner == 0) {
        if (psaa->oid == oid)
            return psaa;
        psaa = psaa->next;
    }
    return 0;
}
}
