// SPDX-License-Identifier: GPL-3.0-or-later
#include "dancer.h"
#define FIND_NEAREST 4

extern "C" {
extern char B_003DD490[];
LO *PloFindSwObject_thunk(char *sw, s32 findFlags, s32 oid, DANCER *context);

/* Finds one of the dancer's animations by its object id and takes it out of the world. */
LO *PaloFindDancerAnim(DANCER *dancer, s32 oid) {
    LO *found = PloFindSwObject_thunk(B_003DD490, FIND_NEAREST, oid, dancer);
    if (found != 0) {
        found->Remove();
    }
    return found;
}

}
