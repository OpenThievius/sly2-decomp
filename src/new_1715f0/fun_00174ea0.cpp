// SPDX-License-Identifier: GPL-3.0-or-later
#include "stepguard.h"
#include "goals.h"
extern "C" {
s32 func_001EEFA0(GOALANIM *pgoal);

s32 func_00174EA0(GOALANIM *pgoal) {
    ANIMREF *panimref = pgoal->panimref;
    if (panimref->kind == 2) {
        switch (((JUMPER *)panimref->pinst)->state) {
        case 0:
        case 3:
        case 4:
            return 7;
        }
        return 1;
    }
    return func_001EEFA0(pgoal);
}

}
