#include "types.h"
#include "clock.h"
#include "guardspawner.h"
extern float D_002BE5E0;
extern "C" GUARDSPAWNSLOT *func_00173E78(GUARDSPAWNER *spawner, void *exclude)
{
    float now = g_2dded0.t;
    float tOldest = now - D_002BE5E0;
    float tFreeBest = now;
    GUARDSPAWNSLOT *best = 0;
    for (int index = 0; index < spawner->cSlotMax; index++) {
        GUARDSPAWNSLOT *slot = &spawner->slots[index];
        if (slot->pactor) { if (slot->pactor != exclude) { if (best && !best->pactor) continue; if (slot->tSpawn >= tOldest) continue; tOldest = slot->tSpawn; best = slot; } } else { if (slot->tFree >= tFreeBest) continue; tFreeBest = slot->tFree; best = slot; } }
    return best;
}
