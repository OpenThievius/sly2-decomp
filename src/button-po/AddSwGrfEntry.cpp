#include "sw.h"
extern "C" void AddSwGrfEntry(SW *psw, LO *plo)
{
    if (plo->grfSw & 0x40)
        return;
    int count = psw->cgrfentry;
    if (count >= 0x1000 || (float)psw->cgrfentryDead / (float)count > 0.1f) {
        GRFENTRY *end = psw->agrfentry + count;
        GRFENTRY *runningEntry = psw->pigrfentryRunning ? psw->agrfentry + *psw->pigrfentryRunning : 0;
        GRFENTRY *dest = psw->agrfentry;
        for (GRFENTRY *source = psw->agrfentry; source < end; source++) {
            if (source == runningEntry)
                runningEntry = dest;
            if (source->plo) {
                source->plo->pgrfentry = dest;
                *dest = *source;
                dest++;
            }
        }
        psw->cgrfentryDead = 0;
        psw->cgrfentry = (int)(dest - psw->agrfentry);
        if (psw->pigrfentryRunning)
            *psw->pigrfentryRunning = (int)(runningEntry - psw->agrfentry);
    }
    int index = psw->cgrfentry;
    psw->cgrfentry = index + 1;
    GRFENTRY *entry = psw->agrfentry + index;
    entry->plo = plo;
    entry->grf = plo->grfSw;
    plo->pgrfentry = entry;
}
