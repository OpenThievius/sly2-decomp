#include "sly2.h"
#include "stepguard.h"
extern "C" void QueueGuardPrizeAction(STEPGUARD *pguard, int cprize) {
    if (pguard->fEnabled != 0) {
        GUARDACT *pguardact = &pguard->aguardact[pguard->cguardact++];
        pguardact->cprize = cprize;
        pguardact->oid = 0x2B3;
        pguardact->idLoot = -1;
        pguardact->unk4 = 0;
    }
}
