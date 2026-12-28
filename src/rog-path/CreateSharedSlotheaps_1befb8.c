/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "nodeheaps.h"
#include "types.h"

typedef struct SLOTHEAP SLOTHEAP;

void CreateSharedSlotheaps_1befb8(s32 initializeP, s32 priority) {

    if ((priority == 0xFFFF) && (initializeP != 0)) {
        UseNodeSlotheaps();
    }
}
