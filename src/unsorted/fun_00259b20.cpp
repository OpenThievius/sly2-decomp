// SPDX-License-Identifier: GPL-3.0-or-later
#include "types.h"
#include "so.h"
#include "phys.h"
#include "link.h"
extern "C" PATHZONE *func_00259B18(SO *owner) {
    PHYS *holder = owner->pphys;
    LINK *chain = 0;
    if (holder != 0) {
        chain = holder->plink;
    }
    PATHZONE *result = 0;
    if (chain != 0) {
        result = chain->zone;
    }
    return result;
}
