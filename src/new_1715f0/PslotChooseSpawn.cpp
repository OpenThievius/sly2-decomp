#include "types.h"
#include "clock.h"
#include "guardspawner.h"
extern float D_002BE5E0;
/* an empty slot, the longest free first; failing that the oldest guard spawned D_002BE5E0 ago or more, other than exclude */
extern "C" GUARDSPAWNSLOT *PslotChooseSpawn(GUARDSPAWNER *spawner, void *exclude)
{
    float now = g_2dded0.t;
    float tOldest = now - D_002BE5E0;
    float tFreeBest = now;
    GUARDSPAWNSLOT *best = 0;
    for (int islot = 0; islot < spawner->cSlotMax; islot++) {
        GUARDSPAWNSLOT *slot = &spawner->slots[islot];
        if (slot->pactor) {
            if (slot->pactor != exclude) {
                if (best && !best->pactor)
                    continue;
                if (slot->tSpawn >= tOldest)
                    continue;
                tOldest = slot->tSpawn;
                best = slot;
            }
        } else {
            if (slot->tFree >= tFreeBest)
                continue;
            tFreeBest = slot->tFree;
            best = slot;
        }
    }
    return best;
}
