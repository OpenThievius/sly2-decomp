// SPDX-License-Identifier: GPL-3.0-or-later
#include "types.h"
#include "jt.h"
#include "loot.h"
extern "C" int FIsBasicDerivedFrom(void *, int);
extern "C" int FIgnoreSoIntersection(void *, void *);

int FIgnoreLootIntersection(LOOT *ploot, SO *psoOther) {
    if (ploot->state == LOOTS_DROPPED) {
        if (FIsBasicDerivedFrom(*(LO **)psoOther->prootEntry, CID_JT)) {
            return 3;
        }
    }
    return FIgnoreSoIntersection(ploot, psoOther);
}
