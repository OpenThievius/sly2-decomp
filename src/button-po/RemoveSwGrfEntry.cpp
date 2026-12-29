#include "sw.h"
extern "C" void RemoveSwGrfEntry(SW *psw, LO *plo)
{
    GRFENTRY *pentry = plo->pgrfentry;
    if (((sptr)pentry ^ 1) & 1) {
        plo->grfSw = pentry->grf;
        pentry->grf = 0;
        pentry->plo = 0;
        psw->cgrfentryDead += 1;
    }
}
