/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "nodeheaps.h"
#include "types.h"


/* each slot heap is created by the first translation unit's initialiser that counts it */
void aseg__static_initialization_and_destruction_0(s32 fInit, s32 priority) {
    if ((priority == 0xFFFF) && (fInit != 0)) {
        UseNodeSlotheaps();
    }
}
