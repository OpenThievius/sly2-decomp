// SPDX-License-Identifier: GPL-3.0-or-later
#include "types.h"
#include "loot.h"
extern "C" int FIsBasicDerivedFrom(void *, int);
extern "C" int FIgnoreSoIntersection(void *, void *);

int FIgnoreLootIntersection(LOOT *loot, SO *psoOther) {
    if (loot->state == 5) {
        if (FIsBasicDerivedFrom(*(LO **)psoOther->prootEntry, 0x34)) {
            return 3;
        }
    }
    return FIgnoreSoIntersection(loot, psoOther);
}
