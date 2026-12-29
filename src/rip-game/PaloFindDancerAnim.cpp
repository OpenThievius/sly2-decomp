// SPDX-License-Identifier: GPL-3.0-or-later
#include "sw.h"
#include "dancer.h"
#define FIND_NEAREST 4

extern "C" {
extern SW g_sw;
LO *PloFindSwObject_thunk(SW *psw, int grffso, int oid, LO *ploContext);

/* Finds one of the dancer's animations by its object id and takes it out of the world. */
LO *PaloFindDancerAnim(DANCER *dancer, s32 oid) {
    LO *found = PloFindSwObject_thunk(&g_sw, FIND_NEAREST, oid, dancer);
    if (found != 0) {
        found->Remove();
    }
    return found;
}

}
