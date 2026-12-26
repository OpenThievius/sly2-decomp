// SPDX-License-Identifier: GPL-3.0-or-later
#include "vu0inline.h"
#include "ps2inline.h"
#include "sly2.h"
#include "guardspawner.h"
#include "clock.h"
#include "stepguard.h"

extern "C" float D_FLT_002BE5DC;

/* squared distance in the xy plane compared with the constant: the vector difference, then the xy square and its sqrt */
static inline int FFar(QW from, QW to)
{
    return D_FLT_002BE5DC < LaneX(SqrtX(SquaredLengthXy(VectorSub(from, to))));
}

extern "C" void func_00173928(GUARDSPAWNER *, GUARDSPAWNSLOT *, long, long);
extern "C" void func_00173D18(GUARDSPAWNER *spawner, QW posFocus)
{
    int index;
    for (index = 0; index < spawner->cSlotMax; index++) {
        GUARDSPAWNSLOT *slot = spawner->slots + index;
        STEPGUARD *actor = slot->pactor;
        if (actor == 0) {
            if (slot->kind == 1) {
                if (FFar(slot->posRelease, posFocus)) {
                    slot->kind = 0;
                    slot->tFree = g_2dded0.t;
                }
            }
        } else if (actor->field_0x330 != 0) {
            func_00173928(spawner, slot, 1, 0);
        } else if (((actor->grfo >> 60) & 1) == 0 || ((slot->ppoint->plo->grfo >> 60) & 1) == 0) {
            func_00173928(spawner, slot, 0, 0);
        } else {
            float seen = *(float *)((char *)actor + 0x84);
            slot->tSpawn = seen < slot->tSpawn ? slot->tSpawn : seen;
        }
    }
}
