// SPDX-License-Identifier: GPL-3.0-or-later
#include "types.h"
#include "jt.h"
#include "loot.h"
struct BASIC;
extern "C" int FIsBasicDerivedFrom(BASIC *pbasic, int cidBase);
struct SO;
extern "C" int FIgnoreSoIntersection(SO *a, SO *b);

extern "C" int FIgnoreLootIntersection(LOOT *ploot, SO *psoOther) {
    if (ploot->state == LOOTS_DROPPED) {
        if (FIsBasicDerivedFrom(*(LO **)psoOther->prootEntry, CID_JT)) {
            return 3;
        }
    }
    return FIgnoreSoIntersection(ploot, psoOther);
}
