// SPDX-License-Identifier: GPL-3.0-or-later
#include "vu0inline.h"
#include "ps2inline.h"
#include "sly2.h"
#include "guardspawner.h"
#include "clock.h"
#include "stepguard.h"

extern "C" float D_FLT_002BE5DC;

/* farther apart in the xy plane than D_FLT_002BE5DC */
static inline int FFar(QW from, QW to)
{
    return D_FLT_002BE5DC < LaneX(SqrtX(SquaredLengthXy(VectorSub(from, to))));
}

extern "C" void ReleaseGuardSpawnSlot(GUARDSPAWNER *pspawner, GUARDSPAWNSLOT *pslot, int kind, unsigned fKeepPoint);
extern "C" void UpdateSpawnSlots(GUARDSPAWNER *spawner, QW posFocus)
{
    for (int islot = 0; islot < spawner->cSlotMax; islot++) {
        GUARDSPAWNSLOT *slot = spawner->slots + islot;
        STEPGUARD *actor = slot->pactor;
        if (!actor) {
            if (slot->kind == 1) {
                if (FFar(slot->posRelease, posFocus)) {
                    slot->kind = 0;
                    slot->tFree = g_2dded0.t;
                }
            }
        } else if (actor->field_0x330 != 0) {
            ReleaseGuardSpawnSlot(spawner, slot, 1, 0);
        } else if (((actor->grfo >> 60) & 1) == 0 || ((slot->ppoint->plo->grfo >> 60) & 1) == 0) {
            ReleaseGuardSpawnSlot(spawner, slot, 0, 0);
        } else {
            float seen = *(float *)((char *)actor + 0x84);
            slot->tSpawn = seen < slot->tSpawn ? slot->tSpawn : seen;
        }
    }
}
