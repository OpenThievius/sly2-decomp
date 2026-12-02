#include "sw.h"
#include "saa.h"
extern SW B_003DD490;
extern "C" {
SAA *PsaaFromOid(int oid)
{
    char frame[0x10] __attribute__((aligned(16)));
    if (oid == -1)
        return 0;
    SAA *psaa = ((SAA *)B_003DD490.slSaa.pvFirst);
    while (psaa && psaa->owner == 0) {
        if (psaa->oid == oid)
            return psaa;
        psaa = psaa->next;
    }
    return 0;
}
}
