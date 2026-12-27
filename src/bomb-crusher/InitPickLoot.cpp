// SPDX-License-Identifier: GPL-3.0-or-later
#include "types.h"
#include "loot.h"
#include "sw.h"
extern "C" {
struct SO;
void InitSo(SO *so);
extern const QW RO_002A2DE0;
void InitPickLoot(LOOT *ploot) {
    InitSo(ploot);
    u32 flags = ploot->grfSw;
    QW scale = RO_002A2DE0;
    ploot->state = LOOTS_NIL;
    ploot->scaleHeld = scale;
    if ((flags ^ 1) & 1) {
        ploot->pgrfentry->grf |= 2;
    } else {
        ploot->grfSw = flags | 2;
    }
}
}
