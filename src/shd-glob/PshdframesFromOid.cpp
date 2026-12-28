#include "dl.h"
#include "sw.h"
#include "sly2.h"
#include "shdframes.h"
extern SW g_sw;
extern "C" {
SHDFRAMES *PshdframesFromOid(int oid)
{
    CListWalk walk(&g_sw.slShdframes);
    if (oid == -1) return 0;
    SHDFRAMES *pshdframes = (SHDFRAMES *)g_sw.slShdframes.pvFirst;
    while (pshdframes) {
        if (pshdframes->oid == oid) return pshdframes;
        pshdframes = pshdframes->next;
    }
    return 0;
}
}
